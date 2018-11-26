/// \file directory.h
/// \brief HydrOffice ISO 8211 directory
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DIRECTORY_H_
#define _HYDROFFICE_ISO8211_DIRECTORY_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;

	class Directory
	{
	public:
		Directory( bool is_ddr = false ) : is_ddr( is_ddr ), is_valid( false ) {}
		void validate( Leader& ddr_ldr );

		// debugging
		std::string info( int spaces = 0 );

		// members
		bool is_ddr;  // used to switch among DDR and normal DR
		bool is_valid;  // used to define when a leader is validated
		std::vector<DirEntry> entries;
	};

}

#endif