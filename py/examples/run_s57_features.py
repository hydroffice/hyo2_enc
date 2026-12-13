import pyximport

pyximport.install()

import logging

# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.logging import set_logging
# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.testing import Testing
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.s57.s57 import S57

logger = logging.getLogger(__name__)
set_logging(ns_list=["hyo2.enc"])

testing = Testing()

test_enc = testing.input_test_files(ext=".000")[0]

s57 = S57()

# set the file to open
s57.set_input_filename(test_enc)
file_from_s57 = s57.input_filename()
logger.debug("file: %s" % file_from_s57)

# read and parse the content
s57.read()
logger.debug("size: %s" % s57.input_blob_size())
logger.debug("parsed")

# inspect the read S57File
s57file = s57.input_s57file
logger.debug("S57file valid: %s\n" % s57file.is_valid)

# inspect the read REC10
recs = s57file.rec10s
for rec in recs:

    logger.debug(" - [%s] %s (%s)" % (rec.code, rec.acronym, rec.label))
    logger.debug("   - prim: %d" % rec.prim)
    logger.debug("   - attributes")
    for attr in rec.attributes:
        logger.debug(
            "     [%s] %s (%s): %s" % (attr.code, attr.acronym, attr.name, attr.value),
        )
    logger.debug("   - points:")
    for geo2 in rec.geo2s:
        logger.debug("     (%s, %s)" % (geo2.x, geo2.y))
    for geo3 in rec.geo3s:
        logger.debug("     (%s, %s, %s)" % (geo3.x, geo3.y, geo3.z))
    logger.debug("   - centroid: %s" % rec.centroid)

    logger.debug("   - geom:")
    if rec.prim == 1:
        for geo2 in rec.point_geo2s:
            logger.debug("     (%s, %s)" % (geo2.x, geo2.y))
        for geo3 in rec.point_geo3s:
            logger.debug("     (%s, %s, %s)" % (geo3.x, geo3.y, geo3.z))
    elif rec.prim == 2:
        for geo2 in rec.line_geo2s:
            logger.debug("     (%s, %s)" % (geo2.x, geo2.y))
    elif rec.prim == 3:
        for geo2 in rec.area_geo2s:
            logger.debug("     (%s, %s)" % (geo2.x, geo2.y))

# inspect the read REC2
recs = s57file.rec02s
for rec in recs:
    logger.debug("rec02:\n%s" % rec)
    logger.debug("dspm:\n%s" % rec.dspm)
    logger.debug("cscl:\n%d" % rec.dspm.cscl)
