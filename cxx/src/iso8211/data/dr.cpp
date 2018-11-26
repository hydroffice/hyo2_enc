/// \file dd=r.cpp
/// \brief HydrOffice ISO 8211 DR
/// \author: gmasetti@ccom.unh.edu
///
/// A record is composed of a leader, a directory and an area.
/// The area is named :
/// - Data Descriptive Area( DDA ) for DDR
/// - User Data Area( UDA ) for DR
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "iso8211/data/dr.h"
#include "iso8211/data/rr.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void Dr::validate()
	{
		this->is_valid = true;
	}

	std::string Dr::info()
	{
		std::stringstream ss;

		ss << "<DR>" << std::endl;
		ss << "  <valid leader: " << ( this->ldr.is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << "  <valid directory: " << ( this->dir.is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << "  <valid uda: " << ( this->uda.is_valid ? "yes" : "no" ) << ">";

		return ss.str();
	}

}  // hydroffice namespace