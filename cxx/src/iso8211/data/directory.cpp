/// \file directory.cpp
/// \brief HydrOffice ISO 8211 leader
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	// Perform several sanity checks on the read data
	void Directory::validate( Leader& ddr_ldr )
	{
		if(this->is_ddr)
		{
			this->is_valid = true;
			return;
		}

		bool has_00 = false, has_01 = false, has_02 = false, has_03 = false, has_04 = false, 
			has_05 = false, has_06 = false, has_07 = false, has_08 = false, has_09 = false;

		for(int i = 0; i < int(this->entries.size()); i++)
		{		
			int tag_nr;
			if(interpretable_chars_as_int( this->entries[i].tag, 0, this->entries[i].tag.size() ))  // chaeck if interpreatable as integer
			{
				tag_nr = interpret_chars_as_int( this->entries[i].tag, 0, this->entries[i].tag.size() );
			}
			else  // not a special tag
			{
				continue; 
			}

			if(tag_nr == 0)
			{
				has_00 = true;
			}
			else if( tag_nr == 1 )
			{
				has_01 = true;
				// except for the LINKS field (0..9) shall occur first in the DR directory: 6.2.2
				if(has_09)  
				{
					if(i > 1)
					{
						throw std::runtime_error( "a 0..1 field is mandatory to be second after 0..9" );
					}
				}
				else
				{
					if(i > 0)
					{
						throw std::runtime_error( "a 0..1 field is mandatory to be first" );
					}
				}
			}
			else if(tag_nr == 2)
			{
				has_02 = true;
			}
			else if(tag_nr == 3)
			{
				has_03 = true;
			}
			else if(tag_nr == 4)
			{
				has_04 = true;
			}
			else if(tag_nr == 5)
			{
				has_05 = true;
			}
			else if(tag_nr == 6)
			{
				has_06 = true;
			}
			else if(tag_nr == 7)
			{
				has_07 = true;
			}
			else if(tag_nr == 8)
			{
				has_08 = true;
			}
			else if(tag_nr == 9)
			{
				has_09 = true;
				if(i > 0)
				{
					throw std::runtime_error( "a 0..9 field is mandatory to be first" );
				}
			}
			else
			{
				throw std::runtime_error( "unknwon special field: " + tag_nr );
			}

		}

		// if this is a version 0, a 0..1 field is mandatory
		if(ddr_ldr.version == ' ')
		{
			if(!has_01)
			{
				throw std::runtime_error( "a 0..1 field is mandatory for DR in version 0" );
			}
		}

		//	these fields only in DDR: 6.2.1, 6.2.3, 6.2.4
		if(has_00 || has_02 || has_03)
		{
			std::stringstream ss;
			ss << "invalid fields present in DR: " << ( has_00 ? "[0..0]" : "" ) << ( has_02 ? "[0..2]" : "" ) << ( has_03 ? "[0..3]" : "" );
			throw std::runtime_error( ss.str() );
		}

		//	unused fields: reserved for future standardization: 6.2.5
		if(has_04 || has_05 || has_06 || has_07 || has_08)
		{
			std::stringstream ss;
			ss << "unused fields present in DR: " << ( has_04 ? "[0..4]" : "" ) << ( has_05 ? "[0..5]" : "" ) << ( has_06 ? "[0..6]" : "" )
				<< ( has_07 ? "[0..7]" : "" ) << ( has_08 ? "[0..8]" : "" );
			throw std::runtime_error( ss.str() );
		}

		this->is_valid = true;
	}

	std::string Directory::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;
		
		ss << std::string( spaces, ' ' ) << "<Directory>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is DDR: " << ( this->is_ddr ? "yes" : "no" ) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is valid: " << ( this->is_valid ? "yes" : "no" ) << ">";

		ss << std::string( spaces + 2, ' ' ) << "<entries: " << this->entries.size() << ">" << std::endl;
		for(int i = 0; i < int(this->entries.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << "<" << this->entries[i].tag << " pos:" << this->entries[i].pos << " size:" << this->entries[i].length << ">" << std::endl;
		}
		
		return ss.str();
	}

}  // hydroffice namespace