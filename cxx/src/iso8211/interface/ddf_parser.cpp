/// \file ddf_parser.cpp
/// \brief HydrOffice ISO 8211 DDF parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>

#include "iso8211/interface/ddf_parser.h"
#include "iso8211/interface/ddr_parser.h"
#include "iso8211/interface/helper.h"
#include "iso8211/interface/dr_parser.h"
#include "iso8211/data/dr.h"


namespace hyo {

	// set the filename to read the data from
	void DdfParser::set_input_filename( std::string filename )
	{
		this->_input_filename.clear();

		std::ifstream ifs( filename.c_str() );
		if(!ifs.good())
		{
			throw std::runtime_error( "the passed filename cannot be accessed: " + filename );
		}
		this->_input_filename = filename;
	}

	// directly set the blob to be used (skipping file reading)
	void DdfParser::set_input_blob( std::string blob )
	{
		this->_ib = blob;
	}

	// read the blob from the selected file
	void DdfParser::read()
	{
		// test if the file is empty
		if(this->_input_filename.empty())
		{
			throw std::runtime_error( "the current file path is empty!" );
		}

		// try to open the passed file at the end as binary
		std::ifstream ifs( this->_input_filename.c_str(), std::ios::binary | std::ios::ate );
		if(!ifs.good())
		{
			throw std::runtime_error( "the passed filename cannot be accessed: " + this->_input_filename );
		}

		// read the full content
		std::ifstream::pos_type pos = ifs.tellg();
		this->_ib.resize(size_t(pos) );
		ifs.seekg( 0, std::ios::beg );
		ifs.read( &( this->_ib[0] ), pos );
	}

	void DdfParser::parse()
	{
		// first parse the DDR
    //std::cout << "ddr parsing ..." << std::endl;
		this->parse_ddr();
    //std::cout << "ddr parsing: DONE" << std::endl;

		// then parse all the DRs
    //std::cout << "drs parsing ..." << std::endl;
		this->parse_drs();
    //std::cout << "drs parsing: DONE" << std::endl;

    //std::cout << "ddf validating ..." << std::endl;
		this->ddf.validate();
    //std::cout << "ddf validating: DONE" << std::endl;
	}

	// Parse the DDR part of the input file
	void DdfParser::parse_ddr()
	{
		// check that we don't already have parsed a DDR object
		if(this->ddf.ddr.is_valid)
		{
			throw std::runtime_error( "the DDR was already parsed" );
		}

		// set the DDR blob and parse it
		long long ddr_size;
		try
		{
			ddr_size = interpret_chars_as_long_long( this->_ib, 0, 5 );
		}
		catch(std::bad_cast&)
		{
			throw std::runtime_error( "invalid leader's record length" );
		}

		DdrParser ddr_parser;
		ddr_parser.set_blob( &this->_ib, ddr_size );
		ddr_parser.set_ddr( &this->ddf.ddr );
		ddr_parser.parse();

	}

	// Parse all the DRs
	void DdfParser::parse_drs()
	{
		// check if we have a valid DDR
		if(!this->ddf.ddr.is_valid)
		{
			throw std::runtime_error( "first parse the DDR" );
		}

    //std::cout << "drs making indices ..." << std::endl;
		this->make_indices();
    //std::cout << "drs making indices: DONE" << std::endl;

		this->ddf.drs.clear();
    //std::cout << "dr parsing ..." << std::endl;
		for(int i = 0; i < int(this->indices.size()); i++)
		{
			//if(i == 4)
			this->parse_dr( this->indices[i] );
		}
    //std::cout << "dr parsing: DONE" << std::endl;
	}

	// Parse a specific DR at the passed index
	void DdfParser::parse_dr( Index& idx )
	{
		// check if we have a valid DDR (in case that  the method is called direct DR access)
		if(!this->ddf.ddr.is_valid)
		{
			throw std::runtime_error( "first parse the DDR" );
		}

		if(idx.id == 'L')  // skip the DDR
		{
			return;
		}

		// set the DR blob and parse it
		Dr dr;
		DrParser dr_parser;
		dr_parser.set_blob( &this->_ib, idx.offset, idx.rec_len );
		dr_parser.set_ddr( &this->ddf.ddr );
		dr_parser.set_rr( &this->ddf.rr );
		dr_parser.set_dr( &dr );
		dr_parser.parse( idx.idx );
		this->ddf.drs.push_back( dr );

		// std::cout << dr.uda.info() << std::endl;
	}

	// Index for all the records in the file
	void DdfParser::make_indices()
	{
		// quick check for blob presence
		if(this->_ib.empty())
		{
			throw std::runtime_error( "no blob to index" );
		}

		// traverse the whole file
		std::size_t offset = 0;
		this->indices.clear();
		int counter = 0;
		//std::cout << "blob size: " << this->_ib.size() << std::endl;
		//std::cout << "offset: " << offset << std::endl;
    while(offset < this->_ib.size())
    {
      // populate a new index
      Index idx;
      idx.idx = counter;
      idx.offset = offset;
      idx.rec_len = interpret_chars_as_long_long(this->_ib, offset, 5);
      std::string id_str(this->_ib.substr(offset + 6, 1));
      idx.id = id_str[0];

      if(idx.rec_len == 0)
      {
        std::cout << "special handling of 0 DR length" << std::endl;
        //std::cout << "initial offset: " << offset << std::endl;
        size_t counter2 = 100;
        bool found = false;
        while(counter2 < 10000000)
        {
          std::string sub_str = this->_ib.substr(size_t(offset + counter2), size_t(5));
          if(sub_str == " D   ")
          {
            size_t new_len = counter2 - 5;
            std::cout << "deduced size: " << new_len << std::endl;
            idx.rec_len = new_len;
            //std::cout << "deduced offset: " << offset + idx.rec_len << std::endl;
            //std::cout << "next size: " << this->_ib.substr(size_t(offset + idx.rec_len), size_t(5)) << std::endl;
            found = true;
            break;
          }
          counter2 += 1;
        }
        if(!found)
        {
          std::cerr << "unable to deduce the DR size" << std::endl;
          break;
        }
      }

      // store the new index and advance in the blob
      this->indices.push_back(idx);
      offset += size_t(idx.rec_len);
      counter++;
    }
	}

}  // hyo namespace
