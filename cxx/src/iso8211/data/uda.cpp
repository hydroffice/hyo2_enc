/// \file uda.cpp
/// \brief HydrOffice ISO 8211 uda
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/data/uda.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	// Perform several sanity checks on the read data
	void Uda::validate()
	{
		this->is_valid = true;
	}

	std::string Uda::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;
		
		ss << std::string( spaces, ' ' ) << "<UDA>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is valid: " << ( this->is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<entries: " << this->entries.size() << ">" << std::endl;

		for(int i = 0; i < int(this->entries.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << std::endl << this->info_entry( i );
		}

		return ss.str();
	}

	std::string Uda::info_entry(int ent_nr, int spaces )
	{
		if(( ent_nr < 0 ) || ( ent_nr >= int(this->entries.size()) ))
		{
			throw std::runtime_error( "invalid entry number:" + ent_nr );
		}

		std::stringstream ss;
		ss << std::noskipws;

		UdaEntry& ent = this->entries[ent_nr];  // to reduce verbosity

		ss << std::string( spaces, ' ' ) << "<" << ent.tag << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<name: " << ent.name << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<encoding: " << ent.encoding << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<repetitions: " << ent.repetitions << ">" << std::endl;
		if(ent.labels.size() > 0)
		{
			ss << std::string( spaces + 2, ' ' ) << "<labels:";
			for(int i = 0; i < int(ent.labels.size()); i++)
			{
				ss << " " << ent.labels[i];
			}
			ss << ">" << std::endl;
		}

		ss << std::string( spaces + 2, ' ' ) << "<subfields [" << ent.subfields.size() << "]>" << std::endl;
		for(int i = 0; i < int(ent.subfields.size()); i++)
		{
			// unsigned ints
			pUdaSFUInt64 p_uint64( std::tr1::dynamic_pointer_cast<UdaSFUInt64>( ent.subfields[i] ) );
			if(p_uint64)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_uint64->value << ">" << std::endl;
				continue;
			}
			pUdaSFUInt32 p_uint32( std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[i] ) );
			if(p_uint32)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_uint32->value << ">" << std::endl;
				continue;
			}
			pUdaSFUInt16 p_uint16( std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[i] ) );
			if(p_uint16)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_uint16->value << ">" << std::endl;
				continue;
			}
			pUdaSFUInt8 p_uint8( std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[i] ) );
			if(p_uint8)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << (unsigned int) p_uint8->value << ">" << std::endl;
				continue;
			}
			// signed ints
			pUdaSFInt64 p_int64( std::tr1::dynamic_pointer_cast<UdaSFInt64>( ent.subfields[i] ) );
			if(p_int64)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_int64->value << ">" << std::endl;
				continue;
			}
			pUdaSFInt32 p_int32( std::tr1::dynamic_pointer_cast<UdaSFInt32>( ent.subfields[i] ) );
			if(p_int32)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_int32->value << ">" << std::endl;
				continue;
			}
			pUdaSFInt16 p_int16( std::tr1::dynamic_pointer_cast<UdaSFInt16>( ent.subfields[i] ) );
			if(p_int16)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_int16->value << ">" << std::endl;
				continue;
			}
			pUdaSFInt8 p_int8( std::tr1::dynamic_pointer_cast<UdaSFInt8>( ent.subfields[i] ) );
			if(p_int8)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << (int) p_int8->value << ">" << std::endl;
				continue;
			}
			// float
			pUdaSFFloat p_float( std::tr1::dynamic_pointer_cast<UdaSFFloat>( ent.subfields[i] ) );
			if(p_float)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_float->value << ">" << std::endl;
				continue;
			}
			// double
			pUdaSFDouble p_double( std::tr1::dynamic_pointer_cast<UdaSFDouble>( ent.subfields[i] ) );
			if(p_double)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_double->value << ">" << std::endl;
				continue;
			}
			// bytes
			pUdaSFBytes p_bytes( std::tr1::dynamic_pointer_cast<UdaSFBytes>( ent.subfields[i] ) );
			if(p_bytes)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << make_printable_hex(p_bytes->value) << ">" << std::endl;
				continue;
			}
			// string
			pUdaSFString p_string( std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[i] ) );
			if(p_string)
			{
				ss << std::string( spaces + 4, ' ' ) << "<value:" << p_string->value << ">" << std::endl;
				continue;
			}

		}

		return ss.str();
	}

}  // hydroffice namespace