/// \file helper.cpp
/// \brief HydrOffice ISO 8211 helper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include "iso8211/interface/helper.h"
#include "iso8211/data/isodicts.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>


namespace hyo {

	long long interpret_chars_as_long_long( const std::string& blob, long long start, long long size )
	{
		long long value;
		std::string buffer = blob.substr(size_t(start), size_t(size));
		std::stringstream ss(buffer);
		if(( ss >> value ).fail() || !( ss >> std::ws ).eof())
		{
			throw std::bad_cast();
		}
		return value;
	}

	int interpret_chars_as_int( const std::string& blob, long long start, long long size )
	{
		int value;
		std::string buffer = blob.substr(size_t(start), size_t(size) );
		std::stringstream ss( buffer );
		if(( ss >> value ).fail() || !( ss >> std::ws ).eof())
		{
			throw std::bad_cast();
		}
		return value;
	}

	bool interpretable_chars_as_int( const std::string& blob, long long start, long long size )
	{
		int value;
		std::string buffer = blob.substr(size_t(start), size_t(size) );
		std::stringstream ss( buffer );
		if(( ss >> value ).fail() || !( ss >> std::ws ).eof())
		{
			return false;
		}
		return true;
	}

	float interpret_chars_as_float( const std::string& blob, long long start, long long size )
	{
		float value;
		std::string buffer = blob.substr(size_t(start), size_t(size) );
		std::stringstream ss( buffer );
		if(( ss >> value ).fail() || !( ss >> std::ws ).eof())
		{
			throw std::bad_cast();
		}
		return value;
	}

	double interpret_chars_as_double( const std::string& blob, long long start, long long size )
	{
		double value;
		std::string buffer = blob.substr(size_t(start), size_t(size) );
		std::stringstream ss( buffer );
		if(( ss >> value ).fail() || !( ss >> std::ws ).eof())
		{
			throw std::bad_cast();
		}
		return value;
	}

	bool is_native_little_endian()
	{
		uint32_t i = 1;
		uint8_t* ptr = (uint8_t*) &i;
		if(*ptr == 0)
		{
			return true;
		}
		return false;
	}

	uint32_t cast_bytes_to_uint32( std::string& blob, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		uint32_t value;
		if(data_little_endian == native_little_endian)
		{
			value = ( (unsigned char)blob[0] << 24 ) | ( (unsigned char)blob[1] << 16 ) | ( (unsigned char)blob[2] << 8 ) | ( (unsigned char)blob[3] );
		}
		else
		{
			value = ( (unsigned char)blob[3] << 24 ) | ( (unsigned char)blob[2] << 16 ) | ( (unsigned char)blob[1] << 8 ) | ( (unsigned char)blob[0] );
		}

		//std::cout << "native little endian:" << ( native_little_endian ? "Y" : "N" ) << std::endl;
		//print_blob_hex( blob, 0, blob.size() );
		//std::cout << "value:" << value << std::endl;

		return value;
	}

	uint16_t cast_bytes_to_uint16( std::string& blob, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		uint16_t value;
		if(data_little_endian == native_little_endian)
		{
			value = ( (unsigned char)blob[1] ) | ( (unsigned char)blob[0] << 8 );
		}
		else
		{
			value = ( (unsigned char)blob[1] << 8 ) | ( (unsigned char)blob[0] );
		}

		return value;
	}

	uint8_t cast_bytes_to_uint8( std::string& blob, bool data_little_endian )
	{
		uint8_t value = (uint8_t)(unsigned char)blob[0];
		return value;
	}

	int32_t cast_bytes_to_int32( std::string& blob, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		int32_t value;
		if(data_little_endian == native_little_endian)
		{
			value = ( (unsigned char)blob[0] << 24 ) | ( (unsigned char)blob[1] << 16 ) | ( (unsigned char)blob[2] << 8 ) | ( (unsigned char)blob[3] );
		}
		else
		{
			value = ( (unsigned char)blob[3] << 24 ) | ( (unsigned char)blob[2] << 16 ) | ( (unsigned char)blob[1] << 8 ) | ( (unsigned char)blob[0] );
		}

		return value;
	}

