/// \file helper.cpp
/// \brief HydrOffice S57 helper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include "s57/data/helper.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

#include <ctime>


namespace hyo {

	std::string format_date_string( std::string input )
	{
		if(input.size() != 8)
		{
			std::string empty;
			return empty;
		}

    	// stream for output
		std::stringstream oss;

		// create the output;
		oss << input.substr(0, 4) << "-" << input.substr( 4, 2 ) << "-" << input.substr( 6, 2 );

		return oss.str();
	}

}  // hydroffice namespace