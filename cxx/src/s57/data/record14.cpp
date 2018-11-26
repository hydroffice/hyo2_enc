/// \file record01.cpp
/// \brief HydrOffice S57 record 14
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record14.h"


namespace hyo {

	S57Record14::S57Record14()
	{
		this->name = "Face";
	}

	void S57Record14::validate()
	{
		this->is_valid = false;

		this->_0001.validate();
		if(!this->_0001.is_valid)
		{
			return;
		}

		this->is_valid = true;
	}

	std::string S57Record14::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<REC #140>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "WARNING: only partially implemented!" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info(spaces + 2);

		return ss.str();
	}

}  // hydroffice namespace