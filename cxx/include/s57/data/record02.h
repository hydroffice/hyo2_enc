/// \file record02.h
/// \brief HydrOffice S57 record 02
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_02_H_
#define _HYDROFFICE_S57_RECORD_02_H_

#include <vector>
#include <string>

#include "s57/data/record.h"
#include "s57/data/fields.h"


namespace hyo {

	class S57Record02 : public S57Record
	{
	public:
		S57Record02();
		void validate();

		// debugging
		std::string info( int spaces = 0 );

		DSPM dspm;

	};

}

#endif