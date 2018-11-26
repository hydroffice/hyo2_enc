/// \file record11.h
/// \brief HydrOffice S57 record 11
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_RECORD_11_H_
#define _HYDROFFICE_S57_RECORD_11_H_

#include <vector>
#include <string>

#include "s57/data/record.h"
#include "s57/data/fields.h"


namespace hyo {

	class S57Record11 : public S57Record
	{
	public:
		S57Record11();
		void validate();

		// debugging
		std::string info(int spaces=0);

		VRID vrid;
		ATTV attv;
		SG2D sg2d;
		SG3D sg3d;

	};

}

#endif