/// \file ddf_dumper.cpp
/// \brief HydrOffice ISO 8211 DDF dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <algorithm>

#include "iso8211/interface/ddf_dumper.h"
#include "iso8211/interface/leader_dumper.h"
#include "iso8211/interface/directory_dumper.h"
#include "iso8211/interface/dda_dumper.h"
#include "iso8211/interface/uda_dumper.h"
#include "iso8211/data/structs.h"
#include "iso8211/data/dr.h"


namespace hyo {

	// write the blob to the selected file
	void DdfDumper::write()
	{
		// test if the file is empty
		if(this->_output_filename.empty())
		{
			throw std::runtime_error( "the current output file path is empty!" );
		}
		// test if the blob is empty
		if(this->_ob.empty())
		{
			throw std::runtime_error( "the current output blob is empty!" );
		}

		// try to open the passed file at the end as binary
		std::ofstream ofs( this->_output_filename.c_str(), std::ios::binary );
		if(!ofs.good())
		{
			throw std::runtime_error( "the passed filename cannot be accessed: " + this->_output_filename );
		}

		// write the full content
		ofs.write( &( this->_ob[0] ), this->_ob.size() );
	}

	// Dump the content of DDR and DRs into byte blob
	void DdfDumper::dump()
	{
		this->_ob.clear();

		// first dump the DDR
		this->dump_ddr();

		// then dump all the DRs
		this->dump_drs();
	}

	// Dump the content of DDR
	void DdfDumper::dump_ddr()
	{
		// check that we have a valid DDR
		this->ddf.ddr.validate();
		if(!this->ddf.ddr.is_valid)
		{
			throw std::runtime_error( "the DDR is not valid" );
		}

		// retrieve the blobs and fix them up
		// - dda
		DdaDumper admp;
		std::vector<std::string> fields = admp( this->ddf.ddr.ldr, this->ddf.ddr.dir, this->ddf.ddr.dda );

		// - fix the directory entries
		long long pos = 0;
		for(int j = 0; j < int(fields.size()); ++j)
		{
			// std::cout << pos << " " << fields[j].size() << std::endl;
			this->ddf.ddr.dir.entries[j].pos = pos;
			this->ddf.ddr.dir.entries[j].length = fields[j].size();
			pos += fields[j].size();

			// update the ddr_len_sz
			std::stringstream ss_ddr_len_sz;
			ss_ddr_len_sz << fields[j].size();
			this->ddr_len_sz = std::max( this->ddr_len_sz, static_cast<int>( ss_ddr_len_sz.str().size() ) );
		}
		// update the ddr_pos_sz
		std::stringstream ss_ddr_pos_sz;
		ss_ddr_pos_sz << pos;
		this->ddr_pos_sz = static_cast<int>( ss_ddr_pos_sz.str().size() );
		//std::cout << "ddr pos size: " << this->ddr_pos_sz << std::endl;
		//std::cout << "ddr len size: " << this->ddr_len_sz << std::endl;

		// update the directory size
		std::size_t dir_size = fields.size() * ( this->ddr_tag_sz + this->ddr_len_sz + this->ddr_pos_sz ) + 1;  // +1 if the F_T

		// - fix the leader entries
		//std::cout << "dir size: " << dir_size << std::endl;
		//std::cout << "area size: " << pos << std::endl;
		//std::cout << "rec len: " << ( 24 + dir_size + pos ) << std::endl;
		this->ddf.ddr.ldr.rec_len = ( 24 + dir_size + pos );
		//std::cout << "area offset: " << ( 24 + dir_size ) << std::endl;
		this->ddf.ddr.ldr.area_offset = ( 24 + dir_size );
		this->ddf.ddr.ldr.field_tag_sz = this->ddr_tag_sz;
		this->ddf.ddr.ldr.field_pos_sz = this->ddr_pos_sz;
		this->ddf.ddr.ldr.field_len_sz = this->ddr_len_sz;

		// - leader
		LeaderDumper ldmp;
		this->_ob += ldmp( this->ddf.ddr.ldr );
		//std::cout << ddf.ddr.ldr.info() << std::endl;

		// - directory
		DirectoryDumper ddmp;
		this->_ob += ddmp( this->ddf.ddr.ldr, this->ddf.ddr.dir, this->ddr_tag_sz, this->ddr_len_sz, this->ddr_pos_sz );
		//std::cout << ddf.ddr.dir.info() << std::endl;

		// - ddr fields
		for(int j = 0; j < int(fields.size()); ++j)
		{
			this->_ob += fields[j];
		}
	}

	// Dump the content of DRs
	void DdfDumper::dump_drs()
	{
		for(int i = 0; i < int(this->ddf.drs.size()); ++i)
		{
			Dr& dr = this->ddf.drs[i];
			// check that we have a valid DR
			dr.validate();
			if(!dr.is_valid)
			{
				throw std::runtime_error( "the DR is not valid: #" + i );
			}

			// retrieve the blobs and fix them up
			// - dda
			UdaDumper admp;
			std::vector<std::string> fields = admp( this->ddf.ddr, dr.ldr, dr.dir, dr.uda );

			// - fix the directory entries
			long long pos = 0;
			this->dr_len_sz = 0;
			this->dr_pos_sz = 0;
			for(int j = 0; j < int(fields.size()); ++j)
			{
				// std::cout << pos << " " << fields[j].size() << std::endl;
				dr.dir.entries[j].pos = pos;
				dr.dir.entries[j].length = fields[j].size();
				pos += fields[j].size();

				// update the dr_len_sz
				std::stringstream ss_dr_len_sz;
				ss_dr_len_sz << fields[j].size();
				this->dr_len_sz = std::max( this->dr_len_sz, static_cast<int>( ss_dr_len_sz.str().size() ) );
			}
			// update the dr_pos_sz
			std::stringstream ss_dr_pos_sz;
			ss_dr_pos_sz << pos;
			this->dr_pos_sz = static_cast<int>( ss_dr_pos_sz.str().size() );
			//std::cout << "dr pos size: " << this->dr_pos_sz << std::endl;
			//std::cout << "dr len size: " << this->dr_len_sz << std::endl;

			// update the directory size
			std::size_t dir_size = fields.size() * ( this->dr_tag_sz + this->dr_len_sz + this->dr_pos_sz ) + 1;  // +1 for the F_T

			// - fix the leader entries
			//std::cout << "dir size: " << dir_size << std::endl;
			//std::cout << "area size: " << pos << std::endl;
			//std::cout << "rec len: " << ( 24 + dir_size + pos ) << std::endl;
			dr.ldr.rec_len = ( 24 + dir_size + pos );
			//std::cout << "area offset: " << ( 24 + dir_size ) << std::endl;
			dr.ldr.area_offset = ( 24 + dir_size );
			dr.ldr.field_tag_sz = this->dr_tag_sz;
			dr.ldr.field_pos_sz = this->dr_pos_sz;
			dr.ldr.field_len_sz = this->dr_len_sz;

			// - leader
			LeaderDumper ldmp;
			this->_ob += ldmp( dr.ldr );

			// - directory
			DirectoryDumper ddmp;
			this->_ob += ddmp( dr.ldr, dr.dir, this->dr_tag_sz, this->dr_len_sz, this->dr_pos_sz );

			// - uda fields
			for(int j = 0; j < int(fields.size()); ++j)
			{
				this->_ob += fields[j];
			}
		}
	}


}  // hydroffice namespace