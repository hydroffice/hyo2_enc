"""
Hydro-Package
ENC
"""

import os
import logging

from hyo2.abc2.lib.package.pkg_info import PkgInfo

logger = logging.getLogger(__name__)
logger.addHandler(logging.NullHandler())

name = "ENC"
__version__ = "1.4.0"
__author__ = "gmasetti@ccom.unh.edu"
__license__ = "LGPLv3 license"
__copyright__ = "Copyright 2026 University of New Hampshire, Center for Coastal and Ocean Mapping"


pkg_info = PkgInfo(
    name=name,
    version=__version__,
    author="Giuseppe Masetti(UNH,CCOM)",
    author_email="gmasetti@ccom.unh.edu",
    lic="LGPL v3",
    lic_url="https://www.hydroffice.org/license/",
    path=os.path.abspath(os.path.dirname(__file__)),
    url="https://www.hydroffice.org/catools/",
    manual_url="https://www.hydroffice.org/manuals/catools/index.html",
    support_email="encx@hydroffice.org",
    latest_url="https://www.hydroffice.org/latest/catools.txt",
    deps_dict={
        "hyo2.abc2": "hyo2.abc2",
        "gdal": "osgeo",
        "PySide6": "PySide6",
        "numpy": "numpy",
    }
)