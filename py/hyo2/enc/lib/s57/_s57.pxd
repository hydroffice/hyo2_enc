from libcpp.string cimport string
from libcpp.vector cimport vector
from libc.stdint cimport uint8_t
from libc.stdint cimport uint32_t


cdef extern from "s57/data/geometries.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _Geo2 "hyo::geo2":
        _Geo2()
        _Geo2( const _Geo2& other )

    # noinspection pep8-naming
    cdef cppclass _Geo3 "hyo::geo3":
        _Geo3()
        _Geo3( const _Geo3& other )

    cdef double get_geo2_x(_Geo2 pnt) except +
    cdef void set_geo2_x(_Geo2 pnt, double value) except +
    cdef double get_geo2_y(_Geo2 pnt) except +
    cdef void set_geo2_y(_Geo2 pnt, double value) except +

    cdef double get_geo3_x(_Geo3 pnt) except +
    cdef void set_geo3_x(_Geo3 pnt, double value) except +
    cdef double get_geo3_y(_Geo3 pnt) except +
    cdef void set_geo3_y(_Geo3 pnt, double value) except +
    cdef double get_geo3_z(_Geo3 pnt) except +
    cdef void set_geo3_z(_Geo3 pnt, double value) except +

cdef extern from "s57/data/fields.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _DSPM "hyo::DSPM":
        _DSPM()
        _DSPM( const _DSPM& other )
        void validate() except +
        string info() except +
        # members
        uint32_t rcid, cscl, comf, somf
        uint8_t rcnm, hdat, vdat, sdat, duni, huni, puni, coun
        string comt
        bint is_valid

cdef extern from "s57/data/record01.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record01 "hyo::S57Record01":
        _S57Record01()
        _S57Record01( const _S57Record01& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record02.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record02 "hyo::S57Record02":
        _S57Record02()
        _S57Record02( const _S57Record02& other )
        void validate() except +
        string info() except +
        # members
        _DSPM dspm
        bint is_valid

cdef extern from "s57/data/record03.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record03 "hyo::S57Record03":
        _S57Record03()
        _S57Record03( const _S57Record03& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record04.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record04 "hyo::S57Record04":
        _S57Record04()
        _S57Record04( const _S57Record04& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record05.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record05 "hyo::S57Record05":
        _S57Record05()
        _S57Record05( const _S57Record05& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record06.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record06 "hyo::S57Record06":
        _S57Record06()
        _S57Record06( const _S57Record06& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record07.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record07 "hyo::S57Record07":
        _S57Record07()
        _S57Record07( const _S57Record07& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record08.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record08 "hyo::S57Record08":
        _S57Record08()
        _S57Record08( const _S57Record08& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record09.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record09 "hyo::S57Record09":
        _S57Record09()
        _S57Record09( const _S57Record09& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record10.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record10 "hyo::S57Record10":
        _S57Record10()
        _S57Record10( const _S57Record10& other )
        unsigned short code() except +
        string acronym() except +
        string label() except +
        vector[unsigned short] attributes_codes() except +
        vector[string] attributes_acronyms() except +
        vector[string] attributes_names() except +
        vector[string] attributes_values() except +
        vector[_Geo2] xys() except +
        vector[_Geo2] point_geo2s() except +
        vector[_Geo3] point_geo3s() except +
        vector[_Geo2] line_geo2s() except +
        vector[_Geo2] area_geo2s() except +
        vector[_Geo2] geometry_geo2s() except +
        vector[_Geo3] geometry_geo3s() except +
        uint8_t prim() except +
        _Geo3 centroid_geo3s() except +
        _Geo2 centroid_geo2s() except +
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record11.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record11 "hyo::S57Record11":
        _S57Record11()
        _S57Record11( const _S57Record11& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record12.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record12 "hyo::S57Record12":
        _S57Record12()
        _S57Record12( const _S57Record12& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record13.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record13 "hyo::S57Record13":
        _S57Record13()
        _S57Record13( const _S57Record13& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/record14.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57Record14 "hyo::S57Record14":
        _S57Record14()
        _S57Record14( const _S57Record14& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid

cdef extern from "s57/data/s57file.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57File "hyo::S57File":
        _S57File()
        _S57File( const _S57File& other )
        void validate() except +
        string info() except +
        # members
        bint is_valid
        vector[_S57Record01] rec01s
        vector[_S57Record02] rec02s
        vector[_S57Record03] rec03s
        vector[_S57Record04] rec04s
        vector[_S57Record05] rec05s
        vector[_S57Record06] rec06s
        vector[_S57Record07] rec07s
        vector[_S57Record08] rec08s
        vector[_S57Record09] rec09s
        vector[_S57Record10] rec10s
        vector[_S57Record11] rec11s
        vector[_S57Record12] rec12s
        vector[_S57Record13] rec13s
        vector[_S57Record14] rec14s

cdef extern from "s57/interface/s57file_parser.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57FileParser "hyo::S57FileParser":
        _S57FileParser()
        void set_input_filename(string filename) except +
        string input_filename() except +
        void set_blob(string blob) except +
        size_t input_blob_size() except +
        void read() except +

        _S57File s57file

cdef extern from "s57/interface/s57file_dumper.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57FileDumper "hyo::S57FileDumper":
        _S57FileDumper()

        void set_output_filename(string filename) except +
        string output_filename() except +
        void write() except +

        _S57File s57file

cdef extern from "s57/s57.h" namespace "hyo":
    # noinspection pep8-naming
    cdef cppclass _S57 "hyo::S57":
        _S57()

        void set_input_filename(string filename) except +
        string input_filename() except +
        void set_input_blob(string blob) except +
        size_t input_blob_size() except +
        _S57File input_s57file() except +
        void read() except +

        void set_output_filename(string filename) except +
        string output_filename() except +
        void set_output_s57file( _S57File s57file ) except +
        void write() except +

        void create_soundings_file(string filename, vector[_Geo3] geo3s, bint splitting) except +
        void create_blue_notes_file(string filename, vector[_Geo2] geo2s, vector[string] notes) except +
        void create_blue_notes_file(string filename, vector[_Geo2] geo2s, vector[string] notes, vector[string] infos) except +
        void create_tin_file(string filename, vector[_Geo2] geo2s_a, vector[_Geo2] geo2s_b) except +
        void depth_truncate(string filename, int precision) except +

        # members
        _S57FileParser parser
        _S57FileDumper dumper
