import logging

from hyo2.enc.app.encx.gui import gui
from hyo2.abc2.lib.logging import set_logging

set_logging(ns_list=['hyo2.enc.app.encx', 'hyo2.iso8211', 'hyo2.s57'])

gui()
