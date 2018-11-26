/// \file leader.cpp
/// \brief HydrOffice ISO 8211 leader
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	Leader::Leader( bool is_ddr ) : is_ddr( is_ddr ), is_valid( false ),
		rec_len( 0 ),  // *** to be calculated
		app_ind( ' ' ),
		field_control_len( 9 ),  // fixed in S57
		area_offset( 0 ),  // *** to be calculated
		field_len_sz( 0 ),  // *** to be calculated
		field_pos_sz( 0 ),  // *** to be calculated
		reserved( 0 ),
		field_tag_sz( 4 )
	{
		if(this->is_ddr)  // DDR Leader
		{
			this->level = '3';
			this->leader_id = 'L';
			this->code_ext = 'E';
			this->version = '1';
			this->ext_char_set = " ! ";
		}
		else  // DR Leader
		{
			this->level = ' ';
			this->leader_id = 'D';
			this->code_ext = ' ';
			this->version = ' ';
			this->ext_char_set = "   ";
		}
	}

	// Perform several sanity checks on the read data
	void Leader::validate()
	{
		// common (both DR and DDR) checks
		long long res = this->directory_sz() % this->entry_sz();
		if(res != 1)
		{
			std::stringstream ss;
			ss << "the leader-based directory size is not a multiple of the entry size + 1: " << this->directory_sz() << ", " << this->entry_sz();
			throw std::runtime_error( ss.str() );
		}

		if(( this->rec_len < 24 ) || ( this->rec_len > 1000000000 ))
		{
			std::stringstream ss;
			ss << "suspicious record length: " << this->rec_len;
      std::cout << ss.str() << std::endl;
			// throw std::runtime_error( ss.str() );
		}

		if(( this->area_offset < 24 ) || ( this->area_offset > 1000000 ))
		{
			std::stringstream ss;
			ss << "invalid area offset: " << this->area_offset;
			throw std::runtime_error( ss.str() );
		}

		// DDR checks
		if(this->is_ddr)
		{

			if(!IsoDicts::is_valid_IntLevel( this->level ))
			{
				std::stringstream ss;
				ss << "invalid interchange level in DDR leader: " << this->level;
				throw std::runtime_error( ss.str() );
			}
			if(this->leader_id != 'L')
			{
				std::stringstream ss;
				ss << "invalid leader identifier for DDR leader: " << this->leader_id;
				throw std::runtime_error( ss.str() );
			}
			if(!IsoDicts::is_valid_IsoVersion( this->version ))
			{
				std::stringstream ss;
				ss << "invalid standard version for DDR leader: " << this->version;
				throw std::runtime_error( ss.str() );
			}
			if(( this->field_control_len < 0 ) || ( this->field_control_len > 1000000 ))
			{
				std::stringstream ss;
				ss << "invalid field control length for DDR leader: " << this->field_control_len;
				throw std::runtime_error( ss.str() );
			}
			if(( this->field_len_sz < 0 ) || ( this->field_len_sz > 1000000 ))
			{
				std::stringstream ss;
				ss << "invalid field length size for DDR leader: " << this->field_len_sz;
				throw std::runtime_error( ss.str() );
			}
			if(( this->field_pos_sz < 0 ) || ( this->field_pos_sz > 1000000 ))
			{
				std::stringstream ss;
				ss << "invalid field position size for DDR leader: " << this->field_pos_sz;
				throw std::runtime_error( ss.str() );
			}
			if(( this->field_tag_sz < 0 ) || ( this->field_tag_sz > 1000000 ))
			{
				std::stringstream ss;
				ss << "invalid field tag size for DDR leader: " << this->field_tag_sz;
				throw std::runtime_error( ss.str() );
			}

		}
		else  // DR checks
		{
			if(( this->leader_id != 'D' ) && ( this->leader_id != 'R' ))
			{
				std::stringstream ss;
				ss << "invalid leader identifier for DR leader: " << this->leader_id;
				throw std::runtime_error( ss.str() );
			}
		}

		this->is_valid = true;

	}

	int Leader::entries_nr()
	{
		if(( this->directory_sz() < 0 ) || ( this->entry_sz() <= 0 ))
		{
			return 0;
		}
		return static_cast<int>( this->directory_sz() / this->entry_sz() );
	}

	std::string Leader::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<Leader>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is DDR: " << ( this->is_ddr ? "yes" : "no" ) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is valid: " << ( this->is_valid ? "yes" : "no" ) << ">" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<record length: " << this->rec_len << ">" << std::endl;
		if(this->is_ddr)
		{
			ss << std::string( spaces + 2, ' ' ) << "<interchange level: " << this->level << "(" << IsoDicts::get_IntLevel( this->level ) << ")>" << std::endl;
		}
		ss << std::string( spaces + 2, ' ' ) << "<identifier: " << this->leader_id << "[" << IsoDicts::get_LdrId( this->leader_id ) << "]>" << std::endl;
		if(this->is_ddr)
		{
			ss << std::string( spaces + 2, ' ' ) << "<inline code extension: " << this->code_ext << ">" << std::endl;
			ss << std::string( spaces + 2, ' ' ) << "<standard version: " << this->version << "(" << IsoDicts::get_IsoVersion( this->version ) << ")>" << std::endl;
			ss << std::string( spaces + 2, ' ' ) << "<app indicator: " << make_printable(this->app_ind) << ">" << std::endl;
			ss << std::string( spaces + 2, ' ' ) << "<field control length: " << this->field_control_len << ">" << std::endl;
		}
		ss << std::string( spaces + 2, ' ' ) << "<area offset: " << this->area_offset << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<directory size*: " << this->directory_sz() << ">" << std::endl;
		if(this->is_ddr)
		{
			ss << std::string( spaces + 2, ' ' ) << "<default ext.charset: " << make_printable( this->ext_char_set ) << ">" << std::endl;
		}
		ss << std::string( spaces + 2, ' ' ) << "<field length size: " << unsigned(this->field_len_sz) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<field position size:  " << unsigned(this->field_pos_sz) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<reserved: " << unsigned(this->reserved) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<field tag size: " << unsigned(this->field_tag_sz) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<entry size*: " << this->entry_sz() << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<directory entries*: " << this->entries_nr() << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<area size*: " << this->area_sz() << ">";

		return ss.str();
	}

}  // hydroffice namespace