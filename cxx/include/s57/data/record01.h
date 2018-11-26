/// \file record01.h
/// \brief HydrOffice S57 record 01
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_01_H_
#define _HYDROFFICE_S57_RECORD_01_H_

#include <vector>
#include <string>

#include "s57/data/record.h"
#include "s57/data/fields.h"


namespace hyo {

	class S57Record01 : public S57Record
	{
	public:
		S57Record01();
		void validate();

		// debugging
		std::string info( int spaces = 0 );

		DSID dsid;
		DSSI dssi;
	};

}

#endif