	int16_t cast_bytes_to_int16( std::string& blob, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		int16_t value;
		if(data_little_endian == native_little_endian)
		{
			value = ( (unsigned char)blob[1] ) | ( (unsigned char)blob[0] << 8 );
		}
		else
		{
			value = ( (unsigned char)blob[1] << 8 ) | ( (unsigned char)blob[0] );
		}

		return value;
	}

	int8_t cast_bytes_to_int8( std::string& blob, bool data_little_endian )
	{
		int8_t value = (int8_t)(unsigned char)blob[0];
		return value;
	}

	std::string cast_uint32_to_bytes( uint32_t& value, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		std::string blob;
		blob.resize( 4 );

		if(data_little_endian == native_little_endian)
		{
			blob[0] = ( value >> 24 ) & 0xFF;
			blob[1] = ( value >> 16 ) & 0xFF;
			blob[2] = ( value >> 8 ) & 0xFF;
			blob[3] = value & 0xFF;
		}
		else
		{
			blob[3] = ( value >> 24 ) & 0xFF;
			blob[2] = ( value >> 16 ) & 0xFF;
			blob[1] = ( value >> 8 ) & 0xFF;
			blob[0] = value & 0xFF;
		}

		return blob;

	}
	std::string cast_uint16_to_bytes( uint16_t& value, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		std::string blob;
		blob.resize( 2 );

		if(data_little_endian == native_little_endian)
		{
			blob[0] = ( value >> 8 ) & 0xFF;
			blob[1] = value & 0xFF;
		}
		else
		{
			blob[1] = ( value >> 8 ) & 0xFF;
			blob[0] = value & 0xFF;
		}

		return blob;
	}

	std::string cast_uint8_to_bytes( uint8_t& value, bool data_little_endian )
	{
		std::string blob;
		blob.resize( 1 );
		blob[0] = (unsigned char) value;
		return blob;
	}

	std::string cast_int32_to_bytes( int32_t& value, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		std::string blob;
		blob.resize( 4 );

		if(data_little_endian == native_little_endian)
		{
			blob[0] = ( value >> 24 ) & 0xFF;
			blob[1] = ( value >> 16 ) & 0xFF;
			blob[2] = ( value >> 8 ) & 0xFF;
			blob[3] = value & 0xFF;
		}
		else
		{
			blob[3] = ( value >> 24 ) & 0xFF;
			blob[2] = ( value >> 16 ) & 0xFF;
			blob[1] = ( value >> 8 ) & 0xFF;
			blob[0] = value & 0xFF;
		}

		return blob;
	}

	std::string cast_int16_to_bytes( int16_t& value, bool data_little_endian )
	{
		bool native_little_endian = is_native_little_endian();
		std::string blob;
		blob.resize( 2 );

		if(data_little_endian == native_little_endian)
		{
			blob[0] = ( value >> 8 ) & 0xFF;
			blob[1] = value & 0xFF;
		}
		else
		{
			blob[1] = ( value >> 8 ) & 0xFF;
			blob[0] = value & 0xFF;
		}

		return blob;
	}

	std::string cast_int8_to_bytes( int8_t& value, bool data_little_endian )
	{
		std::string blob;
		blob.resize( 1 );
		blob[0] = (unsigned char)value;
		return blob;
	}

	std::string read_to_ft( std::string& blob, long long start )
	{
		std::size_t pos = blob.find( '\x1e', size_t(start) );  // F_T
		if(pos == std::string::npos)
		{
			throw std::runtime_error( "unable to find F_T" );
		}
		return blob.substr(size_t(start), size_t(pos - start));
	}

