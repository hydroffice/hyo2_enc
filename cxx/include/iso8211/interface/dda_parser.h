/// \file dda_parser.h
/// \brief HydrOffice ISO 8211 DDA parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDA_PARSER_H_
#define _HYDROFFICE_ISO8211_DDA_PARSER_H_

#include <string>
#include <vector>

#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;
	class Directory;
	class Dda;

	class DdaParser
	{
	public:
		DdaParser()	: _offset( -1 ), _size( -1 ), pb( NULL ), pldr( NULL ), pdir( NULL ) {}
		void set_blob( std::string* blob, long long offset, long long size );
		std::string blob();
		long long blob_size() { return this->_size; }
		long long blob_offset() { return this->_offset; }
		void set_leader( Leader* leader ) { this->pldr = leader; }
		void set_directory( Directory* directory ) { this->pdir = directory; }
		void set_dda( Dda* dda ) { this->_pdda = dda; }
		void parse();

		std::string* pb;
		Leader* pldr;
		Directory* pdir;

	private:
		void _parse_0000(DdaEntry& ent, long long& offset, long long& length);
		void _parse_default(DdaEntry& ent, long long& offset, long long& length);
		void _parse_fc( DdaEntry& ent, long long& offset, int& length );
		void _parse_name( DdaEntry& ent, long long& offset );
		std::size_t _parse_labels( DdaEntry& ent, long long& offset );
		bool _parse_as_numeric_descriptor( DdaEntry& ent, std::string& dims_bytes );
		void _parse_format( DdaEntry& ent, long long& offset );

		// members
		Dda* _pdda;
		long long _offset;
		long long _size;
	};

}

#endif