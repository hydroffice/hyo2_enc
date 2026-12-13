import logging
from collections.abc import Iterable
from typing import SupportsFloat

from osgeo import gdal, ogr

from hyo2.abc2.lib.gdal_aux import GdalAux  # type: ignore[unresolved-references]

logger = logging.getLogger(__name__)


class S57:

    _CCOM_JHC_AGENCY_CODE = 20318

    @classmethod
    def create_soundings_file(
        cls,
        filename: str,
        geo3s: Iterable[Iterable[SupportsFloat]],
        list_of_list: bool = True,
    ) -> None:
        """Write one SOUNDG feature per sounding from XYZ rows or columns."""

        points = zip(*geo3s, strict=True) if list_of_list else geo3s

        coordinates = []
        for lon, lat, depth in points:
            coordinates.append([float(lon), float(lat), float(depth), None])

        if not coordinates:
            raise ValueError("At least one sounding is required")

        cls._write_point_file(
            filename, coordinates, "SOUNDG", 129,
            [f"S57_NOGR={len(coordinates)}", "S57_SOMF=1000"],
        )

    @classmethod
    def create_blue_notes_file(
        cls,
        filename: str,
        geo2notes: Iterable[Iterable[SupportsFloat | str]],
        list_of_list: bool = True,
    ) -> None:
        """Write point blue notes from (longitude, latitude, text) rows or columns."""
        points = zip(*geo2notes, strict=True) if list_of_list else geo2notes
        notes = []
        for lon, lat, text in points:
            if not isinstance(text, str) or not text.isascii():
                raise ValueError("Blue note text must be an ASCII string")
            if any(separator in text for separator in ("\x00", "\x1e", "\x1f")):
                raise ValueError("Blue note text contains an S-57 field delimiter")
            notes.append((float(lon), float(lat), None, text))
        if not notes:
            raise ValueError("At least one blue note is required")

        cls._write_point_file(filename, notes, "$CSYMB", 502, [])

    @classmethod
    def create_tin_file(
        cls,
        filename: str,
        geo2edges_a: Iterable[Iterable[SupportsFloat]],
        geo2edges_b: Iterable[Iterable[SupportsFloat]],
        list_of_list: bool = True,
        *,
        valdco: float | None = None,
    ) -> None:
        """Write one DEPCNT per paired start and end point.

        Each endpoint collection is [longitudes, latitudes] by default.
        Pass list_of_list=False for an iterable of (longitude, latitude) rows.
        If supplied, valdco is the contour depth in metres for every edge.
        """
        starts = zip(*geo2edges_a, strict=True) if list_of_list else geo2edges_a
        ends = zip(*geo2edges_b, strict=True) if list_of_list else geo2edges_b
        segments = [
            ((float(lon_a), float(lat_a)), (float(lon_b), float(lat_b)))
            for (lon_a, lat_a), (lon_b, lat_b) in zip(starts, ends, strict=True)
        ]
        if not segments:
            raise ValueError("At least one TIN edge is required")

        vertices = dict.fromkeys(point for segment in segments for point in segment)
        node_ids = {point: node_id for node_id, point in enumerate(vertices, start=1)}
        for lon, lat in node_ids:
            if not (-180 <= lon <= 180 and -90 <= lat <= 90):
                raise ValueError(f"Invalid longitude or latitude: {(lon, lat)}")
        if any(start == end for start, end in segments):
            raise ValueError("TIN edge endpoints must be distinct")

        GdalAux.check_gdal_data()
        GdalAux.push_gdal_error_handler()

        options = [
            f"S57_AGEN={cls._CCOM_JHC_AGENCY_CODE}",
            f"S57_NOGR={len(segments)}",
            f"S57_NOCN={len(node_ids)}",
            f"S57_NOED={len(segments)}",
        ]
        driver = gdal.GetDriverByName("S57")
        with driver.Create(
                str(filename), 0, 0, 0, gdal.GDT_Unknown, options=options,
        ) as dataset:
            nodes = dataset.GetLayerByName("ConnectedNode")
            edges = dataset.GetLayerByName("Edge")
            contours = dataset.GetLayerByName("DEPCNT")
            node_defn = nodes.GetLayerDefn()
            edge_defn = edges.GetLayerDefn()
            contour_defn = contours.GetLayerDefn()

            for (lon, lat), node_id in node_ids.items():
                geometry = ogr.Geometry(ogr.wkbPoint)
                geometry.AddPoint_2D(lon, lat)
                node = ogr.Feature(node_defn)
                node.SetField("RCNM", 120)
                node.SetField("RCID", node_id)
                node.SetGeometry(geometry)
                nodes.CreateFeature(node)

            for edge_id, (start, end) in enumerate(segments, start=1):
                # A straight edge needs only its two connected-node pointers.
                edge = ogr.Feature(edge_defn)
                edge.SetField("RCNM", 130)
                edge.SetField("RCID", edge_id)
                for suffix, node_id, topology in (
                        (0, node_ids[start], 1),
                        (1, node_ids[end], 2),
                ):
                    edge.SetField(f"NAME_RCNM_{suffix}", 120)
                    edge.SetField(f"NAME_RCID_{suffix}", node_id)
                    edge.SetField(f"TOPI_{suffix}", topology)
                    for field in ("ORNT", "USAG", "MASK"):
                        edge.SetField(f"{field}_{suffix}", 255)
                edges.CreateFeature(edge)

                contour = cls._make_linked_feature(
                    contour_defn, edge_id, primitive=2, object_class=43,
                    spatial_record_type=130, orientation=1,
                )
                if valdco is not None:
                    contour.SetField("VALDCO", float(valdco))
                contours.CreateFeature(contour)

    @classmethod
    def _write_point_file(
        cls,
        filename: str,
        records: list[list[float | str | None]],
        layer_name: str,
        object_class: int,
        options: list[str],
    ) -> None:
        GdalAux.check_gdal_data()
        GdalAux.push_gdal_error_handler()

        driver = gdal.GetDriverByName("S57")
        with driver.Create(
                str(filename), 0, 0, 0, gdal.GDT_Unknown,
                options=[
                    *options,
                    f"S57_AGEN={cls._CCOM_JHC_AGENCY_CODE}",
                    f"S57_NOIN={len(records)}",
                ],
        ) as dataset:
            nodes = dataset.GetLayerByName("IsolatedNode")
            features = dataset.GetLayerByName(layer_name)
            node_defn = nodes.GetLayerDefn()
            feature_defn = features.GetLayerDefn()

            for record_id, (lon, lat, depth, text) in enumerate(records, start=1):
                if depth is None:
                    geometry = ogr.Geometry(ogr.wkbPoint)
                    geometry.AddPoint_2D(lon, lat)
                else:
                    point = ogr.Geometry(ogr.wkbPoint25D)
                    point.AddPoint(lon, lat, depth)
                    # A one-point MultiPoint writes SG3D even at zero depth.
                    geometry = ogr.Geometry(ogr.wkbMultiPoint25D)
                    geometry.AddGeometry(point)

                node = ogr.Feature(node_defn)
                node.SetField("RCNM", 110)
                node.SetField("RCID", record_id)
                node.SetGeometry(geometry)
                nodes.CreateFeature(node)

                feature = S57._make_linked_feature(
                    feature_defn, record_id, primitive=1, object_class=object_class,
                    spatial_record_type=110, orientation=255,
                )
                if text is not None:
                    feature.SetField("NINFOM", text)
                features.CreateFeature(feature)

    @classmethod
    def _make_linked_feature(
        cls,
        feature_defn: ogr.FeatureDefn,
        record_id: int,
        *,
        primitive: int,
        object_class: int,
        spatial_record_type: int,
        orientation: int,
    ) -> ogr.Feature:
        feature = ogr.Feature(feature_defn)
        fields = dict(
            RCID=record_id, PRIM=primitive, GRUP=2, OBJL=object_class,
            AGEN=cls._CCOM_JHC_AGENCY_CODE, FIDN=record_id, FIDS=1,
        )
        for name, value in fields.items():
            feature.SetField(name, value)

        spatial_pointer = dict(
            NAME_RCNM=spatial_record_type,
            NAME_RCID=record_id,
            ORNT=orientation,
            USAG=255,
            MASK=255,
        )
        for name, value in spatial_pointer.items():
            feature.SetFieldIntegerList(feature.GetFieldIndex(name), [value])
        return feature
