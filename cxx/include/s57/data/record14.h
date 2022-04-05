/// \file record14.h
/// \brief HydrOffice S57 record 14
/// \author: gmasetti@ccom.unh.edu

#ifndef _HYDROFFICE_S57_RECORD_14_H_
#define _HYDROFFICE_S57_RECORD_14_H_

#include <vector>
#include <string>

#include "s57/data/record.h"


namespace hyo {

	class S57Record14 : public S57Record
	{
	public:
		S57Record14();
		void validate();

		// debugging
		std::string info( int spaces = 0 );
	};

}

#endif