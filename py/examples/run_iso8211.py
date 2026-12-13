import pyximport

pyximport.install()

import logging

# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.logging import set_logging
# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.testing import Testing
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.iso8211.iso8211 import Iso8211

logger = logging.getLogger(__name__)
set_logging(ns_list=["hyo2.enc"])

testing = Testing()

test_enc = testing.input_test_files(ext=".000")[0]

iso = Iso8211()

# set the file to open
iso.set_input_filename(test_enc)
file_from_iso = iso.input_filename()
logger.debug("file: %s" % file_from_iso)

# read and parse the content
iso.read()
logger.debug("size: %s" % iso.blob_size())
logger.debug("parsed")

# inspect the read DDF
ddf = iso.input_ddf
logger.debug("%s" % ddf)
logger.debug("is valid: %s\n" % ddf.is_valid)

# inspect the read DDR
ddr = ddf.ddr
logger.debug("%s" % ddr)
logger.debug("is valid: %s" % ddr.is_valid)

# inspect the read DDR Leader
ddr_ldr = ddr.leader
logger.debug("%s" % ddr_ldr)
logger.debug("is valid: %s\n" % ddr_ldr.is_valid)

# inspect the read DDR Directory
ddr_dir = ddr.directory
logger.debug("%s" % ddr_dir)
logger.debug("is valid: %s\n" % ddr_dir.is_valid)

# inspect the read DDR DDA
ddr_dda = ddr.dda
logger.debug("%s" % ddr_dda)
logger.debug("is valid: %s\n" % ddr_dda.is_valid)

# inspect the read DRS
drs = ddf.drs
for dr in drs[1922:1924]:
    logger.debug("%s" % dr)
    logger.debug("is valid: %s" % dr.is_valid)

    # inspect the read DDR Leader
    dr_ldr = dr.leader
    logger.debug("%s" % dr_ldr)
    logger.debug("is valid: %s" % dr_ldr.is_valid)

    # inspect the read DDR Directory
    dr_dir = dr.directory
    logger.debug("%s" % dr_dir)
    logger.debug("is valid: %s" % dr_dir.is_valid)

    # inspect the read DDR UDA
    dr_uda = dr.uda
    logger.debug("%s" % dr_uda)
    logger.debug("is valid: %s" % dr_uda.is_valid)
