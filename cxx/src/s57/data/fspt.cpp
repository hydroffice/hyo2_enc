/// \file fspt.cpp
/// \brief HydrOffice S57 FSPT field
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/fspt.h"
#include "s57/data/s57dicts.h"
#include "s57/data/helper.h"


namespace hyo {

	// FSPT

	void FSPT::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_ORNT( this->ornt ))
		{
			std::stringstream ss;
			ss << "Warning: invalid ORNT: " << this->ornt;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_USAG( this->usag ))
		{
			std::stringstream ss;
			ss << "Warning: invalid USAG: " << this->usag;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_MASK( this->mask ))
		{
			std::stringstream ss;
			ss << "Warning: invalid MASK: " << this->mask;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string FSPT::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<FSPT>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<ORNT - Orientation: " << unsigned(this->ornt) << "(" << S57Dicts::get_ORNT(this->ornt) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<USAG - Usage Indicator: " << unsigned(this->usag) << "(" << S57Dicts::get_USAG(this->usag) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<MASK - Masking Indicator: " << unsigned(this->mask) << "(" << S57Dicts::get_MASK(this->mask) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NAME: " << unsigned(this->rcnm) << "(" << S57Dicts::get_RCNM( this->rcnm ) << ")/" << this->rcid << ">" << std::endl;

		for(int i = 0; i < int(this->rec11s.size()); i++)
		{
			ss << this->rec11s[i].info( spaces + 4 );
		}

		for(int i = 0; i < int(this->rec12s.size()); i++)
		{
			ss << this->rec12s[i].info( spaces + 4 );
		}

		for(int i = 0; i < int(this->rec13s.size()); i++)
		{
			ss << this->rec13s[i].info( spaces + 4 );
		}

		for(int i = 0; i < int(this->rec14s.size()); i++)
		{
			ss << this->rec14s[i].info( spaces + 4 );
		}

		return ss.str();
	}
}  // hydroffice namespace