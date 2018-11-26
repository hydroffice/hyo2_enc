/// \file leader_parser.h
/// \brief HydrOffice ISO 8211 leader parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_LEADER_PARSER_H_
#define _HYDROFFICE_ISO8211_LEADER_PARSER_H_

#include <string>
#include "iso8211/data/isodicts.h"


namespace hyo {

	class Leader;

	class LeaderParser
	{
	public:
		LeaderParser() : pb( NULL ) {}
		void set_blob( std::string* blob, long long offset, long long size = 24 );
		std::string blob();
		long long blob_size() { return this->_size; }
		long long blob_offset() { return this->_offset; }
		void set_leader( Leader* leader ) { this->_pleader = leader; }
		void parse();

		std::string* pb;

	private:
		// members
		long long _offset;
		long long _size;
		Leader* _pleader;
	};

}

#endif