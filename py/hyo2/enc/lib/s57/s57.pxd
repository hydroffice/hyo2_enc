from ._s57 cimport _Geo2, get_geo2_x, set_geo2_x, get_geo2_y, set_geo2_y, \
    _Geo3, get_geo3_x, get_geo3_y, get_geo3_z, set_geo3_x, set_geo3_y, set_geo3_z, \
    _DSPM

from ._s57 cimport _S57Record01, _S57Record02, _S57Record03, _S57Record04, _S57Record05, _S57Record06, _S57Record07,\
    _S57Record08, _S57Record09, _S57Record10, _S57Record11, _S57Record12, _S57Record13, _S57Record14, _S57File, _S57

from .memory cimport shared_ptr
from libcpp.vector cimport vector
from libcpp.string cimport string


cdef class Geo2:
    cdef shared_ptr[_Geo2] _p
    cdef clone(self, _Geo2* ptr)

cdef class Geo3:
    cdef shared_ptr[_Geo3] _p
    cdef clone(self, _Geo3* ptr)

cdef class DSPM:
    cdef shared_ptr[_DSPM] _p
    cdef clone(self, _DSPM* ptr)

cdef class S57Record01:
    cdef shared_ptr[_S57Record01] _p
    cdef clone(self, _S57Record01* ptr)

cdef class S57Record02:
    cdef shared_ptr[_S57Record02] _p
    cdef clone(self, _S57Record02* ptr)

cdef class S57Record03:
    cdef shared_ptr[_S57Record03] _p
    cdef clone(self, _S57Record03* ptr)

cdef class S57Record04:
    cdef shared_ptr[_S57Record04] _p
    cdef clone(self, _S57Record04* ptr)

cdef class S57Record05:
    cdef shared_ptr[_S57Record05] _p
    cdef clone(self, _S57Record05* ptr)

cdef class S57Record06:
    cdef shared_ptr[_S57Record06] _p
    cdef clone(self, _S57Record06* ptr)

cdef class S57Record07:
    cdef shared_ptr[_S57Record07] _p
    cdef clone(self, _S57Record07* ptr)

cdef class S57Record08:
    cdef shared_ptr[_S57Record08] _p
    cdef clone(self, _S57Record08* ptr)

cdef class S57Record09:
    cdef shared_ptr[_S57Record09] _p
    cdef clone(self, _S57Record09* ptr)

cdef class S57Attribute:
    cdef unsigned short code
    cdef string acronym
    cdef string name
    cdef string value

cdef class S57Record10:
    cdef shared_ptr[_S57Record10] _p
    cdef clone(self, _S57Record10* ptr)

cdef class S57Record11:
    cdef shared_ptr[_S57Record11] _p
    cdef clone(self, _S57Record11* ptr)

cdef class S57Record12:
    cdef shared_ptr[_S57Record12] _p
    cdef clone(self, _S57Record12* ptr)

cdef class S57Record13:
    cdef shared_ptr[_S57Record13] _p
    cdef clone(self, _S57Record13* ptr)

cdef class S57Record14:
    cdef shared_ptr[_S57Record14] _p
    cdef clone(self, _S57Record14* ptr)

cdef class S57File:
    cdef shared_ptr[_S57File] _p
    cdef clone(self, _S57File* ptr)

cdef class S57:
    cdef shared_ptr[_S57] _p