/// \file ddf.cpp
/// \brief HydrOffice ISO 8211 DDF
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include "iso8211/data/ddf.h"

#include <sstream>


namespace hyo {

	Ddf::~Ddf() {}

	void Ddf::validate()
	{
		this->is_valid = true;
	}

	std::string Ddf::info()
	{
		std::stringstream ss;

		ss << "<DDF>" << std::endl;
		ss << "  <valid: " << (this->is_valid ? "yes" : "no") << ">" << std::endl;
		ss << "  <DRs: " << this->drs.size() << ">";

		return ss.str();
	}

}  // hydroffice namespace