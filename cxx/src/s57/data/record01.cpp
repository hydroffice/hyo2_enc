/// \file record01.cpp
/// \brief HydrOffice S57 record 01
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record01.h"


namespace hyo {

	S57Record01::S57Record01()
	{
		this->name = "Data Set General Information";
	}

	void S57Record01::validate()
	{
		this->is_valid = false;

		this->_0001.validate();
		if(!this->_0001.is_valid)
		{
			return;
		}

		this->dsid.validate();
		if(!this->dsid.is_valid)
		{
			return;
		}

		this->dssi.validate();
		if(!this->dssi.is_valid)
		{
			return;
		}

		this->is_valid = true;
	}

	std::string S57Record01::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<REC #10>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info( spaces + 2 );
		ss << std::endl;
		ss << this->dsid.info( spaces + 2 );
		ss << std::endl;
		ss << this->dssi.info( spaces + 2 );

		return ss.str();
	}

}  // hydroffice namespace