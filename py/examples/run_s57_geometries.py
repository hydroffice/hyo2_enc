import pyximport

pyximport.install()

import logging

# noinspection PyUnresolvedReferences
from hyo2.abc2.lib.logging import set_logging
# noinspection PyUnresolvedReferences
from hyo2.enc.lib.s57.s57 import Geo2, Geo3

logger = logging.getLogger(__name__)
set_logging(ns_list=["hyo2.enc"])

geo2 = Geo2()
logger.debug(geo2)

geo3 = Geo3()
logger.debug(geo3)
