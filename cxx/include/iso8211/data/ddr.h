/// \file ddr.h
/// \brief HydrOffice ISO 8211 DDR
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#ifndef _HYDROFFICE_ISO8211_DDR_H_
#define _HYDROFFICE_ISO8211_DDR_H_

#include <string>

#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/dda.h"


namespace hyo {

class Ddr
{
public:
	Ddr::Ddr() : is_valid( false ), ldr( true ), dir( true ) {}
	void validate();
	std::string info();

	// members
	bool is_valid;
	Leader ldr;
	Directory dir;
	Dda dda;
};

}

#endif