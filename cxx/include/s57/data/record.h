/// \file record.h
/// \brief HydrOffice S57 record
/// \author: gmasetti@ccom.unh.edu

#ifndef _HYDROFFICE_S57_RECORD_H_
#define _HYDROFFICE_S57_RECORD_H_

#include <vector>
#include <string>

#include "s57/data/fields.h"


namespace hyo {

	class S57Record
	{
	public:
		S57Record();
		void validate() { is_valid = true; }

		// members
		bool is_valid;
		std::string name;
		_0001 _0001;
	};

}

#endif