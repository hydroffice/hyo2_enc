/// \file leader_dumper.h
/// \brief HydrOffice ISO 8211 leader dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_LEADER_DUMPER_H_
#define _HYDROFFICE_ISO8211_LEADER_DUMPER_H_

#include <string>
#include "iso8211/data/isodicts.h"


namespace hyo {

	class Leader;

	class LeaderDumper
	{
	public:
		LeaderDumper() {}
		std::string operator()( const Leader& leader );

	};

}

#endif