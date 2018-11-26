/// \file record05.h
/// \brief HydrOffice S57 record 05
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_05_H_
#define _HYDROFFICE_S57_RECORD_05_H_

#include <vector>
#include <string>

#include "s57/data/record.h"


namespace hyo {

	class S57Record05 : public S57Record
	{
	public:
		S57Record05();
		void validate();

		// debugging
		std::string info( int spaces = 0 );
	};

}

#endif