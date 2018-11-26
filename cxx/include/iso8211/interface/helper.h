/// \file helper.h
/// \brief HydrOffice ISO 8211 helper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#ifndef _HYDROFFICE_ISO8211_HELPER_H_
#define _HYDROFFICE_ISO8211_HELPER_H_

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <vector>

#ifdef _MSC_VER
#if _MSC_VER >= 1600
#include <cstdint>
#else
typedef __int8              int8_t;
typedef __int16             int16_t;
typedef __int32             int32_t;
typedef __int64             int64_t;
typedef unsigned __int8     uint8_t;
typedef unsigned __int16    uint16_t;
typedef unsigned __int32    uint32_t;
typedef unsigned __int64    uint64_t;
#endif
#elif __GNUC__ >= 3
#include <cstdint>
#endif

namespace hyo {

	long long interpret_chars_as_long_long( const std::string& blob, long long start, long long size );
	int interpret_chars_as_int( const std::string& blob, long long start, long long size );
	bool interpretable_chars_as_int( const std::string& blob, long long start, long long size );
	float interpret_chars_as_float( const std::string& blob, long long start, long long size );
	double interpret_chars_as_double( const std::string& blob, long long start, long long size );

	uint32_t cast_bytes_to_uint32( std::string& blob, bool data_little_endian );
	uint16_t cast_bytes_to_uint16( std::string& blob, bool data_little_endian );
	uint8_t cast_bytes_to_uint8( std::string& blob, bool data_little_endian );
	int32_t cast_bytes_to_int32( std::string& blob, bool data_little_endian );
	int16_t cast_bytes_to_int16( std::string& blob, bool data_little_endian );
	int8_t cast_bytes_to_int8( std::string& blob, bool data_little_endian );

	std::string cast_uint32_to_bytes( uint32_t& value, bool data_little_endian );
	std::string cast_uint16_to_bytes( uint16_t& value, bool data_little_endian );
	std::string cast_uint8_to_bytes( uint8_t& value, bool data_little_endian );
	std::string cast_int32_to_bytes( int32_t& value, bool data_little_endian );
	std::string cast_int16_to_bytes( int16_t& value, bool data_little_endian );
	std::string cast_int8_to_bytes( int8_t& value, bool data_little_endian );

	std::string read_to_ft( std::string& blob, long long start );
	std::string read_to_ut( std::string& blob, long long start );
	std::string read_to_ut_or_ft( std::string& blob, long long start );
	std::vector<std::string> split_string( const std::string &text, std::string sep );
	bool is_integer( const std::string & s );

	// debug printers
	void print_blob_python_raw( std::string& blob, long long start, long long size );
	void print_blob_cpp_raw( std::string& blob, long long start, long long size );
	void print_blob_hex( std::string& blob, long long start, long long size );
	void print_blob_ascii( std::string& blob, long long start, long long size );
	std::string make_printable( std::string& blob );
	std::string make_printable( uint8_t b );
	std::string make_printable_hex( std::string& blob );

	// load blob from hex string
	std::string blob_from_hex_string(std::string& hex_string);

}

#endif