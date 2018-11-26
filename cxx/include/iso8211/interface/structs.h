/// \file structs.h
/// \brief HydrOffice ISO 8211 interface structs
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_INTERFACE_STRUCTS_H_
#define _HYDROFFICE_ISO8211_INTERFACE_STRUCTS_H_

#include <string>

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

	struct Index
	{
		uint8_t id;
		int idx;
		long long offset;
		long long rec_len;

		Index();
		std::string info();
	};

}

#endif