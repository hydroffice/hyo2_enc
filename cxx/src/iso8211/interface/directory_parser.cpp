/// \file directory_parser.cpp
/// \brief HydrOffice ISO 8211 directory parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/directory_parser.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void DirectoryParser::set_blob( std::string* blob, long long offset, long long size )
	{
		// some sanity checks
		if(( blob == NULL ) || ( offset < 24 ))
		{
			throw std::runtime_error( "passed invalid argument to set the blob for a directory" );
		}
		if(blob->at(size_t(offset + size - 1) ) != IsoDicts::get_Tokens( "F_T" ))  // check for F_T
		{
			std::stringstream ss;
			ss << "last byte in directory is not a FIELD_TERM: " << offset;
			throw std::runtime_error( ss.str() );
		}

		this->pb = blob;
		this->_size = size;
		this->_offset = offset;

		//print_blob_python_raw( *this->_pb, this->_offset, this->_size );
		//print_blob_cpp_raw( *this->_pb, this->_offset, this->_size );
		//print_blob_hex( *this->_pb, this->_offset, this->_size );
		//print_blob_ascii( *this->_pb, this->_offset, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the record
	std::string DirectoryParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(size_t(this->_offset), size_t(this->_size) );
	}

	void DirectoryParser::parse()
	{
		// some sanity checks
		if(this->_pdir == NULL)
		{
			throw std::runtime_error( "missing pointer for directory" );
		}
		if( this->pb == NULL)
		{
			throw std::runtime_error( "missing blob pointer for directory" );
		}
		if(this->_pldr == NULL)
		{
			throw std::runtime_error( "missing leader pointer for directory" );
		}
		if(this->_pddr_ldr == NULL)
		{
			throw std::runtime_error( "missing DDR leader pointer for directory" );
		}

		// create directory entry struct and push into the entry vector
		this->_pdir->entries.clear();
		long long offset = this->blob_offset();
		int tag_sz = this->_pldr->field_tag_sz;
		int pos_sz = this->_pldr->field_pos_sz;
		int len_sz = this->_pldr->field_len_sz;
		for(int i = 0; i < this->_pldr->entries_nr(); i++)
		{
			DirEntry ent;
			// tag
			ent.tag = this->pb->substr(size_t(offset), size_t(tag_sz) );
			offset += tag_sz;
			// position
			ent.length = interpret_chars_as_long_long( *this->pb, offset, len_sz );
			offset += len_sz;
			// size
			ent.pos = interpret_chars_as_long_long( *this->pb, offset, pos_sz );
			offset += pos_sz;
			this->_pdir->entries.push_back(ent);
		}

		this->_pdir->validate(*this->_pddr_ldr);
	}

}  // hydroffice namespace