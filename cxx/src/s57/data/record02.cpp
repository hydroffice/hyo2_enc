/// \file record02.cpp
/// \brief HydrOffice S57 record 02
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record02.h"


namespace hyo {

	S57Record02::S57Record02()
	{
		this->name = "Data Set Geographic Reference";
	}

	void S57Record02::validate()
	{
		this->is_valid = false;

		this->_0001.validate();
		if(!this->_0001.is_valid)
		{
			return;
		}

		this->dspm.validate();
		if(!this->dspm.is_valid)
		{
			return;
		}

		this->is_valid = true;
	}

	std::string S57Record02::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<REC #20>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info( spaces + 2 );
		ss << std::endl;
		ss << this->dspm.info( spaces + 2 );

		return ss.str();
	}

}  // hydroffice namespace