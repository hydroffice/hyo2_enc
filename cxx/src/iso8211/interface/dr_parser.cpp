/// \file dr_parser.cpp
/// \brief HydrOffice ISO 8211 DR parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "iso8211/interface/dr_parser.h"
#include "iso8211/interface/leader_parser.h"
#include "iso8211/interface/directory_parser.h"
#include "iso8211/interface/uda_parser.h"
#include "iso8211/data/ddr.h"
#include "iso8211/data/dr.h"
#include "iso8211/data/rr.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void DrParser::set_blob( std::string* blob, long long offset, long long size )
	{
		if((blob == NULL) || (size < 0))
		{
			throw std::runtime_error("passed invalid argument to set the blob");
		}
		this->pb = blob;
		this->_offset = offset;
		this->_size = size;

		// std::cout << "size: " << this->_size << std::endl;
		// print_blob_python_raw( *this->pb, this->_offset, this->_size );
		// print_blob_cpp_raw( *this->pb, this->_offset, this->_size );
		// print_blob_hex( *this->pb, this->_offset, this->_size );
		// print_blob_ascii( *this->pb, this->_offset, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the DDR
	std::string DrParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(0, size_t(this->_size));
	}

	// the DR index is only used to store the RR's begin
	void DrParser::parse(int idx)
	{
		if(this->_pddr == NULL)
		{
			throw std::runtime_error( "set a DDR pointer first" );
		}
		if(this->_prr == NULL)
		{
			throw std::runtime_error( "set a RR pointer first" );
		}
		if(this->_pdr == NULL)
		{
			throw std::runtime_error( "set a DR pointer first" );
		}
		if( this->pb == NULL )
		{
			throw std::runtime_error( "set a byte blob first" );
		}

		this->parse_leader();
		this->parse_directory();
		// store info in case of "R" record
		if(this->_pdr->ldr.leader_id == 'R')
		{
			this->_prr->idx = idx;
			this->_prr->ldr = this->_pdr->ldr;
			if(this->_prr->ldr.area_offset != 0)
			{
				// in such a case, the record has only the field area, not a
				this->_prr->ldr.rec_len =- this->_prr->ldr.area_offset;
				this->_prr->ldr.area_offset = 0;
			}
			this->_prr->dir = this->_pdr->dir;
		}

		this->parse_uda();

		this->_pdr->validate();
	}

	void DrParser::parse_leader()
	{
		LeaderParser ldr_parser;
		ldr_parser.set_blob( this->pb, this->blob_offset() );  // the leader size is always 24
		ldr_parser.set_leader( &this->_pdr->ldr );
		ldr_parser.parse();
	}

	void DrParser::parse_directory()
	{
		if(!this->_pdr->ldr.is_valid)
		{
			throw std::runtime_error( "a valid leader is required to parse the directory" );
		}

		// check if we need to use the RR
		if(this->_prr->idx > 0)
		{
			this->_pdr->dir = this->_prr->dir;
		}
		else
		{
			DirectoryParser dir_parser;
			dir_parser.set_blob( this->pb, this->blob_offset() + 24, this->_pdr->ldr.directory_sz() );  // the offset is always the record offset + 24
			dir_parser.set_leader( &this->_pdr->ldr );
			dir_parser.set_ddr_leader( &this->_pddr->ldr );
			dir_parser.set_directory( &this->_pdr->dir );
			dir_parser.parse();
		}

	}

	void DrParser::parse_uda()
	{
		if(!this->_pdr->ldr.is_valid)
		{
			throw std::runtime_error( "a valid leader is required to parse the uda" );
		}
		if(!this->_pdr->dir.is_valid)
		{
			throw std::runtime_error( "a valid directory is required to parse the uda" );
		}

		UdaParser uda_parser;
		uda_parser.set_blob( this->pb, this->blob_offset() + this->_pdr->ldr.area_offset, this->_pdr->ldr.area_sz() );
		uda_parser.set_ddr( this->_pddr );
		uda_parser.set_leader( &this->_pdr->ldr );
		uda_parser.set_directory( &this->_pdr->dir );
		uda_parser.set_uda( &this->_pdr->uda );
		uda_parser.parse();
		this->_pdr->uda.validate();
	}

}  // hydroffice namespace