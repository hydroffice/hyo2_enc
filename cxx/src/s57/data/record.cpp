/// \file record.cpp
/// \brief HydrOffice S57 record
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record.h"


namespace hyo {

	S57Record::S57Record() : is_valid(false), name("Unknown") {}

}  // hydroffice namespace