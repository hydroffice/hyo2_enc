# from libcpp.string cimport string
from cython.operator cimport dereference as deref


cdef class Leader:

    def __cinit__(self):
        self._p.reset(new _Leader())

    cdef clone(self, _Leader* ptr):
        self._p.reset(new _Leader(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Directory:

    def __cinit__(self):
        self._p.reset(new _Directory())

    cdef clone(self, _Directory* ptr):
        self._p.reset(new _Directory(deref(ptr)))

    def validate(self, Leader ldr):
        deref(self._p).validate(deref(ldr._p))

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Uda:

    def __cinit__(self):
        self._p.reset(new _Uda())

    cdef clone(self, _Uda* ptr):
        self._p.reset(new _Uda(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Dda:

    def __cinit__(self):
        self._p.reset(new _Dda())

    cdef clone(self, _Dda* ptr):
        self._p.reset(new _Dda(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Ddr:

    def __cinit__(self):
        self._p.reset(new _Ddr())

    cdef clone(self, _Ddr* ptr):
        self._p.reset(new _Ddr(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property leader:
        def __get__(self):
            l = Leader()
            l.clone(&deref(self._p).ldr)
            return l

    property directory:
        def __get__(self):
            d = Directory()
            d.clone(&deref(self._p).dir)
            return d

    property dda:
        def __get__(self):
            d = Dda()
            d.clone(&deref(self._p).dda)
            return d

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Dr:

    def __cinit__(self):
        self._p.reset(new _Dr())

    cdef clone(self, _Dr* ptr):
        self._p.reset(new _Dr(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property leader:
        def __get__(self):
            l = Leader()
            l.clone(&deref(self._p).ldr)
            return l

    property directory:
        def __get__(self):
            d = Directory()
            d.clone(&deref(self._p).dir)
            return d

    property uda:
        def __get__(self):
            u = Uda()
            u.clone(&deref(self._p).uda)
            return u

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Ddf:

    def __cinit__(self):
        self._p.reset(new _Ddf())

    cdef clone(self, _Ddf* ptr):
        self._p.reset(new _Ddf(deref(ptr)))

    def validate(self):
        deref(self._p).validate()

    property is_valid:
        def __get__(self):
            return deref(self._p).is_valid
        def __set__(self, bint value):
            deref(self._p).is_valid = value

    property ddr:
        def __get__(self):
            d = Ddr()
            d.clone(&deref(self._p).ddr)
            return d

    property drs:
        def __get__(self):
            idxs = list()
            for idx in deref(self._p).drs:
                d = Dr()
                d.clone(&idx)
                idxs.append(d)
            return idxs

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Index:

    def __cinit__(self):
        self._p.reset(new _Index())

    cdef clone(self, _Index* ptr):
        self._p.reset(new _Index(deref(ptr)))

    property id:
        def __get__(self):
            return deref(self._p).id

    property idx:
        def __get__(self):
            return deref(self._p).idx

    property offset:
        def __get__(self):
            return deref(self._p).offset

    property rec_len:
        def __get__(self):
            return deref(self._p).rec_len

    def __str__(self):
        return deref(self._p).info().decode()


cdef class Iso8211:

    def __cinit__(self):
        self._p.reset(new _Iso8211())

    property input_ddf:
        def __get__(self):
            d = Ddf()
            ddf = deref(self._p).input_ddf()
            d.clone(&ddf)
            return d

    property input_indices:
        def __get__(self):
            idxs = list()
            for idx in deref(self._p).parser.indices:
                tmp = Index()
                tmp.clone(&idx)
                idxs.append(tmp)
            return idxs

    def set_input_filename(self, str filename):
        deref(self._p).set_input_filename(filename=filename.encode())

    def input_filename(self):
        return deref(self._p).input_filename().decode()

    def set_output_filename(self, str filename):
        deref(self._p).set_output_filename(filename=filename.encode())

    def output_filename(self):
        return deref(self._p).output_filename().decode()

    def set_input_blob(self, bytes blob):
        deref(self._p).set_input_blob(blob)

    def read(self):
        deref(self._p).read()

    def write(self):
        deref(self._p).write()

    def blob_size(self):
        return deref(self._p).input_blob_size()

    def __str__(self):
        msg = "Records: %d\n" % len(self.input_indices)
        for i, idx in enumerate(self.input_indices):
            msg += "- %03d %s\n" % (i, idx)
        return msg
