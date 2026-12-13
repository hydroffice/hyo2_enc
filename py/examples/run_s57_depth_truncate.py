import pyximport

pyximport.install()

import logging
import os.path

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

out_enc = os.path.join(testing.output_data_folder(),
    f"{os.path.splitext(os.path.basename(test_enc))[0]}_trunc.000")

s57 = S57()

# set the file to open
s57.set_input_filename(test_enc)
file_from_s57 = s57.input_filename()
logger.debug("file: %s" % file_from_s57)

# read and parse the content
s57.read()
logger.debug("size: %s" % s57.input_blob_size())

s57.depth_truncate(out_enc, 1)
logger.debug("truncated")
