/// \file uda_dumper.cpp
/// \brief HydrOffice ISO 8211 UDA dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/uda_dumper.h"
#include "iso8211/data/ddr.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/uda.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	std::vector<std::string> UdaDumper::operator()( const Ddr& ddr, const Leader& ldr, const Directory& dir, const Uda& uda )
	{
		std::vector<std::string> output;
		
		long long pos = 0;
		for(int i = 0; i < int(uda.entries.size()); i++)
		{
			std::stringstream ss;
			const UdaEntry& ent = uda.entries[i];

			// retrieve tag nr for special fields
			int tag_nr;
			if(interpretable_chars_as_int( ent.tag, 0, ent.tag.size() ))  // chaeck if interpreatable as integer
			{
				tag_nr = interpret_chars_as_int( ent.tag, 0, ent.tag.size() );
			}
			else  // not a special tag
			{
				tag_nr = -1;
			}

			// switch by kind of field
			if(tag_nr == 0)
			{
				throw std::runtime_error( "special field 0..0 in UDA is invalid" );
			}
			else
			{
				this->_dump_default( ddr, ent, pos, ss );
			}

			// end of record
			ss << std::setw( 1 ) << IsoDicts::get_Tokens( "F_T" );
			pos += 1;

			output.push_back( ss.str() );
		}

		// std::cout << ss.tellp() << std::endl;
		return output;
	}

	void UdaDumper::_dump_default( const Ddr& ddr, const UdaEntry& ent, long long& pos, std::stringstream& ss )
	{
		// resolving info coming from DDR -> DdrEntry
		DdaEntry dda_ent;
		bool dda_ent_found = false;
		for(int i = 0; i < int(ddr.dda.entries.size()); i++)
		{
			if(ddr.dda.entries[i].tag == ent.tag)
			{
				dda_ent = ddr.dda.entries[i];
				dda_ent_found = true;
				break;
			}
		}
		if(!dda_ent_found)
		{
			std::stringstream ss;
			ss << "unable to retrieve DDA info for tag " << ent.tag;
			throw std::runtime_error( ss.str() );
		}

		// for each repetition
		for(int i = 0; i < ent.repetitions; i++)
		{
			// for each formatted element
			for(int j = 0; j < int(dda_ent.format.elements.size()); j++)
			{
				// store the declared element size
				int size = dda_ent.format.elements[j].size;

				// switch among types:
				// -> character
				if(dda_ent.format.elements[j].type == 'A')
				{
					pUdaSFString p_string( std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
					if(!p_string)
					{
						throw std::runtime_error( "unable to cast UDA subfield to string" );
					}

					if(size < 0)  // variable length -> read until U_T
					{
						ss << p_string->value << IsoDicts::get_Tokens( "U_T" );
						pos += p_string->value.size() + 1;  // +1 for U_T
					}
					else
					{
						ss << p_string->value;
						pos += size;
					}
				}
				// -> binary little endian
				else if(dda_ent.format.elements[j].type == 'b')
				{
					if(dda_ent.format.elements[j].bin_type == 1) // "Integer, unsigned"
					{
						if(dda_ent.format.elements[j].size == 1)
						{
							pUdaSFUInt8 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint8_t" );
							}
							ss << cast_uint8_to_bytes(p_sf->value, true);
						}
						else if(dda_ent.format.elements[j].size == 2)
						{
							pUdaSFUInt16 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint16_t" );
							}
							ss << cast_uint16_to_bytes( p_sf->value, true );
						}
						else if(dda_ent.format.elements[j].size == 4)
						{
							pUdaSFUInt32 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint32_t" );
							}
							ss << cast_uint32_to_bytes( p_sf->value, true );
						}
					}
					else if(dda_ent.format.elements[j].bin_type == 2) // "Integer, signed"
					{
						if(dda_ent.format.elements[j].size == 1)
						{
							pUdaSFInt8 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt8>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int8_t" );
							}
							ss << cast_int8_to_bytes( p_sf->value, true );
						}
						else if(dda_ent.format.elements[j].size == 2)
						{
							pUdaSFInt16 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt16>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int16_t" );
							}
							ss << cast_int16_to_bytes( p_sf->value, true );
						}
						else if(dda_ent.format.elements[j].size == 4)
						{
							pUdaSFInt32 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt32>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int32_t" );
							}
							ss << cast_int32_to_bytes( p_sf->value, true );
						}
					}
					pos += size;
				}
				// -> binary big endian
				else if(dda_ent.format.elements[j].type == 'B')
				{
					if(dda_ent.format.elements[j].bin_type == 1) // "Integer, unsigned"
					{
						if(dda_ent.format.elements[j].size == 1)
						{
							pUdaSFUInt8 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint8_t" );
							}
							ss << cast_uint8_to_bytes( p_sf->value, false );
						}
						else if(dda_ent.format.elements[j].size == 2)
						{
							pUdaSFUInt16 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint16_t" );
							}
							ss << cast_uint16_to_bytes( p_sf->value, false );
						}
						else if(dda_ent.format.elements[j].size == 4)
						{
							pUdaSFUInt32 p_sf( std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to uint32_t" );
							}
							ss << cast_uint32_to_bytes( p_sf->value, false );
						}
					}
					else if(dda_ent.format.elements[j].bin_type == 2) // "Integer, signed"
					{
						if(dda_ent.format.elements[j].size == 1)
						{
							pUdaSFInt8 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt8>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int8_t" );
							}
							ss << cast_int8_to_bytes( p_sf->value, false );
						}
						else if(dda_ent.format.elements[j].size == 2)
						{
							pUdaSFInt16 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt16>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int16_t" );
							}
							ss << cast_int16_to_bytes( p_sf->value, false );
						}
						else if(dda_ent.format.elements[j].size == 4)
						{
							pUdaSFInt32 p_sf( std::tr1::dynamic_pointer_cast<UdaSFInt32>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
							if(!p_sf)
							{
								throw std::runtime_error( "unable to cast UDA subfield to int32_t" );
							}
							ss << cast_int32_to_bytes( p_sf->value, false );
						}
					}
					pos += size;
				}
				// -> binary bitstring
				else if(dda_ent.format.elements[j].type == 'T')
				{
					pUdaSFBytes p_sf( std::tr1::dynamic_pointer_cast<UdaSFBytes>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
					if(!p_sf)
					{
						throw std::runtime_error( "unable to cast UDA subfield to bytes" );
					}
					ss << p_sf->value;
					pos += size;
				}
				// -> explicit point
				else if(dda_ent.format.elements[j].type == 'R')
				{
					pUdaSFDouble p_sf( std::tr1::dynamic_pointer_cast<UdaSFDouble>( ent.subfields[j + i*dda_ent.format.elements.size()] ) );
					if(!p_sf)
					{
						throw std::runtime_error( "unable to cast UDA subfield to double" );
					}
					if(size < 0)  // variable length -> read until U_T
					{
						throw std::runtime_error( "variable-lengh real not implemented" );
					}
					else
					{
						ss << std::setfill( '0' ) << std::setw( size ) << p_sf->value << std::setfill( ' ' );
						pos += size;
					}
				}
				else
				{
					std::cout << "WARNING: unimplemented type " << dda_ent.format.elements[i].type << std::endl;
					pos += size;
				}
			}
		}
	}

}  // hydroffice namespace