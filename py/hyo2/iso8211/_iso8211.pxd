# cython: c_string_type=unicode, c_string_encoding=utf8
from __future__ import absolute_import, division, print_function, unicode_literals

from libcpp.string cimport string
from libcpp.vector cimport vector

cdef extern from "iso8211/data/leader.h" namespace "hyo":
    cdef cppclass _Leader "hyo::Leader":
        _Leader()
        _Leader( const _Leader& other )
        void validate() except +
        string info() except +
        bint is_valid

cdef extern from "iso8211/data/directory.h" namespace "hyo":
    cdef cppclass _Directory "hyo::Directory":
        _Directory()
        _Directory( const _Directory& other )
        void validate(_Leader) except +
        string info() except +
        bint is_valid

cdef extern from "iso8211/data/dda.h" namespace "hyo":
    cdef cppclass _Dda "hyo::Dda":
        _Dda()
        _Dda( const _Dda& other )
        void validate() except +
        string info() except +
        bint is_valid

cdef extern from "iso8211/data/uda.h" namespace "hyo":
    cdef cppclass _Uda "hyo::Uda":
        _Uda()
        _Uda( const _Uda& other )
        void validate() except +
        string info() except +
        bint is_valid

cdef extern from "iso8211/data/ddr.h" namespace "hyo":
    cdef cppclass _Ddr "hyo::Ddr":
        _Ddr()
        _Ddr( const _Ddr& other )
        void validate() except +
        string info() except +
        bint is_valid
        # workload
        _Leader ldr
        _Directory dir
        _Dda dda

cdef extern from "iso8211/data/dr.h" namespace "hyo":
    cdef cppclass _Dr "hyo::Dr":
        _Dr()
        _Dr( const _Dr& other )
        void validate() except +
        string info() except +
        bint is_valid
        # workload
        _Leader ldr
        _Directory dir
        _Uda uda

cdef extern from "iso8211/data/ddf.h" namespace "hyo":
    cdef cppclass _Ddf "hyo::Ddf":
        _Ddf()
        _Ddf( const _Ddf& other )
        void validate() except +
        string info() except +
        bint is_valid
        # workload
        _Ddr ddr
        vector[_Dr] drs

cdef extern from "iso8211/interface/structs.h" namespace "hyo":
    cdef cppclass _Index "hyo::Index":
        _Index()
        _Index( const _Index& other )
        int id
        int idx
        long long offset
        long long rec_len
        string info()

cdef extern from "iso8211/interface/ddf_parser.h" namespace "hyo":
    cdef cppclass _DdfParser "hyo::DdfParser":
        _DdfParser()

        void set_input_filename(string filename) except +
        string input_filename() except +
        void set_input_blob(string blob) except +
        size_t input_blob_size() except +
        void read() except +

        void parse() except +
        void parse_ddr() except +
        void parse_drs() except +
        void parse_dr(_Index) except +
        void clear_drs() except +
        void make_indices() except +

        _Ddf ddf
        vector[_Index] indices

cdef extern from "iso8211/interface/ddf_dumper.h" namespace "hyo":
    cdef cppclass _DdfDumper "hyo::DdfDumper":
        _DdfDumper()

        void set_output_filename(string filename) except +
        string output_filename() except +

        void write() except +
        void dump() except +
        void dump_ddr() except +
        void dump_drs() except +

        _Ddf ddf

cdef extern from "iso8211/iso8211.h" namespace "hyo":
    cdef cppclass _Iso8211 "hyo::Iso8211":
        _Iso8211()
        void set_input_filename(string filename) except +
        string input_filename() except +
        void set_input_blob(string blob) except +
        size_t input_blob_size() except +
        _Ddf input_ddf() except +
        void read() except +

        void set_output_filename(string filename) except +
        string output_filename() except +
        void set_output_ddf( _Ddf ddf ) except +
        void write() except +

        _DdfParser parser
        _DdfDumper dumper
