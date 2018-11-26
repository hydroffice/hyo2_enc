/// \file dr_parser.h
/// \brief HydrOffice ISO 8211 DR parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DR_PARSER_H_
#define _HYDROFFICE_ISO8211_DR_PARSER_H_

#include <vector>
#include <string>

#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/uda.h"
#include "iso8211/data/isodicts.h"


namespace hyo {

	class Ddr;
	class Rr;
	class Dr;

	class DrParser
	{
	public:
		// ldr and dir falses mean that this record is not a DDR
		DrParser::DrParser() : _pddr( NULL ), _prr( NULL ), _pdr( NULL ), pb( NULL ), _size( -1 ), _offset( -1 ) {}

		void set_blob( std::string* blob, long long offset, long long size );
		std::string blob();
		long long blob_size() { return static_cast<long long>( this->_size ); }
		long long blob_offset() { return static_cast<long long>( this->_offset ); }

		void set_ddr( Ddr* ddr ) { this->_pddr = ddr; }
		void set_rr( Rr* rr ) { this->_prr = rr; }
		void set_dr( Dr* dr ) { this->_pdr = dr; }

		void parse( int idx );
		void parse_leader();
		void parse_directory();
		void parse_uda();

		std::string* pb;

	private:
		long long _offset;
		long long _size;
		Ddr* _pddr;
		Rr* _prr;
		Dr* _pdr;
	};

}

#endif