/// \file record07.h
/// \brief HydrOffice S57 record 07
/// \author: gmasetti@ccom.unh.edu

#ifndef _HYDROFFICE_S57_RECORD_07_H_
#define _HYDROFFICE_S57_RECORD_07_H_

#include <vector>
#include <string>

#include "s57/data/record.h"


namespace hyo {

	class S57Record07 : public S57Record
	{
	public:
		S57Record07();
		void validate();

		// debugging
		std::string info( int spaces = 0 );
	};

}

#endif