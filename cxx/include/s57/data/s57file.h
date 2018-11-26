/// \file s57file.h
/// \brief HydrOffice S57 file
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57FILE_H_
#define _HYDROFFICE_S57FILE_H_

#include <vector>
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

#include "s57/data/s57dicts.h"
#include "s57/data/record01.h"
#include "s57/data/record02.h"
#include "s57/data/record03.h"
#include "s57/data/record04.h"
#include "s57/data/record05.h"
#include "s57/data/record06.h"
#include "s57/data/record07.h"
#include "s57/data/record08.h"
#include "s57/data/record09.h"
#include "s57/data/record10.h"
#include "s57/data/record11.h"
#include "s57/data/record12.h"
#include "s57/data/record13.h"
#include "s57/data/record14.h"


namespace hyo {

	class S57File
	{
	public:
		S57File( bool is_valid = false ) : is_valid(is_valid) {}
		~S57File();
		void validate();

		bool rec10s_has_ffpt( FFPT ffpt );
		S57Record10 get_rec10( FFPT ffpt );
		bool rec11s_has_rcid(uint32_t rcid);
		S57Record11 get_rec11( uint32_t rcid );
		bool rec12s_has_rcid( uint32_t rcid );
		S57Record12 get_rec12( uint32_t rcid );
		bool rec13s_has_rcid( uint32_t rcid );
		S57Record13 get_rec13( uint32_t rcid );
		bool rec14s_has_rcid( uint32_t rcid );
		S57Record14 get_rec14( uint32_t rcid );

		std::string info();

		// members
		bool is_valid;

		std::vector<S57Record01> rec01s;
		std::vector<S57Record02> rec02s;
		std::vector<S57Record03> rec03s;
		std::vector<S57Record04> rec04s;
		std::vector<S57Record05> rec05s;
		std::vector<S57Record06> rec06s;
		std::vector<S57Record07> rec07s;
		std::vector<S57Record08> rec08s;
		std::vector<S57Record09> rec09s;
		std::vector<S57Record10> rec10s;
		std::vector<S57Record11> rec11s;
		std::vector<S57Record12> rec12s;
		std::vector<S57Record13> rec13s;
		std::vector<S57Record14> rec14s;

		std::vector<int> order;
	};

}

#endif