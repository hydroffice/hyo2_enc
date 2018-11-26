import os
import logging
logger = logging.getLogger()
logger.setLevel(logging.NOTSET)
ch = logging.StreamHandler()
ch.setLevel(logging.DEBUG)  # change to WARNING to reduce verbosity, DEBUG for high verbosity
ch_formatter = logging.Formatter('%(levelname)-9s %(name)s.%(funcName)s:%(lineno)d > %(message)s')
ch.setFormatter(ch_formatter)
logger.addHandler(ch)

import sys
from PySide import QtGui, QtCore
from .encx import EncX
from . import __version__ as app_version
from . import __doc__ as app_name

here = os.path.abspath(os.path.dirname(__file__))  # to be overloaded
media = os.path.join(here, "media")

# app
app = QtGui.QApplication(sys.argv)
app.setApplicationName('%s %s' % (app_name, app_version))
app.setOrganizationName("HydrOffice")
app.setOrganizationDomain("hyo.org")

# main window
mw = QtGui.QMainWindow()
mw.setWindowTitle('HydrOffice %s %s' % (app_name, app_version))
mw.setMinimumSize(400, 250)
mw.resize(800, 600)
# set icons
icon_info = QtCore.QFileInfo(os.path.join(media, 'favicon.png'))
mw.setWindowIcon(QtGui.QIcon(icon_info.absoluteFilePath()))
if (sys.platform == 'win32') or (os.name is "nt"):  # is_windows()
    try:
        # This is needed to display the app icon on the taskbar on Windows 7
        import ctypes
        app_id = '%s v.%s' % (app_name, app_version)
        ctypes.windll.shell32.SetCurrentProcessExplicitAppUserModelID(app_id)
    except AttributeError as e:
        logger.debug("Unable to change app icon: %s" % e)

# enc x widget
encx = EncX(main_win=mw)
mw.setCentralWidget(encx)

mw.show()
app.exec_()
