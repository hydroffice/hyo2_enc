/// \file s57dicts.h
/// \brief HydrOffice S57 dicts
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_DICTS_H_
#define _HYDROFFICE_S57_DICTS_H_

#include <string>
#include <map>
#include <set>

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

	class S57Dicts
	{
	public:
		static std::map<uint8_t, std::string> init_RCNMs();
		static std::map<uint8_t, std::string> init_EXPPs();
		static std::map<std::string, double> init_STEDs();
		static std::map<uint8_t, std::string> init_PRSPs();
		static std::map<uint8_t, std::string> init_PROFs();
		static std::map<uint16_t, std::string> init_AGENs();
		static std::map<uint8_t, std::string> init_DSTRs();
		static std::map<uint8_t, std::string> init_COUNs();
		static std::map<uint8_t, std::string> init_PRIMs();
		static std::map<uint8_t, std::string> init_RUINs();
		static std::map<uint16_t, std::string> init_OBJLs();
		static std::map<uint16_t, std::string> init_OBJLnames();
		static std::map<uint16_t, std::string> init_ATTLs();
		static std::map<uint16_t, std::string> init_ATTLnames();
		static std::map<uint8_t, std::string> init_RINDs();
		static std::map<uint8_t, std::string> init_ORNTs();
		static std::map<uint8_t, std::string> init_USAGs();
		static std::map<uint8_t, std::string> init_MASKs();
		static std::map<uint8_t, std::string> init_TOPIs();

		static bool is_valid_RCNM( uint8_t );
		static bool is_valid_EXPP( uint8_t );
		static bool is_valid_STED( std::string );
		static bool is_valid_PRSP( uint8_t );
		static bool is_valid_PROF( uint8_t );
		static bool is_valid_AGEN( uint16_t );
		static bool is_valid_DSTR( uint8_t );
		static bool is_valid_COUN( uint8_t );
		static bool is_valid_PRIM( uint8_t );
		static bool is_valid_RUIN( uint8_t );
		static bool is_valid_OBJL( uint16_t );
		static bool is_valid_OBJLname( uint16_t );
		static bool is_valid_ATTL( uint16_t );
		static bool is_valid_ATTLname( uint16_t );
		static bool is_valid_RIND( uint8_t );
		static bool is_valid_ORNT( uint8_t );
		static bool is_valid_USAG( uint8_t );
		static bool is_valid_MASK( uint8_t );
		static bool is_valid_TOPI( uint8_t );

		static std::string get_RCNM( uint8_t k ) { return ( S57Dicts::RCNMs.find( k ) == S57Dicts::RCNMs.end() ? "" : S57Dicts::RCNMs.find( k )->second ); }
		static std::string get_EXPP( uint8_t k ) { return ( S57Dicts::EXPPs.find( k ) == S57Dicts::EXPPs.end() ? "" : S57Dicts::EXPPs.find( k )->second ); }
		static double get_STED( std::string k ) { return ( S57Dicts::STEDs.find( k ) == S57Dicts::STEDs.end() ? -1.0 : S57Dicts::STEDs.find( k )->second ); }
		static std::string get_PRSP( uint8_t k ) { return ( S57Dicts::PRSPs.find( k ) == S57Dicts::PRSPs.end() ? "" : S57Dicts::PRSPs.find( k )->second ); }
		static std::string get_PROF( uint8_t k ) { return ( S57Dicts::PROFs.find( k ) == S57Dicts::PROFs.end() ? "" : S57Dicts::PROFs.find( k )->second ); }
		static std::string get_AGEN( uint16_t k ) { return ( S57Dicts::AGENs.find( k ) == S57Dicts::AGENs.end() ? "" : S57Dicts::AGENs.find( k )->second ); }
		static std::string get_DSTR( uint8_t k ) { return ( S57Dicts::DSTRs.find( k ) == S57Dicts::DSTRs.end() ? "" : S57Dicts::DSTRs.find( k )->second ); }
		static std::string get_COUN( uint8_t k ) { return ( S57Dicts::COUNs.find( k ) == S57Dicts::COUNs.end() ? "" : S57Dicts::COUNs.find( k )->second ); }
		static std::string get_PRIM( uint8_t k ) { return ( S57Dicts::PRIMs.find( k ) == S57Dicts::PRIMs.end() ? "" : S57Dicts::PRIMs.find( k )->second ); }
		static std::string get_RUIN( uint8_t k ) { return ( S57Dicts::RUINs.find( k ) == S57Dicts::RUINs.end() ? "" : S57Dicts::RUINs.find( k )->second ); }
		static std::string get_OBJL( uint16_t k ) { return ( S57Dicts::OBJLs.find( k ) == S57Dicts::OBJLs.end() ? "" : S57Dicts::OBJLs.find( k )->second ); }
		static std::string get_OBJLname( uint16_t k ) { return ( S57Dicts::OBJLnames.find( k ) == S57Dicts::OBJLnames.end() ? "" : S57Dicts::OBJLnames.find( k )->second ); }
		static std::string get_ATTL( uint16_t k ) { return ( S57Dicts::ATTLs.find( k ) == S57Dicts::ATTLs.end() ? "" : S57Dicts::ATTLs.find( k )->second ); }
		static std::string get_ATTLname( uint16_t k ) { return ( S57Dicts::ATTLnames.find( k ) == S57Dicts::ATTLnames.end() ? "" : S57Dicts::ATTLnames.find( k )->second ); }
		static std::string get_RIND( uint8_t k ) { return ( S57Dicts::RINDs.find( k ) == S57Dicts::RINDs.end() ? "" : S57Dicts::RINDs.find( k )->second ); }
		static std::string get_ORNT( uint8_t k ) { return ( S57Dicts::ORNTs.find( k ) == S57Dicts::ORNTs.end() ? "" : S57Dicts::ORNTs.find( k )->second ); }
		static std::string get_USAG( uint8_t k ) { return ( S57Dicts::USAGs.find( k ) == S57Dicts::USAGs.end() ? "" : S57Dicts::USAGs.find( k )->second ); }
		static std::string get_MASK( uint8_t k ) { return ( S57Dicts::MASKs.find( k ) == S57Dicts::MASKs.end() ? "" : S57Dicts::MASKs.find( k )->second ); }
		static std::string get_TOPI( uint8_t k ) { return ( S57Dicts::TOPIs.find( k ) == S57Dicts::TOPIs.end() ? "" : S57Dicts::TOPIs.find( k )->second ); }

		static const std::map<uint8_t, std::string> RCNMs;
		static const std::map<uint8_t, std::string> EXPPs;
		static const std::map<std::string, double> STEDs;
		static const std::map<uint8_t, std::string> PRSPs;
		static const std::map<uint8_t, std::string> PROFs;
		static const std::map<uint16_t, std::string> AGENs;
		static const std::map<uint8_t, std::string> DSTRs;
		static const std::map<uint8_t, std::string> COUNs;
		static const std::map<uint8_t, std::string> PRIMs;
		static const std::map<uint8_t, std::string> RUINs;
		static const std::map<uint16_t, std::string> OBJLs;
		static const std::map<uint16_t, std::string> OBJLnames;
		static const std::map<uint16_t, std::string> ATTLs;
		static const std::map<uint16_t, std::string> ATTLnames;
		static const std::map<uint8_t, std::string> RINDs;
		static const std::map<uint8_t, std::string> ORNTs;
		static const std::map<uint8_t, std::string> USAGs;
		static const std::map<uint8_t, std::string> MASKs;
		static const std::map<uint8_t, std::string> TOPIs;
	};

}

#endif