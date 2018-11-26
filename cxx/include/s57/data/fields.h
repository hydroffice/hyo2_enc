/// \file record.h
/// \brief HydrOffice S57 fields
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_FIELDS_H_
#define _HYDROFFICE_S57_FIELDS_H_

#include <vector>
#include <string>

#include "s57/data/geometries.h"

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

	struct _0001
	{
		_0001() : is_valid( false ), name("ISO/IEC 8211 Record Identifier"), id( -1 ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint16_t id;
	};

	struct DSID  // 7.3.1.1
	{
		DSID() : is_valid( false ), name( "Data Set Identification" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint8_t expp;
		uint8_t intu;
		std::string dsnm;
		std::string edtn;
		std::string updn;
		std::string uadt;
		std::string isdt;
		double sted;
		uint8_t prsp;
		std::string psdn;
		std::string pred;
		uint8_t prof;
		uint16_t agen;
		std::string comt;
	};

	struct DSSI  // 7.3.1.2
	{
		DSSI() : is_valid( false ), name( "Data Set Structure Information" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t dstr;
		uint8_t aall;
		uint8_t nall;
		uint32_t nomr;
		uint32_t nocr;
		uint32_t nogr;
		uint32_t nolr;
		uint32_t noin;
		uint32_t nocn;
		uint32_t noed;
		uint32_t nofa;
	};

	struct DSPM  // 7.3.2.1
	{
		DSPM() : is_valid( false ), name( "Data Set Parameter" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint8_t hdat;
		uint8_t vdat;
		uint8_t sdat;
		uint32_t cscl;
		uint8_t duni;
		uint8_t huni;
		uint8_t puni;
		uint8_t coun;
		uint32_t comf;
		uint32_t somf;
		std::string comt;
	};

	struct FRID  // 7.6.1
	{
		FRID() : is_valid( false ), name( "Feature Record Identifier" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint8_t prim;
		uint8_t grup;
		uint16_t objl;
		uint16_t rver;
		uint8_t ruin;
	};

	struct FOID  // 7.6.2
	{
		FOID() : is_valid( false ), name( "Feature Object Identifier" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint16_t agen;
		uint32_t fidn;
		uint16_t fids;
	};

	struct ATTF  // 7.6.3
	{
		ATTF() : is_valid( false ), name( "Feature Record Attribute" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		std::vector<uint16_t> attl;
		std::vector<std::string> atvl;
	};

	struct NATF  // 7.6.4
	{
		NATF() : is_valid( false ), name( "Feature Record National Attribute" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		std::vector<uint16_t> attl;
		std::vector<std::string> atvl;
	};

	struct FFPT  // 7.6.6
	{
		FFPT() : is_valid( false ), is_present( false ), name( "Feature Record to Feature Object Pointer" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;
		bool is_present;

		uint16_t agen;
		uint32_t fidn;
		uint16_t fids;
		uint8_t rind;
		std::string comt;
	};

	struct VRID  // 7.7.1.1
	{
		VRID() : is_valid( false ), name( "Vector Record Identifier" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint16_t rver;
		uint8_t ruin;
	};

	struct ATTV  // 7.7.1.2
	{
		ATTV() : is_valid( false ), name( "Vector Record Attribute" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		std::vector<uint16_t> attl;
		std::vector<std::string> atvl;
	};

	struct VRPT  // 7.7.1.4
	{
		VRPT() : is_valid( false ), name( "Vector Record Pointer" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		uint8_t rcnm;
		uint32_t rcid;
		uint8_t ornt;
		uint8_t usag;
		uint8_t topi;
		uint8_t mask;
	};

	struct SG2D  // 7.7.1.6
	{
		SG2D() : is_valid( false ), name( "2-D Coordinate" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		std::vector<geo2> geo2s;
	};

	struct SG3D  // 7.7.1.7
	{
		SG3D() : is_valid( false ), name( "3-D Coordinate (Sounding Array)" ) {}
		void validate();
		std::string info( int spaces = 0 );

		std::string name;
		bool is_valid;

		std::vector<geo3> geo3s;
	};

}

#endif