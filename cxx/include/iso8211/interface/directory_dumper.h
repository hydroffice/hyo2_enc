/// \file directory_dumper.h
/// \brief HydrOffice ISO 8211 directory dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DIRECTORY_DUMPER_H_
#define _HYDROFFICE_ISO8211_DIRECTORY_DUMPER_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;
	class Directory;

	class DirectoryDumper
	{
	public:
		DirectoryDumper(){ }
		std::string operator()( const Leader& ldr, const Directory& dir, int tag_sz, int len_sz, int pos_sz );
	};

}

#endif