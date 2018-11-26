/// \file ddr_parser.h
/// \brief HydrOffice ISO 8211 DDR parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDR_PARSER_H_
#define _HYDROFFICE_ISO8211_DDR_PARSER_H_

#include <vector>
#include <string>


namespace hyo {

	class Ddr;

	class DdrParser
	{
	public:
		DdrParser() :pb( NULL ), _pddr(NULL), _size( -1 ) {}

		void set_blob( std::string* blob, long long size );
		std::string blob();
		long long blob_size() { return static_cast<long long>( this->_size ); }
		void set_ddr( Ddr* ddr ) { this->_pddr = ddr; }
		void parse();
		void parse_leader();
		void parse_directory();
		void parse_dda();

		std::string* pb;

	private:
		// member
		Ddr* _pddr;
		long long _size;
	};

}

#endif