	std::string read_to_ut( std::string& blob, long long start )
	{
		std::size_t pos = blob.find( '\x1f', size_t(start) );  // U_T
		if(pos == std::string::npos)
		{
			throw std::runtime_error( "unable to find U_T" );
		}
		return blob.substr(size_t(start), size_t(pos - start) );
	}
	
	std::string read_to_ut_or_ft( std::string& blob, long long start )
	{
		// first try with U_T
		std::size_t ut_pos = blob.find( '\x1f', size_t(start) );  // U_T
		if(ut_pos != std::string::npos)
		{
			return blob.substr(size_t(start), size_t(ut_pos - start) );
		}

		// now we try with F_T
		std::size_t ft_pos = blob.find( '\x1e', size_t(start) );  // F_T
		if(ft_pos == std::string::npos)
		{
			throw std::runtime_error( "unable to find U_T and F_T" );
		}
		return blob.substr(size_t(start), size_t(ft_pos - start) );
	}

	std::vector<std::string> split_string( const std::string &text, std::string sep) 
	{
		std::string s = text;
		std::vector<std::string> tokens;

		size_t pos = 0;
		std::string token;
		while(( pos = s.find( sep ) ) != std::string::npos) 
		{
			tokens.push_back( s.substr( 0, pos ) );
			s.erase( 0, pos + sep.length() );
		}
		tokens.push_back( s.substr( 0, pos ) );

		return tokens;
	}

	bool is_integer( const std::string & s )
	{
		if(s.empty() || ( ( !isdigit( s[0] ) ) && ( s[0] != '-' ) && ( s[0] != '+' ) ))
		{
			return false;
		}

		char * p;
		strtol( s.c_str(), &p, 10 );

		return ( *p == 0 );
	}

	void print_blob_hex( std::string& blob, long long start, long long size )
	{
		// store cout settings
		std::ios_base::fmtflags oldFlags = std::cout.flags();
		std::streamsize oldPrec = std::cout.precision();
		char oldFill = std::cout.fill();

		std::cout << std::showbase << std::internal << std::setfill( '0' );

		for(int i = 0; i < size; i++)
		{
			if(( i % 10 ) == 0)
			{
				if(i != 0)
				{
					std::cout << std::endl;
				}
				std::cout << std::setw( 5 ) << std::dec << i << std::hex << " | ";
			}

			std::cout << " " << std::hex << std::setw( 4 ) << unsigned((unsigned char)blob[size_t(start) + i]) << std::dec << " ";
		}
		std::cout << std::endl;

		// restore cout settings
		std::cout.flags( oldFlags );
		std::cout.precision( oldPrec );
		std::cout.fill( oldFill );
	}

	void print_blob_python_raw( std::string& blob, long long start, long long size )
	{
		// store cout settings
		std::ios_base::fmtflags oldFlags = std::cout.flags();
		std::streamsize oldPrec = std::cout.precision();
		char oldFill = std::cout.fill();

		std::cout << std::internal << std::setfill( '0' );

		long long i = 0;
		for(i = 0; i < size; i++)
		{
			if(( i % 100 ) == 0)
			{
				if(i != 0)
				{
					std::cout << "' \\" << std::endl;
				}
				std::cout << "b'";
			}

			std::cout << "\\x" << std::hex << std::setw( 2 ) << unsigned((unsigned char)blob[size_t(start + i)]) << std::dec;
		}
		if(( i % 10 ) != 0)
		{
			std::cout << "' \\" << std::endl;
		}
		std::cout << std::endl;

		// restore cout settings
		std::cout.flags( oldFlags );
		std::cout.precision( oldPrec );
		std::cout.fill( oldFill );
	}

