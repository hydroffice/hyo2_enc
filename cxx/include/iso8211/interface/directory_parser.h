/// \file directory_parser.h
/// \brief HydrOffice ISO 8211 directory
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DIRECTORY_PARSER_H_
#define _HYDROFFICE_ISO8211_DIRECTORY_PARSER_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;
	class Directory;
	class DDR;

	class DirectoryParser
	{
	public:
		DirectoryParser() : pb( NULL ), _pldr(NULL), _pddr_ldr(NULL), _pdir(NULL), _offset( -1 ), _size( -1 ) {}
		void set_blob( std::string* blob, long long offset, long long size );
		std::string blob();
		long long blob_size() { return this->_size; }
		long long blob_offset() { return this->_offset; }
		void set_leader( Leader* leader ) { this->_pldr = leader; }
		void set_ddr_leader( Leader* ddr_leader ) { this->_pddr_ldr = ddr_leader; }
		void set_directory( Directory* directory ) { this->_pdir = directory; }
		void parse();

		std::string* pb;

	private:
		Leader* _pldr;
		Leader* _pddr_ldr;
		Directory* _pdir;
		long long _offset;
		long long _size;
	};

}

#endif