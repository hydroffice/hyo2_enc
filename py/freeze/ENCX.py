import logging

from hyo2.encx.gui import gui
from hyo2.abc.lib.logging import set_logging

set_logging(ns_list=['hyo2.encx', 'hyo2.iso8211', 'hyo2.s57'])

gui()
