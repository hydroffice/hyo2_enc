/// \file dda.h
/// \brief HydrOffice ISO 8211 DDA
/// \author: gmasetti@ccom.unh.edu
///
/// Data Descriptive Area
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDA_H_
#define _HYDROFFICE_ISO8211_DDA_H_

#include <string>
#include <vector>
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"


namespace hyo {

	class Leader;
	class Directory;

	class Dda
	{
	public:
		Dda() : is_valid( false ) {}
		void validate();

		// debugging
		std::string info( int spaces = 0 );
		std::string info_entry(int ent_nr, int spaces = 0 );

		// members
		bool is_valid;  // used to define when a leader is validated
		std::vector<DdaEntry> entries;

	};

}

#endif