	void print_blob_cpp_raw( std::string& blob, long long start, long long size )
	{
		// std::cout << blob.c_str() << std::endl;

		// store cout settings
		std::ios_base::fmtflags oldFlags = std::cout.flags();
		std::streamsize oldPrec = std::cout.precision();
		char oldFill = std::cout.fill();

		std::cout << std::hex << std::internal << std::setfill( '0' );
		int count = 0;
		for(long long i = start; i < (start + size); i++)
		{
			if(( count % 100 ) == 0)
			{
				if(count != 0)
				{
					std::cout << "\"" << std::endl;
				}
				std::cout << "\"";
			}

			std::cout << std::setw(2) << unsigned((unsigned char)blob[size_t(i)]);  // trick to prevent undefined behavior of byte
			count++;
		}
		if(( count % 100 ) != 0)
		{
			std::cout << "\"" << std::endl;
		}
		std::cout << std::endl;

		// restore cout settings
		std::cout.flags( oldFlags );
		std::cout.precision( oldPrec );
		std::cout.fill( oldFill );
	}

	void print_blob_ascii( std::string& blob, long long start, long long size )
	{
		// store cout settings
		std::ios_base::fmtflags oldFlags = std::cout.flags();
		std::streamsize oldPrec = std::cout.precision();
		char oldFill = std::cout.fill();

		// std::cout << std::showbase << std::internal << std::setfill( '0' ) << std::hex << std::setw( 4 );
		for(int i = 0; i < size; i++)
		{
			if(( ( i % 10 ) == 0 ))
			{
				if(i != 0)
				{
					std::cout << std::endl;
				}
				std::cout << std::setw( 5 ) << i << " | ";
			}

			std::string value;
			if(IsoDicts::is_valid_Printable( blob[size_t(start + i)] ))
			{
				value = IsoDicts::get_Printable( blob[size_t(start + i)] );
			}
			else
			{
				value = blob[size_t(start + i)];
			}
			std::cout << std::setw( 5 ) << value.c_str() << " ";
		}
		std::cout << std::endl;

		// restore cout settings
		std::cout.flags( oldFlags );
		std::cout.precision( oldPrec );
		std::cout.fill( oldFill );
	}

	std::string make_printable( std::string& blob )
	{
		std::string output;

		for(int i = 0; i < int(blob.size()); i++)
		{
			if(IsoDicts::is_valid_Printable( blob[i] ))
			{
				output += IsoDicts::get_Printable( blob[i] );
			}
			else
			{
				output += blob[i];
			}
		}
		
		return output;
	}

	std::string make_printable( uint8_t b )
	{
		std::string output;

		if(IsoDicts::is_valid_Printable( b ))
		{
			output += IsoDicts::get_Printable( b );
		}
		else
		{
			output += b;
		}

		return output;
	}

	std::string make_printable_hex( std::string& blob )
	{
		std::stringstream ss;
		ss << std::hex << std::internal << std::setfill( '0' );

		for(std::size_t i = 0; i < blob.size(); i++)
		{
			if(i != 0)
			{
				ss << ":";
			}

			ss << std::setw( 2 ) << (unsigned)(unsigned char)blob[i];  // trick to prevent undefined behavior of byte
		}

		return ss.str();
	}

	// helper function to decode a char to the corresponding hex value
	unsigned char _hex_value( unsigned char c )
	{
		if('0' <= c && c <= '9')
		{
			return c - '0';
		}
		else if('a' <= c && c <= 'f')
		{
			return c - 'a' + 10;
		}
		else if('A' <= c && c <= 'F')
		{
			return c - 'A' + 10;
		}
		else
		{
			throw std::runtime_error( "invalid character for hex string: " + c );
		}
	}

	// convert some binary data stored as as hex string back to bytes
	std::string blob_from_hex_string( std::string& hex_string )
	{
		std::string output;
		output.reserve( hex_string.length() / 2 );
		for(std::string::const_iterator p = hex_string.begin(); p != hex_string.end(); p++)
		{
			// first figure of hex pair
			unsigned char c = _hex_value( *p );
			
			// second figure of hex pair
			p++;
			c = ( c << 4 ) + _hex_value( *p );

			// push the result for the current hex digit pair
			output.push_back( c );
		}
		return output;
	}

}  // hydroffice namespace