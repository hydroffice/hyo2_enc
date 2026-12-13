import pyximport

pyximport.install()

import logging
import os.path

# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.logging import set_logging
# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.testing import Testing
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.synthetic_data import SyntheticData
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.s57.s57 import S57

logger = logging.getLogger(__name__)
set_logging(ns_list=["hyo2.enc"])


testing = Testing()
output_folder = testing.output_data_folder()
list_of_points_path = os.path.join(output_folder, "s57_SOUNDINGS_lop.000")
if os.path.exists(list_of_points_path):
    os.remove(list_of_points_path)
list_of_lists_path = os.path.join(output_folder, "s57_SOUNDINGS_lol.000")
if os.path.exists(list_of_lists_path):
    os.remove(list_of_lists_path)

as_lol = False
lop = SyntheticData.create_soundings(as_list_of_lists=as_lol)
logger.debug(f"{lop=}")
S57().create_soundings_file(filename=list_of_points_path, geo3s=lop, list_of_list=as_lol)

as_lol = True
lol = SyntheticData.create_soundings(as_list_of_lists=as_lol)
logger.debug(f"{lol=}")
S57().create_soundings_file(filename=list_of_lists_path, geo3s=lol, list_of_list=as_lol)
