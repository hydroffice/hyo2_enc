import os
import sys
import traceback
from PySide6 import QtCore, QtWidgets

import logging

from hyo2.abc2.app.app_style.app_style import AppStyle
from hyo2.enc.app.encx import app_info
from hyo2.enc.app.encx.mainwin import MainWin
from hyo2.enc.app.encx.encx import ENCX

logger = logging.getLogger(__name__)


def qt_custom_handler(error_type: QtCore.QtMsgType, error_context: QtCore.QMessageLogContext, message: str):
    logger.info("Qt error: %s [%s] -> %s"
                % (error_type, error_context, message))

    for line in traceback.format_stack():
        logger.debug("- %s" % line.strip())


QtCore.qInstallMessageHandler(qt_custom_handler)


def gui():
    """Run the ENCX gui"""

    here = os.path.abspath(os.path.dirname(__file__))  # to be overloaded
    media = os.path.join(here, "media")

    # app
    app = QtWidgets.QApplication(sys.argv)
    app.setApplicationName('%s %s' % (app_info.app_name, app_info.app_version))
    app.setOrganizationName("HydrOffice")
    app.setOrganizationDomain("hyo.org")
    AppStyle.apply(app=app)

    # main window
    main_win = MainWin()
    # enc x widget
    encx = ENCX(main_win=main_win)
    main_win.setCentralWidget(encx)
    sys.excepthook = main_win.exception_hook  # install the exception hook
    main_win.show()

    sys.exit(app.exec_())
