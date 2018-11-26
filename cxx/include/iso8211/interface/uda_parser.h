/// \file uda_parser.h
/// \brief HydrOffice ISO 8211 UDA parser
/// \author: gmasetti@ccom.unh.edu
///
/// User Data Area
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_UDA_PARSER_H_
#define _HYDROFFICE_ISO8211_UDA_PARSER_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Ddr;
	class Leader;
	class Directory;
	class Uda;

	class UdaParser
	{
	public:
		UdaParser() : _pddr( NULL ), _pldr( NULL ), _pdir( NULL ), _puda( NULL ), _offset( -1 ), _size( -1 ), pb( NULL ) {}
		void set_blob( std::string* blob, long long offset, long long size );
		std::string blob();
		long long blob_size() { return this->_size; }
		long long blob_offset() { return this->_offset; }
		void set_ddr( Ddr* ddr ) { this->_pddr = ddr; }
		void set_leader( Leader* leader ) { this->_pldr = leader; }
		void set_directory( Directory* directory ) { this->_pdir = directory; }
		void set_uda( Uda* uda ) { this->_puda = uda; }
		void parse();

		std::string* pb;

	private:
		void _parse_default(UdaEntry& ent, long long& offset, long long& length );

		// members
		Ddr* _pddr;
		Leader* _pldr;
		Directory* _pdir;
		Uda* _puda;
		long long _offset;
		long long _size;
	};

}

#endif