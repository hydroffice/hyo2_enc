/// \file uda_dumper.h
/// \brief HydrOffice ISO 8211 UDA dumper
/// \author: gmasetti@ccom.unh.edu
///
/// User Data Area dumper
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_UDA_DUMPER_H_
#define _HYDROFFICE_ISO8211_UDA_DUMPER_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Ddr;
	class Leader;
	class Directory;
	class Uda;

	class UdaDumper
	{
	public:
		UdaDumper() {}
		std::vector<std::string> operator()( const Ddr& ddr, const Leader& ldr, const Directory& dir, const Uda& uda );

	private:
		void _dump_default( const Ddr& ddr, const UdaEntry& ent, long long& pos, std::stringstream& ss );
	};

}

#endif