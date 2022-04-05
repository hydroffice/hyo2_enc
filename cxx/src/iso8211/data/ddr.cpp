/// \file ddr.cpp
/// \brief HydrOffice ISO 8211 DDR
/// \author: gmasetti@ccom.unh.edu
///
/// A record is composed of a leader, a directory and an area.
/// The area is named :
/// - Data Descriptive Area( DDA ) for DDR
/// - User Data Area( UDA ) for DR
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "iso8211/data/ddr.h"

namespace hyo {

	void Ddr::validate()
	{
		this->is_valid = true;
	}

	std::string Ddr::info()
	{
		std::stringstream ss;

		ss << "<DDR>" << std::endl;
		ss << "  <valid leader: " << ( this->ldr.is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << "  <valid directory: " << ( this->dir.is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << "  <valid dda: " << ( this->dda.is_valid ? "yes" : "no" ) << ">";

		return ss.str();
	}

}  // hydroffice namespace