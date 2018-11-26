/// \file record09.h
/// \brief HydrOffice S57 record 009
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_09_H_
#define _HYDROFFICE_S57_RECORD_09_H_

#include <vector>
#include <string>

#include "s57/data/record.h"


namespace hyo {

	class S57Record09 : public S57Record
	{
	public:
		S57Record09();
		void validate();

		// debugging
		std::string info( int spaces = 0 );
	};

}

#endif