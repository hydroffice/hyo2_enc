import pyximport

pyximport.install()

import logging
import os.path
import random

# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.logging import set_logging
# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.testing import Testing
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.synthetic_data import SyntheticData
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.gdal.s57 import S57

logger = logging.getLogger(__name__)
set_logging(ns_list=["hyo2.enc"])

testing = Testing()
output_folder = testing.output_data_folder()
list_of_list = False
if list_of_list:
    test_enc = os.path.join(output_folder, "gdal_BLUE_NOTES_lol.000")
else:
    test_enc = os.path.join(output_folder, "gdal_BLUE_NOTES_lon.000")
if os.path.exists(test_enc):
    os.remove(test_enc)

list_of_list = False
geo2notes = SyntheticData.create_blue_notes(as_list_of_lists=list_of_list)
logger.debug(geo2notes)

S57.create_blue_notes_file(filename=test_enc, geo2notes=geo2notes, list_of_list=list_of_list)
