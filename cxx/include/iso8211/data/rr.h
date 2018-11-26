/// \file dr.h
/// \brief HydrOffice ISO 8211 DR
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_RR_H_
#define _HYDROFFICE_ISO8211_RR_H_

#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"


namespace hyo {

	// Repeated Record used only if a 'R' record is met
	class Rr
	{
	public:
		Rr() : idx( -1 ) {}

		int idx;  // index on where the 'R' record was first met
		Leader ldr;
		Directory dir;
	};

}

#endif