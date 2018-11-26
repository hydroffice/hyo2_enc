/// \file ddr_parser.cpp
/// \brief HydrOffice ISO 8211 DDR parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "iso8211/interface/leader_parser.h"
#include "iso8211/interface/directory_parser.h"
#include "iso8211/interface/ddr_parser.h"
#include "iso8211/data/ddr.h"
#include "iso8211/interface/dda_parser.h"
#include "iso8211/interface/helper.h"


namespace hyo {


	void DdrParser::set_blob( std::string* blob, long long size )
	{
		if((blob == NULL) || (size < 0))
		{
			throw std::runtime_error("passed invalid argument to set the blob");
		}
		this->pb = blob;
		this->_size = size;

		//print_blob_python_raw( *this->_pb, 0, this->_size );
		//print_blob_cpp_raw( *this->_pb, 0, this->_size );
		//print_blob_hex( *this->_pb, 0, this->_size );
		//print_blob_ascii( *this->_pb, 0, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the DDR
	std::string DdrParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(0, size_t(this->_size));
	}

	void DdrParser::parse()
	{
		if(this->_pddr == NULL)
		{
			throw std::runtime_error( "a valid ddr pointer is required to parse it" );
		}

		this->parse_leader();
		this->parse_directory();
		this->parse_dda();

		this->_pddr->validate();
	}

	void DdrParser::parse_leader()
	{
		LeaderParser ldr_parser;
		ldr_parser.set_blob( this->pb, 0 );  // the offset is always 0 (DDR) + the leader size is always 24
		ldr_parser.set_leader(&this->_pddr->ldr );
		ldr_parser.parse();
	}

	void DdrParser::parse_directory()
	{
		if(!this->_pddr->ldr.is_valid)
		{
			throw std::runtime_error( "a valid leader is required to parse the directory" );
		}

		DirectoryParser dir_parser;
		dir_parser.set_blob( this->pb, 24, this->_pddr->ldr.directory_sz() );  // the offset is always 24 (DDR)
		dir_parser.set_leader( &this->_pddr->ldr );
		dir_parser.set_ddr_leader( &this->_pddr->ldr );
		dir_parser.set_directory( &this->_pddr->dir );
		dir_parser.parse();
	}

	void DdrParser::parse_dda()
	{
		if(!this->_pddr->ldr.is_valid)
		{
			throw std::runtime_error( "a valid leader is required to parse the dda" );
		}
		if(!this->_pddr->dir.is_valid)
		{
			throw std::runtime_error( "a valid directory is required to parse the dda" );
		}

		DdaParser dda_parser;
		dda_parser.set_blob( this->pb, this->_pddr->ldr.area_offset, this->_pddr->ldr.area_sz() );
		dda_parser.set_leader( &this->_pddr->ldr );
		dda_parser.set_directory( &this->_pddr->dir );
		dda_parser.set_dda(&this->_pddr->dda);
		dda_parser.parse();
	}

}  // hydroffice namespace