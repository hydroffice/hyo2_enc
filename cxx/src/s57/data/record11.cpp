/// \file record11.cpp
/// \brief HydrOffice S57 record 11
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include "boost/geometry.hpp"

namespace bg = boost::geometry;

#include "s57/data/record11.h"

namespace hyo {

	S57Record11::S57Record11()
	{
		this->name = "Isolated Node";
	}

	void S57Record11::validate()
	{
		this->is_valid = false;

		this->_0001.validate();
		if(!this->_0001.is_valid)
		{
			return;
		}

		this->vrid.validate();
		if(!this->vrid.is_valid)
		{
			return;
		}

		this->attv.validate();
		if(!this->attv.is_valid)
		{
			return;
		}

		this->sg2d.validate();
		if(!this->sg2d.is_valid)
		{
			return;
		}

		this->sg3d.validate();
		if(!this->sg3d.is_valid)
		{
			return;
		}

		this->is_valid = true;
	}

	std::string S57Record11::info( int spaces )
	{
		std::stringstream ss;

		ss << std::noskipws;
		ss << std::string( spaces, ' ' ) << "<REC #110>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info( spaces + 2 );
		ss << std::endl;
		ss << this->vrid.info( spaces + 2 );
		ss << std::endl;
		ss << this->attv.info( spaces + 2 );
		ss << std::endl;
		ss << this->sg2d.info( spaces + 2 );
		ss << std::endl;
		ss << this->sg3d.info( spaces + 2 );

		return ss.str();
	}

}  // hydroffice namespace