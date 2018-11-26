/// \file record13.h
/// \brief HydrOffice S57 record 13
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_13_H_
#define _HYDROFFICE_S57_RECORD_13_H_

#include <vector>
#include <string>

#include "s57/data/record.h"


namespace hyo {

	class S57Record13 : public S57Record
	{
	public:
		S57Record13();
		void validate();

		// debugging
		std::string info( int spaces = 0 );

		VRID vrid;
		ATTV attv;
		SG2D sg2d;
		SG3D sg3d;
		std::vector<VRPT> vrpt;

	};

}

#endif