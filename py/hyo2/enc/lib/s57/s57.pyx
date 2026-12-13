import warnings

from ._s57 cimport _Geo2, get_geo2_x, set_geo2_x, get_geo2_y, set_geo2_y, \
    _Geo3, get_geo3_x, get_geo3_y, get_geo3_z, set_geo3_x, set_geo3_y, set_geo3_z, \
    _DSPM, _S57Record01, _S57Record02, _S57Record03, _S57Record04, _S57Record05, \
    _S57Record06, _S57Record07, _S57Record08, _S57Record09, _S57Record10, \
    _S57Record11, _S57Record12, _S57Record13, _S57Record14, _S57File, _S57

from .memory cimport shared_ptr

# noinspection unresolved-references
from cython.operator cimport dereference as deref

from libc.stdint cimport uint8_t, uint32_t
from libcpp.string cimport string
from libcpp.vector cimport vector

cdef class Geo2:

    cdef shared_ptr[_Geo2] _p
    cdef clone(self, _Geo2* ptr)

    def __cinit__(self):
        self._p.reset(new _Geo2())

    cdef clone(self,_Geo2* ptr):
        self._p.reset(new _Geo2(deref(ptr)))

    property x:
        def __get__(self):
            sz = 0
            return get_geo2_x(deref(self._p))
        def __set__(self, double value):
            cdef double _value = value
            set_geo2_x(deref(self._p), _value)

    property y:
        def __get__(self):
            sz = 0
            return get_geo2_y(deref(self._p))
        def __set__(self, double value):
           set_geo2_y(deref(self._p), value)

    def __str__(self):
        """Info about the geographic 2D point"""
        return "<Geo2 x:%.3f y:%.3f>" % (self.x, self.y)

cdef class Geo3:

    cdef shared_ptr[_Geo3] _p
    cdef clone(self, _Geo3* ptr)

    def __cinit__(self):
        self._p.reset(new _Geo3())

    cdef clone(self,_Geo3* ptr):
        self._p.reset(new _Geo3(deref(ptr)))

    property x:
        def __get__(self):
            sz = 0
            return get_geo3_x(deref(self._p))
        def __set__(self, double value):
            cdef double _value = value
            set_geo3_x(deref(self._p), _value)

    property y:
        def __get__(self):
            sz = 0
            return get_geo3_y(deref(self._p))
        def __set__(self, double value):
           set_geo3_y(deref(self._p), value)

    property z:
        def __get__(self):
            sz = 0
            return get_geo3_z(deref(self._p))
        def __set__(self, double value):
           set_geo3_z(deref(self._p), value)

    def __str__(self):
        return "<Geo3 x:%.3f y:%.3f z:%.3f>" % (self.x, self.y, self.z)

