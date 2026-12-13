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
list_of_list = False
if list_of_list:
    test_enc = os.path.join(output_folder, "s57_TIN_lol.000")
else:
    test_enc = os.path.join(output_folder, "s57_TIN_loe.000")
if os.path.exists(test_enc):
    os.remove(test_enc)

geo2edges_a, geo2edges_b = SyntheticData.create_tin_edges(as_list_of_list=list_of_list)
logger.debug(geo2edges_a)
logger.debug(geo2edges_b)

s57 = S57()
s57.create_tin_file(
    filename=test_enc, geo2edges_a=geo2edges_a, geo2edges_b=geo2edges_b,
    list_of_list=list_of_list,
)
