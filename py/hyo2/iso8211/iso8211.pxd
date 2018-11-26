from ._iso8211 cimport  _Leader, _Directory, _Dda, _Uda, _Ddr, _Dr, _Ddf, _Index, _Iso8211

from .memory cimport shared_ptr

cdef class Leader:
    cdef shared_ptr[_Leader] _p
    cdef clone(self, _Leader* ptr)

cdef class Directory:
    cdef shared_ptr[_Directory] _p
    cdef clone(self, _Directory* ptr)

cdef class Uda:
    cdef shared_ptr[_Uda] _p
    cdef clone(self, _Uda* ptr)

cdef class Dda:
    cdef shared_ptr[_Dda] _p
    cdef clone(self, _Dda* ptr)

cdef class Ddr:
    cdef shared_ptr[_Ddr] _p
    cdef clone(self, _Ddr* ptr)

cdef class Dr:
    cdef shared_ptr[_Dr] _p
    cdef clone(self, _Dr* ptr)

cdef class Ddf:
    cdef shared_ptr[_Ddf] _p
    cdef clone(self, _Ddf* ptr)

cdef class Index:
    cdef shared_ptr[_Index] _p
    cdef clone(self, _Index* ptr)

cdef class Iso8211:
    cdef shared_ptr[_Iso8211] _p