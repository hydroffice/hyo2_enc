/// \file leader_parser.cpp
/// \brief HydrOffice ISO 8211 leader parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/leader_parser.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void LeaderParser::set_blob( std::string* blob, long long offset, long long size )
	{
		// some sanity checks
		if(( blob == NULL ) || ( size < 24 ) || ( offset < 0 ))
		{
			throw std::runtime_error( "passed invalid argument to set the blob for a leader" );
		}
		if(blob->at( 0 ) == IsoDicts::get_Tokens( "CIRCUMFLEX" ))  // check for circumflex ('^')
		{
			throw std::runtime_error( "passed EOF" );
		}
		for(int i = 0; i < 24; i++)  // check validity of all the first 24 bytes
		{
			int value = static_cast<int>( blob->at( i ) );
			if(( value < 32 ) || ( value > 126 ))
			{
				std::stringstream ss;
				ss << "invalid leader content at byte #" << i << " [with offset:" << offset << "]";
				throw std::runtime_error( ss.str() );
			}
		}
		this->pb = blob;
		this->_size = size;
		this->_offset = offset;

		//print_blob_python_raw( *this->_pb, 0, this->_size );
		//print_blob_cpp_raw( *this->_pb, 0, this->_size );
		//print_blob_hex( *this->_pb, 0, this->_size );
		//print_blob_ascii( *this->_pb, 0, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the record
	std::string LeaderParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(size_t(this->_offset), size_t(this->_size) );
	}

	// TODO: this method assumes the character form, but the standard supports also binary 
	//       forms ('B': big endian, 'b': little endian): 5.2.1.6
	void LeaderParser::parse()
	{
		if(this->_pleader == NULL)
		{
			throw std::runtime_error( "set a leader pointer first" );
		}

		// record length (right-adjusted decimal integer fille on the left by zeros): 5.2.1.6
		this->_pleader->rec_len = interpret_chars_as_long_long( *this->pb, this->blob_offset(), 5 );
		
		// leader identifier
		this->_pleader->leader_id = this->pb->substr(size_t(this->blob_offset() + 6), 1 )[0];

		// area offset
		this->_pleader->area_offset = interpret_chars_as_long_long( *this->pb, this->blob_offset() + 12, 5 );
		// field length size
		this->_pleader->field_len_sz = interpret_chars_as_int( *this->pb, this->blob_offset() + 20, 1 );
		// field position size
		this->_pleader->field_pos_sz = interpret_chars_as_int( *this->pb, this->blob_offset() + 21, 1 );
		// field reserved
		this->_pleader->reserved = interpret_chars_as_int( *this->pb, this->blob_offset() + 22, 1 );
		// field tag size
		this->_pleader->field_tag_sz = interpret_chars_as_int( *this->pb, this->blob_offset() + 23, 1 );

		if(this->_pleader->is_ddr)
		{
			// intechange level
			this->_pleader->level = this->pb->substr(size_t(this->blob_offset() + 5), 1 )[0];
			// inline code extension
			this->_pleader->code_ext = this->pb->substr(size_t(this->blob_offset() + 7), 1 )[0];
			// standard version
			this->_pleader->version = this->pb->substr(size_t(this->blob_offset() + 8), 1 )[0];
			// application indicator
			this->_pleader->app_ind = this->pb->substr(size_t(this->blob_offset() + 9), 1 )[0];
			// field control length
			// TODO: add additional validation checks since 6.1.4 defines the valid values
			this->_pleader->field_control_len = interpret_chars_as_int( *this->pb, this->blob_offset() + 10, 2 );
			// extended character set
			this->_pleader->ext_char_set = this->pb->substr(size_t(this->blob_offset() + 17), 3 );
		}

		this->_pleader->validate();
	}

}  // hydroffice namespace