/// \file fspt.h
/// \brief HydrOffice S57 FSPT field
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_FSPT_H_
#define _HYDROFFICE_S57_FSPT_H_

#include <vector>
#include <string>
#include "boost/geometry.hpp"

#include "s57/data/record11.h"
#include "s57/data/record12.h"
#include "s57/data/record13.h"
#include "s57/data/record14.h"

namespace bg = boost::geometry;

#ifdef _MSC_VER
#if _MSC_VER >= 1600
#include <cstdint>
#else
typedef __int8              int8_t;
typedef __int16             int16_t;
typedef __int32             int32_t;
typedef __int64             int64_t;
typedef unsigned __int8     uint8_t;
typedef unsigned __int16    uint16_t;
typedef unsigned __int32    uint32_t;
typedef unsigned __int64    uint64_t;
#endif
#elif __GNUC__ >= 3
#include <cstdint>
#endif

namespace hyo {

	struct FSPT  // 7.6.8
	{
		FSPT() : is_valid( false ), name( "Feature Record to Spatial Record Pointer" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint8_t ornt;
		uint8_t usag;
		uint8_t mask;

		std::vector<S57Record11> rec11s;
		std::vector<S57Record12> rec12s;
		std::vector<S57Record13> rec13s;
		std::vector<S57Record14> rec14s;
	};

}

#endif