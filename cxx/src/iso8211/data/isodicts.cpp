/// \file isodicts.cpp
/// \brief HydrOffice ISO 8211 dicts
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include "iso8211/data/isodicts.h"


namespace hyo {

	// LdrId

	std::map<uint8_t, std::string> IsoDicts::init_LdrIds()
	{
		std::map<uint8_t, std::string> LdrIds;

		LdrIds['L'] = "DDR";
		LdrIds['D'] = "DR";
		LdrIds['R'] = "RR";

		return LdrIds;
	}

	const std::map<uint8_t, std::string> IsoDicts::LdrIds = IsoDicts::init_LdrIds();

	bool IsoDicts::is_valid_LdrId( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::LdrIds.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::LdrIds.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// IsoVersion

	std::map<uint8_t, std::string> IsoDicts::init_IsoVersions()
	{
		std::map<uint8_t, std::string> IsoVersions;

		IsoVersions[' '] = "First Edition";
		IsoVersions['1'] = "Second Edition";

		return IsoVersions;
	}

	const std::map<uint8_t, std::string> IsoDicts::IsoVersions = IsoDicts::init_IsoVersions();

	bool IsoDicts::is_valid_IsoVersion( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::IsoVersions.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::IsoVersions.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// IntLevel

	std::map<uint8_t, std::string> IsoDicts::init_IntLevels()
	{
		std::map<uint8_t, std::string> IntLevels;

		IntLevels['1'] = "Level 1";
		IntLevels['2'] = "Level 2";
		IntLevels['3'] = "Level 3";

		return IntLevels;
	}

	const std::map<uint8_t, std::string> IsoDicts::IntLevels = IsoDicts::init_IntLevels();

	bool IsoDicts::is_valid_IntLevel( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::IntLevels.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::IntLevels.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// DataStructure

	std::map<uint8_t, std::string> IsoDicts::init_DataStructures()
	{
		std::map<uint8_t, std::string> DataStructures;

		DataStructures[0] = "Elementary";
		DataStructures[1] = "Vector";
		DataStructures[2] = "Array";
		DataStructures[3] = "Concatenated";

		return DataStructures;
	}

	const std::map<uint8_t, std::string> IsoDicts::DataStructures = IsoDicts::init_DataStructures();

	bool IsoDicts::is_valid_DataStructure( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::DataStructures.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::DataStructures.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// DataType

	std::map<uint8_t, std::string> IsoDicts::init_DataTypes()
	{
		std::map<uint8_t, std::string> DataTypes;

		DataTypes[0] = "Character";
		DataTypes[1] = "Implicit point";
		DataTypes[2] = "Explicit point";
		DataTypes[3] = "Explicit point scaled";
		DataTypes[4] = "Char mode bitstring";
		DataTypes[5] = "Binary bitstring";
		DataTypes[6] = "Mixed";

		return DataTypes;
	}

	const std::map<uint8_t, std::string> IsoDicts::DataTypes = IsoDicts::init_DataTypes();

	bool IsoDicts::is_valid_DataType( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::DataTypes.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::DataTypes.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// BinDataType

	std::map<uint8_t, std::string> IsoDicts::init_BinDataTypes()
	{
		std::map<uint8_t, std::string> BinDataTypes;

		BinDataTypes[1] = "Unsigned Integer";
		BinDataTypes[2] = "Signed Integer";
		BinDataTypes[3] = "Real (fixed point)";
		BinDataTypes[4] = "Real (floating)";
		BinDataTypes[5] = "Complex (floating)";

		return BinDataTypes;
	}

	const std::map<uint8_t, std::string> IsoDicts::BinDataTypes = IsoDicts::init_BinDataTypes();

	bool IsoDicts::is_valid_BinDataType( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::BinDataTypes.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::BinDataTypes.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// Printable

	std::map<char, std::string> IsoDicts::init_Printables()
	{
		std::map<char, std::string> Printables;

		Printables['\x00'] = "<NUL>";
		Printables['\x01'] = "<SOH>";
		Printables['\x02'] = "<STX>";
		Printables['\x03'] = "<ETX>";
		Printables['\x04'] = "<EOT>";
		Printables['\x05'] = "<ENQ>";
		Printables['\x06'] = "<ACK>";
		Printables['\x07'] = "<BEL>";
		Printables['\x08'] = "<BS>";
		Printables['\x09'] = "<TAB>";
		Printables['\x0a'] = "<LF>";
		Printables['\x0b'] = "<VT>";
		Printables['\x0c'] = "<FF>";
		Printables['\x0d'] = "<CR>";
		Printables['\x0e'] = "<SO>";
		Printables['\x0f'] = "<SI>";
		Printables['\x10'] = "<DLE>";
		Printables['\x11'] = "<DC1>";
		Printables['\x12'] = "<DC2>";
		Printables['\x13'] = "<DC3>";
		Printables['\x14'] = "<DC4>";
		Printables['\x15'] = "<NAK>";
		Printables['\x16'] = "<SYN>";
		Printables['\x17'] = "<ETB>";
		Printables['\x18'] = "<CAN>";
		Printables['\x19'] = "<EM>";
		Printables['\x1a'] = "<SUB>";
		Printables['\x1c'] = "<FS>";
		Printables['\x1d'] = "<GS>";
		Printables['\x1e'] = "<F_T>";
		Printables['\x1f'] = "<U_T>";
		Printables['\x20'] = "<SPC>";
		Printables['\x1b'] = "<ESC>";
		Printables['\x7F'] = "<DEL>";

		return Printables;
	}

	const std::map<char, std::string> IsoDicts::Printables = IsoDicts::init_Printables();

	bool IsoDicts::is_valid_Printable( char value )
	{
		std::map<char, std::string>::const_iterator it_begin = IsoDicts::Printables.begin();
		std::map<char, std::string>::const_iterator it_end = IsoDicts::Printables.end();
		for(std::map<char, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// FormatDataType

	std::map<uint8_t, std::string> IsoDicts::init_FormatDataTypes()
	{
		std::map<uint8_t, std::string> FormatDataTypes;

		FormatDataTypes[255] = "";
		FormatDataTypes['A'] = "Character";
		FormatDataTypes['I'] = "Integer";
		FormatDataTypes['R'] = "Real";
		FormatDataTypes['S'] = "Scaled";
		FormatDataTypes['C'] = "Character Mode Bit string";
		FormatDataTypes['T'] = "Bit String";
		FormatDataTypes['X'] = "Unused Character Position"; // Unused character positions: 6.4.3.3
		FormatDataTypes['B'] = "Binary MSOF"; // Binary MSOF
		FormatDataTypes['b'] = "Binary LSOF"; // Binary LSOF

		return FormatDataTypes;
	}

	const std::map<uint8_t, std::string> IsoDicts::FormatDataTypes = IsoDicts::init_FormatDataTypes();

	bool IsoDicts::is_valid_FormatDataType( uint8_t value )
	{
		std::map<uint8_t, std::string>::const_iterator it_begin = IsoDicts::FormatDataTypes.begin();
		std::map<uint8_t, std::string>::const_iterator it_end = IsoDicts::FormatDataTypes.end();
		for(std::map<uint8_t, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// Encoding

	std::map<std::string, std::string> IsoDicts::init_Encodings()
	{
		std::map<std::string, std::string> Encodings;

		Encodings["   "] = "ascii";
		Encodings["-A "] = "latin-1";
		Encodings["%/A"] = "ucs-2";

		return Encodings;
	}

	const std::map<std::string, std::string> IsoDicts::Encodings = IsoDicts::init_Encodings();

	bool IsoDicts::is_valid_Encoding( std::string value )
	{
		std::map<std::string, std::string>::const_iterator it_begin = IsoDicts::Encodings.begin();
		std::map<std::string, std::string>::const_iterator it_end = IsoDicts::Encodings.end();
		for(std::map<std::string, std::string>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

	// Token

	std::map<std::string, char> IsoDicts::init_Tokens()
	{
		std::map<std::string, char> Tokens;

		Tokens["F_T"] = '\x1e';
		Tokens["U_T"] = '\x1f';
		Tokens["CIRCUMFLEX"] = '\x5e';
		Tokens["SPC"] = '\x20';
		Tokens["ESC"] = '\x1b';

		return Tokens;
	}

	const std::map<std::string, char> IsoDicts::Tokens = IsoDicts::init_Tokens();

	bool IsoDicts::is_valid_Token( std::string value )
	{
		std::map<std::string, char>::const_iterator it_begin = IsoDicts::Tokens.begin();
		std::map<std::string, char>::const_iterator it_end = IsoDicts::Tokens.end();
		for(std::map<std::string, char>::const_iterator it = it_begin; it != it_end; it++)
		{
			if(it->first == value)
			{
				return true;
			}
		}
		return false;
	}

}  // hydroffice namespace