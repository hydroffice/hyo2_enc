/// \file dr.h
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

#ifndef _HYDROFFICE_ISO8211_DR_H_
#define _HYDROFFICE_ISO8211_DR_H_

#include <vector>
#include <string>

#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/uda.h"


namespace hyo {

	class Dr
	{
	public:
		Dr() : is_valid( false ), ldr( false ), dir( false ) {}
		void validate();

		// debugging
		std::string info();

		// members
		bool is_valid;
		Leader ldr;
		Directory dir;
		Uda uda;

	};

}

#endif