cdef class DSPM:

    cdef shared_ptr[_DSPM] _p
    cdef clone(self, _DSPM* ptr)

    def __cinit__(self):
        self._p.reset(new _DSPM())

    cdef clone(self, _DSPM* ptr):
        self._p.reset(new _DSPM(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property rcnm:
        def __get__(self):
            return deref(self._p).rcnm
        def __set__(self, uint8_t value):
            deref(self._p).rcnm = value

    property rcid:
        def __get__(self):
            return deref(self._p).rcid
        def __set__(self, uint32_t value):
            deref(self._p).rcid = value

    property hdat:
        def __get__(self):
            return deref(self._p).hdat
        def __set__(self, uint8_t value):
            deref(self._p).hdat = value

    property vdat:
        def __get__(self):
            return deref(self._p).vdat
        def __set__(self, uint8_t value):
            deref(self._p).vdat = value

    property sdat:
        def __get__(self):
            return deref(self._p).sdat
        def __set__(self, uint8_t value):
            deref(self._p).sdat = value

    property cscl:
        def __get__(self):
            return deref(self._p).cscl
        def __set__(self, uint32_t value):
            deref(self._p).cscl = value

    property duni:
        def __get__(self):
            return deref(self._p).duni
        def __set__(self, uint8_t value):
            deref(self._p).duni = value

    property huni:
        def __get__(self):
            return deref(self._p).huni
        def __set__(self, uint8_t value):
            deref(self._p).huni = value

    property puni:
        def __get__(self):
            return deref(self._p).puni
        def __set__(self, uint8_t value):
            deref(self._p).puni = value

    property coun:
        def __get__(self):
            return deref(self._p).coun
        def __set__(self, uint8_t value):
            deref(self._p).coun = value

    property comf:
        def __get__(self):
            return deref(self._p).comf
        def __set__(self, uint32_t value):
            deref(self._p).comf = value

    property somf:
        def __get__(self):
            return deref(self._p).somf
        def __set__(self, uint32_t value):
            deref(self._p).somf = value

    property comt:
        def __get__(self):
            return deref(self._p).comt
        def __set__(self, string value):
            deref(self._p).comt = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record01:
    cdef shared_ptr[_S57Record01] _p
    cdef clone(self, _S57Record01* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record01())

    cdef clone(self, _S57Record01* ptr):
        self._p.reset(new _S57Record01(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record02:
    cdef shared_ptr[_S57Record02] _p
    cdef clone(self, _S57Record02* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record02())

    cdef clone(self, _S57Record02* ptr):
        self._p.reset(new _S57Record02(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property dspm:
        def __get__(self):
            _dspm = deref(self._p).dspm
            new_dspm = DSPM()
            new_dspm.rcnm = _dspm.rcnm
            new_dspm.rcid = _dspm.rcid
            new_dspm.hdat = _dspm.hdat
            new_dspm.vdat = _dspm.vdat
            new_dspm.sdat = _dspm.sdat
            new_dspm.cscl = _dspm.cscl
            new_dspm.duni = _dspm.duni
            new_dspm.huni = _dspm.huni
            new_dspm.puni = _dspm.puni
            new_dspm.coun = _dspm.coun
            new_dspm.comf = _dspm.comf
            new_dspm.somf = _dspm.somf
            new_dspm.comt = _dspm.comt
            return new_dspm

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record03:
    cdef shared_ptr[_S57Record03] _p
    cdef clone(self, _S57Record03* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record03())

    cdef clone(self, _S57Record03* ptr):
        self._p.reset(new _S57Record03(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record04:
    cdef shared_ptr[_S57Record04] _p
    cdef clone(self, _S57Record04* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record04())

    cdef clone(self, _S57Record04* ptr):
        self._p.reset(new _S57Record04(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record05:
    cdef shared_ptr[_S57Record05] _p
    cdef clone(self, _S57Record05* ptr)


    def __cinit__(self):
        self._p.reset(new _S57Record05())

    cdef clone(self, _S57Record05* ptr):
        self._p.reset(new _S57Record05(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record06:
    cdef shared_ptr[_S57Record06] _p
    cdef clone(self, _S57Record06* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record06())

    cdef clone(self, _S57Record06* ptr):
        self._p.reset(new _S57Record06(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record07:
    cdef shared_ptr[_S57Record07] _p
    cdef clone(self, _S57Record07* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record07())

    cdef clone(self, _S57Record07* ptr):
        self._p.reset(new _S57Record07(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record08:
    cdef shared_ptr[_S57Record08] _p
    cdef clone(self, _S57Record08* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record08())

    cdef clone(self, _S57Record08* ptr):
        self._p.reset(new _S57Record08(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record09:
    cdef shared_ptr[_S57Record09] _p
    cdef clone(self, _S57Record09* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record09())

    cdef clone(self, _S57Record09* ptr):
        self._p.reset(new _S57Record09(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Attribute:
    cdef unsigned short code
    cdef string acronym
    cdef string name
    cdef string value

    def __init__(self):
        self.code = 65535
        self.acronym = bytes()
        self.name = bytes()
        self.value = bytes()

    property code:
        def __get__(self):
            return self.code

    property acronym:
        def __get__(self):
            return self.acronym.decode()

    property name:
        def __get__(self):
            return self.name.decode()

    property value:
        def __get__(self):
            try:
                return self.value.decode()
            except UnicodeDecodeError as e:
                print("Back-slashing a decoding issue: %s -> %s (%s)" % (self.acronym, self.value, e))
                return self.value.decode(errors="backslashreplace")

cdef class S57Record10:
    cdef shared_ptr[_S57Record10] _p
    cdef clone(self, _S57Record10* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record10())

    cdef clone(self, _S57Record10* ptr):
        self._p.reset(new _S57Record10(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property code:
        def __get__(self):
            return deref(self._p).code()

    property label:
        def __get__(self):
            return deref(self._p).label().decode()

    property acronym:
        def __get__(self):
            return deref(self._p).acronym().decode()

    property attributes:
        def __get__(self):
            attrs = list()
            attributes_codes = deref(self._p).attributes_codes()
            attributes_acronyms = deref(self._p).attributes_acronyms()
            attributes_names = deref(self._p).attributes_names()
            attributes_values = deref(self._p).attributes_values()
            for i in range(attributes_codes.size()):
                new_attr = S57Attribute()
                new_attr.code = attributes_codes[i]
                new_attr.acronym = attributes_acronyms[i]
                new_attr.name = attributes_names[i]
                new_attr.value = attributes_values[i]
                attrs.append(new_attr)
            return attrs

    property prim:
        def __get__(self):
            return deref(self._p).prim()

    property xys:
        def __get__(self):
            points = list()

            geo2s = deref(self._p).xys()
            for pnt in geo2s:
                new_pnt = Geo2()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property geo2s:
        def __get__(self):
            points = list()

            geo2s = deref(self._p).geometry_geo2s()
            for pnt in geo2s:
                new_pnt = Geo2()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property geo3s:
        def __get__(self):
            points = list()

            geo3s = deref(self._p).geometry_geo3s()
            for pnt in geo3s:
                new_pnt = Geo3()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property point_geo2s:
        def __get__(self):
            points = list()

            geo2s = deref(self._p).point_geo2s()
            for pnt in geo2s:
                new_pnt = Geo2()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property point_geo3s:
        def __get__(self):
            points = list()

            geo3s = deref(self._p).point_geo3s()
            for pnt in geo3s:
                new_pnt = Geo3()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property line_geo2s:
        def __get__(self):
            points = list()

            geo2s = deref(self._p).line_geo2s()
            for pnt in geo2s:
                new_pnt = Geo2()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property area_geo2s:
        def __get__(self):
            points = list()

            geo2s = deref(self._p).area_geo2s()
            for pnt in geo2s:
                new_pnt = Geo2()
                new_pnt.clone(&pnt)
                points.append(new_pnt)

            return points

    property centroid:
        def __get__(self):
            cdef _Geo2 geo2
            cdef _Geo3 geo3

            # first, we look at geo2 points
            if len(self.geo2s) > 0:
                new_geo2 = Geo2()
                geo2 = deref(self._p).centroid_geo2s()
                new_geo2.clone(&geo2)
                return new_geo2

            # if we didn't find, it might be a sounding feature (geo3 points)
            if len(self.geo3s) > 0:
                new_geo3 = Geo3()
                geo3 = deref(self._p).centroid_geo3s()
                new_geo3.clone(&geo3)
                return new_geo3

            raise RuntimeError("unable to retrieve points to calculate centroid")

    def __str__(self):
        return deref(self._p).info().decode()

    def feature_info(self):
        msg = str()

        msg += "object code: [%s] %s (%s)\n\n" % (self.code, self.acronym, self.label)

        msg += "attributes:\n"
        for attr in self.attributes:
            msg += "> [%s] %s (%s): %s\n" % (attr.code, attr.acronym, attr.name, attr.value)

        geo2s = self.geo2s
        geo3s = self.geo3s
        if (len(geo2s) > 0) or (len(geo3s) > 0):
            msg += "\npoints:\n"
            for geo2 in geo2s:
                msg += "> (%s, %s)\n" % (geo2.x, geo2.y)
            for geo3 in geo3s:
                msg += "> (%s, %s, %s)\n" % (geo3.x, geo3.y, geo3.z)
            msg += "\ncentroid: %s\n" % self.centroid

        return msg

cdef class S57Record11:
    cdef shared_ptr[_S57Record11] _p
    cdef clone(self, _S57Record11* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record11())

    cdef clone(self, _S57Record11* ptr):
        self._p.reset(new _S57Record11(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record12:
    cdef shared_ptr[_S57Record12] _p
    cdef clone(self, _S57Record12* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record12())

    cdef clone(self, _S57Record12* ptr):
        self._p.reset(new _S57Record12(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record13:
    cdef shared_ptr[_S57Record13] _p
    cdef clone(self, _S57Record13* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record13())

    cdef clone(self, _S57Record13* ptr):
        self._p.reset(new _S57Record13(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57Record14:
    cdef shared_ptr[_S57Record14] _p
    cdef clone(self, _S57Record14* ptr)

    def __cinit__(self):
        self._p.reset(new _S57Record14())

    cdef clone(self, _S57Record14* ptr):
        self._p.reset(new _S57Record14(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()

cdef class S57File:
    cdef shared_ptr[_S57File] _p
    cdef clone(self, _S57File* ptr)

    def __cinit__(self):
        self._p.reset(new _S57File())

    cdef clone(self, _S57File* ptr):
        self._p.reset(new _S57File(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property rec01s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec01s:
                tmp = S57Record01()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec02s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec02s:
                tmp = S57Record02()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec03s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec03s:
                tmp = S57Record03()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec04s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec04s:
                tmp = S57Record04()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec05s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec05s:
                tmp = S57Record05()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec06s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec06s:
                tmp = S57Record06()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec07s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec07s:
                tmp = S57Record07()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec08s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec08s:
                tmp = S57Record08()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec09s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec09s:
                tmp = S57Record09()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec10s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec10s:
                tmp = S57Record10()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec11s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec11s:
                tmp = S57Record11()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec12s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec12s:
                tmp = S57Record12()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec13s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec13s:
                tmp = S57Record13()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    property rec14s:
        def __get__(self):
            recs = list()
            for rec in deref(self._p).rec14s:
                tmp = S57Record14()
                tmp.clone(&rec)
                recs.append(tmp)
            return recs

    def __str__(self):
        return deref(self._p).info().decode()

# noinspection protected-member
cdef class S57:
    cdef shared_ptr[_S57] _p

    def __cinit__(self):
        self._p.reset(new _S57())

    property input_s57file:
        def __get__(self):
            s = S57File()
            s57file = deref(self._p).input_s57file()
            s.clone(&s57file)
            return s

    def set_input_filename(self, filename: str ):
        deref(self._p).set_input_filename(filename=filename.encode())

    def input_filename(self):
        return deref(self._p).input_filename().decode()

    def set_input_blob(self, bytes blob):
        deref(self._p).set_input_blob(blob)

    def input_blob_size(self):
        return deref(self._p).input_blob_size()

    def read(self):
        deref(self._p).read()

    def set_output_filename(self, filename: str):
        deref(self._p).set_output_filename(filename=filename.encode())

    def output_filename(self):
        return deref(self._p).output_filename().decode()

    def write(self):
        deref(self._p).write()

    def create_soundings_file(self, filename: str, geo3s, list_of_list: bool=False ):
        warnings.warn(
            "The Cython create_soundings_file() is deprecated since hyo2.enc v.1.4.0.",
            category=FutureWarning,
        )
        cdef vector[_Geo3] vec_geo3

        if list_of_list:
            for m in range(len(geo3s[0])):
                pnt = Geo3()
                pnt.x = geo3s[0][m]
                pnt.y = geo3s[1][m]
                pnt.z = geo3s[2][m]
                # print("- %s" % pnt)
                vec_geo3.push_back(deref(pnt._p))
        else:
            for m in range(len(geo3s)):
                pnt = Geo3()
                pnt.x = geo3s[m][0]
                pnt.y = geo3s[m][1]
                pnt.z = geo3s[m][2]
                vec_geo3.push_back(deref(pnt._p))

        deref(self._p).create_soundings_file(filename=filename.encode(), geo3s=vec_geo3, splitting=True)

    def create_blue_notes_file(self, filename: str, geo2notes, list_of_list: bool=True ):
        warnings.warn(
            "The Cython create_blue_notes_file() is deprecated since hyo2.enc v.1.4.0.",
            category=FutureWarning,
        )
        cdef vector[_Geo2] vec_geo2
        cdef vector[string] vec_note
        cdef vector[string] vec_info
        cdef bint has_info

        if list_of_list:
            has_info = len(geo2notes) == 4
            for m in range(len(geo2notes[0])):
                pnt = Geo2()
                pnt.x = geo2notes[0][m]
                pnt.y = geo2notes[1][m]
                vec_geo2.push_back(deref(pnt._p))
                vec_note.push_back(geo2notes[2][m].encode())
                if has_info:
                    vec_info.push_back(geo2notes[3][m].encode())
        else:
            has_info = len(geo2notes[0]) == 4
            for m in range(len(geo2notes)):
                pnt = Geo2()
                pnt.x = geo2notes[m][0]
                pnt.y = geo2notes[m][1]
                vec_geo2.push_back(deref(pnt._p))
                vec_note.push_back(geo2notes[m][2].encode())
                if has_info:
                    vec_info.push_back(geo2notes[m][3].encode())

        if has_info:
            deref(self._p).create_blue_notes_file(filename=filename.encode(), geo2s=vec_geo2, notes=vec_note,
                                                  infos=vec_info)
        else:
            deref(self._p).create_blue_notes_file(filename=filename.encode(), geo2s=vec_geo2, notes=vec_note)

    def create_tin_file(self, filename: str, geo2edges_a, geo2edges_b, list_of_list: bool=True ):
        warnings.warn(
            "The Cython create_tin_file() is deprecated since hyo2.enc v.1.4.0.",
            category=FutureWarning,
        )
        cdef vector[_Geo2] vec_geo2_a
        cdef vector[_Geo2] vec_geo2_b

        if list_of_list:
            for m in range(len(geo2edges_a[0])):
                pnt_a = Geo2()
                pnt_a.x = geo2edges_a[0][m]
                pnt_a.y = geo2edges_a[1][m]
                vec_geo2_a.push_back(deref(pnt_a._p))

                pnt_b = Geo2()
                pnt_b.x = geo2edges_b[0][m]
                pnt_b.y = geo2edges_b[1][m]
                vec_geo2_b.push_back(deref(pnt_b._p))

        else:
            for m in range(len(geo2edges_a)):
                pnt_a = Geo2()
                pnt_a.x = geo2edges_a[m][0]
                pnt_a.y = geo2edges_a[m][1]
                vec_geo2_a.push_back(deref(pnt_a._p))

                pnt_b = Geo2()
                pnt_b.x = geo2edges_b[m][0]
                pnt_b.y = geo2edges_b[m][1]
                vec_geo2_b.push_back(deref(pnt_b._p))

        deref(self._p).create_tin_file(filename=filename.encode(), geo2s_a=vec_geo2_a, geo2s_b=vec_geo2_b)

    def depth_truncate(self, filename: str, precision: int):
        warnings.warn(
            "The Cython depth_truncate() is deprecated since hyo2.enc v.1.4.0.",
            category=FutureWarning,
        )
        deref(self._p).depth_truncate(filename=filename.encode(), precision=precision)

    def __str__(self):
        msg = "<S57>"
        return msg
