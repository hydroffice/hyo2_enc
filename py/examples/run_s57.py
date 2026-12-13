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
logger.debug("%s" % s57file)
logger.debug("is valid: %s\n" % s57file.is_valid)

# inspect the read REC1
rec01s = s57file.rec01s
for rec in rec01s:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)

# inspect the read REC2
rec02s = s57file.rec02s
for rec in rec02s:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)

# inspect the read REC10
rec10s = s57file.rec10s
for rec in rec10s[:2]:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)

# inspect the read REC11
rec11s = s57file.rec11s
for rec in rec11s[:2]:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)

# inspect the read REC12
rec12s = s57file.rec12s
for rec in rec12s[:2]:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)

# inspect the read REC13
rec13s = s57file.rec13s
for rec in rec13s[:2]:
    logger.debug("%s" % rec)
    logger.debug("is valid: %s" % rec.is_valid)
