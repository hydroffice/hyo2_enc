/// \file record13.cpp
/// \brief HydrOffice S57 record 13
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record13.h"


namespace hyo {

	S57Record13::S57Record13()
	{
		this->name = "Edge";
	}

	void S57Record13::validate()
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

		for(int i = 0; i < int(this->vrpt.size()); i++)
		{
			this->vrpt[i].validate();
			if(!this->vrpt[i].is_valid)
			{
				return;
			}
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

	std::string S57Record13::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<REC #130>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info( spaces + 2 );
		ss << std::endl;
		ss << this->vrid.info( spaces + 2 );
		ss << std::endl;
		ss << this->attv.info( spaces + 2 );
		ss << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<VRPT [" << this->vrpt.size() << " elements]>" << std::endl;
		for(int i = 0; i < int(this->vrpt.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << "[" << std::setfill( '0' ) << std::setw( 3 ) << i << "]" << std::endl;
			ss << this->vrpt[i].info( spaces + 4 );
		}
		ss << std::endl;
		ss << this->sg2d.info( spaces + 2 );
		ss << std::endl;
		ss << this->sg3d.info( spaces + 2 );


		return ss.str();
	}

}  // hydroffice namespace