from PySide import QtGui
from PySide import QtCore

import logging
logger = logging.getLogger(__name__)

from .s57features_tree import S57FeaturesTree
from hyo.s57.s57 import S57


class S57FeaturesTab(QtGui.QMainWindow):

    def __init__(self, par_win=None):
        QtGui.QMainWindow.__init__(self)
        self.par_win = par_win
        self.s57 = None

        frame = QtGui.QFrame()
        self.setCentralWidget(frame)

        # -- add an horizontal layout
        hbox = QtGui.QHBoxLayout()
        hbox.setSpacing(0)
        hbox.setContentsMargins(0, 0, 0, 0)
        frame.setLayout(hbox)

        # -- add a splitter
        self.h_splitter = QtGui.QSplitter(self)
        self.h_splitter.setOrientation(QtCore.Qt.Horizontal)
        self.h_splitter.setContentsMargins(0, 0, 0, 0)
        hbox.addWidget(self.h_splitter)

        # --- add a tree
        self.tree = S57FeaturesTree(par_win=self)
        self.h_splitter.addWidget(self.tree)

        # --- add a text viewer
        self.viewer = QtGui.QTextEdit()
        # create a monospace font
        font = QtGui.QFont()
        font.setFamily("Courier")
        font.setStyleHint(QtGui.QFont.Monospace)
        font.setFixedPitch(True)
        font.setPointSize(9)
        metrics = QtGui.QFontMetrics(font)
        self.viewer.setFont(font)
        self.viewer.setLineWrapMode(QtGui.QTextEdit.NoWrap)
        # set the tab size
        self.viewer.setTabStopWidth(2 * metrics.width(' '))
        self.h_splitter.addWidget(self.viewer)
        self.viewer.setReadOnly(True)

        # set stretch
        self.h_splitter.setStretchFactor(0, 2)
        self.h_splitter.setStretchFactor(1, 4)

    def load_s57(self, s57_path):
        # reset
        self.clear_data()
        self.s57 = S57()
        self.s57.set_input_filename(s57_path)

        # read and parse the content
        try:
            self.s57.read()
            logger.debug('byte-content read: %sB' % self.s57.input_blob_size())
            logger.debug('successfully parsed')
        except RuntimeError as e:
            msg = 'Error reading the byte content of %s: %s' % (s57_path, e)
            QtGui.QMessageBox.critical(self, "Reading Error", msg, QtGui.QMessageBox.Ok)
            return False

        # pass the ddf to the tree after having set the viewer
        self.tree.set_viewer(self.viewer)
        success = self.tree.show_s57(s57=self.s57)
        if not success:
            msg = 'Error loading tree for %s' % s57_path
            QtGui.QMessageBox.critical(self, "Loading Tree Error", msg, QtGui.QMessageBox.Ok)
            return False

        return True

    def clear_data(self):
        logger.debug('clear data')
        self.s57 = None
        self.tree.clear_data()
        self.viewer.clear()
