/// \file structs.cpp
/// \brief HydrOffice ISO 8211 interface structs
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include "iso8211/interface/structs.h"
#include "iso8211/data/isodicts.h"

#include <sstream>


namespace hyo {

	Index::Index() : id( -1 ), idx( -1 ), offset( -1 ), rec_len( -1 ) {}

	std::string Index::info()
	{
		std::stringstream ss;

		ss << "<Index: id: " << (unsigned) this->id << "[" << this->id << "], idx:" << this->idx << ", offset:" << this->offset << ", length:" << this->rec_len << ">";

		return ss.str();
	}

}  // hydroffice namespace