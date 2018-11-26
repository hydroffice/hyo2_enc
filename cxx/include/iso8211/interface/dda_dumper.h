/// \file dda_dumper.h
/// \brief HydrOffice ISO 8211 DDA dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDA_DUMPER_H_
#define _HYDROFFICE_ISO8211_DDA_DUMPER_H_

#include <string>
#include <vector>

#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;
	class Directory;
	class Dda;

	class DdaDumper
	{
	public:
		DdaDumper() {}

		std::vector<std::string> operator()( const Leader& ldr, const Directory& dir, const Dda& dda );

	private:
		void _dump_fc( const Leader& ldr, const DdaEntry& ent, long long& pos, std::stringstream& ss );
	};

}

#endif