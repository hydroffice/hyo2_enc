/// \file isodicts.h
/// \brief HydrOffice ISO 8211 dicts
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#ifndef _HYDROFFICE_ISO8211_ISODICTS_H_
#define _HYDROFFICE_ISO8211_ISODICTS_H_

#include <string>
#include <map>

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

	class IsoDicts
	{
	public:
		static std::map<uint8_t, std::string> init_LdrIds();
		static std::map<uint8_t, std::string> init_IsoVersions();
		static std::map<uint8_t, std::string> init_IntLevels();
		static std::map<uint8_t, std::string> init_DataStructures();
		static std::map<uint8_t, std::string> init_DataTypes();
		static std::map<uint8_t, std::string> init_BinDataTypes();
		static std::map<char, std::string> init_Printables();
		static std::map<uint8_t, std::string> init_FormatDataTypes();
		static std::map<std::string, std::string> init_Encodings();
		static std::map<std::string, char> init_Tokens();

		static bool is_valid_LdrId( uint8_t );
		static bool is_valid_IsoVersion( uint8_t );
		static bool is_valid_IntLevel( uint8_t );
		static bool is_valid_DataStructure( uint8_t );
		static bool is_valid_DataType( uint8_t );
		static bool is_valid_BinDataType( uint8_t );
		static bool is_valid_Printable( char );
		static bool is_valid_FormatDataType( uint8_t );
		static bool is_valid_Encoding( std::string );
		static bool is_valid_Token( std::string );

		static std::string get_LdrId( uint8_t k ) { return ( IsoDicts::LdrIds.find( k ) == IsoDicts::LdrIds.end() ? "" : IsoDicts::LdrIds.find( k )->second ); }
		static std::string get_IsoVersion( uint8_t k ) { return ( IsoDicts::IsoVersions.find( k ) == IsoDicts::IsoVersions.end() ? "" : IsoDicts::IsoVersions.find( k )->second ); }
		static std::string get_IntLevel( uint8_t k ) { return ( IsoDicts::IntLevels.find( k ) == IsoDicts::IntLevels.end() ? "" : IsoDicts::IntLevels.find( k )->second ); }
		static std::string get_DataStructure( uint8_t k ) { return ( IsoDicts::DataStructures.find( k ) == IsoDicts::DataStructures.end() ? "" : IsoDicts::DataStructures.find( k )->second ); }
		static std::string get_DataType( uint8_t k ) { return ( IsoDicts::DataTypes.find( k ) == IsoDicts::DataTypes.end() ? "" : IsoDicts::DataTypes.find( k )->second ); }
		static std::string get_BinDataType( uint8_t k ) { return ( IsoDicts::BinDataTypes.find( k ) == IsoDicts::BinDataTypes.end() ? "" : IsoDicts::BinDataTypes.find( k )->second ); }
		static std::string get_Printable( char k ) { return ( IsoDicts::Printables.find( k ) == IsoDicts::Printables.end() ? "" : IsoDicts::Printables.find( k )->second ); }
		static std::string get_FormatDataTypes( char k ) { return ( IsoDicts::FormatDataTypes.find( k ) == IsoDicts::FormatDataTypes.end() ? "" : IsoDicts::FormatDataTypes.find( k )->second ); }
		static std::string get_Encodings( std::string k ) { return ( IsoDicts::Encodings.find( k ) == IsoDicts::Encodings.end() ? "" : IsoDicts::Encodings.find( k )->second ); }
		static char get_Tokens( std::string k ) { return ( IsoDicts::Tokens.find( k ) == IsoDicts::Tokens.end() ? ' ' : IsoDicts::Tokens.find( k )->second ); }

		static const std::map<uint8_t, std::string> LdrIds;
		static const std::map<uint8_t, std::string> IsoVersions;
		static const std::map<uint8_t, std::string> IntLevels;
		static const std::map<uint8_t, std::string> DataStructures;
		static const std::map<uint8_t, std::string> DataTypes;
		static const std::map<uint8_t, std::string> BinDataTypes;
		static const std::map<char, std::string> Printables;
		static const std::map<uint8_t, std::string> FormatDataTypes;
		static const std::map<std::string, std::string> Encodings;
		static const std::map<std::string, char> Tokens;
	};

}

#endif