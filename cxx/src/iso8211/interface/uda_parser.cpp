/// \file uda_parser.cpp
/// \brief HydrOffice ISO 8211 UDA parset
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/uda_parser.h"
#include "iso8211/data/ddr.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/uda.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/data/structs.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void UdaParser::set_blob( std::string* blob, long long offset, long long size )
	{
		// some sanity checks
		if(( blob == NULL ) || ( offset < 24 ))
		{
			throw std::runtime_error( "passed invalid argument to set the blob for DDA" );
		}
		if(blob->at(size_t(offset + size - 1) ) != IsoDicts::get_Tokens( "F_T" ))  // check for F_T
		{
			std::stringstream ss;
			ss << "last byte in directory is not a FIELD_TERM: " << offset;
			throw std::runtime_error( ss.str() );
		}

		this->pb = blob;
		this->_size = size;
		this->_offset = offset;

		//print_blob_python_raw( *this->pb, this->_offset, this->_size );
		//print_blob_cpp_raw( *this->pb, this->_offset, this->_size );
		//print_blob_hex( *this->pb, this->_offset, this->_size );
		//print_blob_ascii( *this->pb, this->_offset, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the record
	std::string UdaParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(size_t(this->_offset), size_t(this->_size) );
	}

	void UdaParser::parse()
	{
		// some sanity checks
		if(this->_puda == NULL)
		{
			throw std::runtime_error( "missing pointer for UDA" );
		}
		if( this->pb == NULL)
		{
			throw std::runtime_error( "missing blob pointer for DDA" );
		}
		if(this->_pldr == NULL)
		{
			throw std::runtime_error( "missing leader pointer for DDA" );
		}
		if(this->_pdir == NULL)
		{
			throw std::runtime_error( "missing directory pointer for DDA" );
		}

		this->_puda->entries.clear();
		long long offset = 0;
		long long ent_end = 0;

		for(int i = 0; i < int(this->_pdir->entries.size()); i++)
		{
			UdaEntry ent;
			// tag
			ent.tag = this->_pdir->entries[i].tag;
			// std::cout << "tag: " << ent.tag << std::endl;

			// file offset
			offset = this->blob_offset() + this->_pdir->entries[i].pos;

			// sanity check
			ent_end = offset + this->_pdir->entries[i].length - 1;
			std::string end_byte = this->pb->substr(size_t(ent_end), 1 );
			if(end_byte[0] != IsoDicts::get_Tokens( "F_T" ))
			{
				std::stringstream ss;
				ss << "the tag " << ent.tag << " entry does not end with a FIELD_TERM";
				throw std::runtime_error( ss.str() );
			}
		
			// retrieve tag nr for special fields
			int tag_nr;
			if(interpretable_chars_as_int( ent.tag, 0, ent.tag.size() ))  // check if interpreatable as integer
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
			this->_parse_default( ent, offset, this->_pdir->entries[i].length );
			
			// store the just populated entry
			this->_puda->entries.push_back( ent );
		}
		// std::cout << std::endl;

		this->_puda->validate();
	}

	void UdaParser::_parse_default( UdaEntry& ent, long long& offset, long long& length )
	{
		std::string field_bytes = this->pb->substr(size_t(offset), size_t(length) );
		// debug
		//std::cout << "\nTAG: " << ent.tag << std::endl;
		//print_blob_ascii( field_bytes, 0, field_bytes.size() );

		// sanity check: empty byte blob
		if(field_bytes.size() == 0)
		{
			std::stringstream ss;
			ss << "the tag " << ent.tag << " has 0-byte content";
			throw std::runtime_error( ss.str() );
		}
		// drop the F_T
		field_bytes = field_bytes.substr( 0, field_bytes.size() - 1);
		//print_blob_ascii( field_bytes, 0, field_bytes.size() );
		//print_blob_hex( field_bytes, 0, field_bytes.size() );

		// resolving info coming from DDR -> DdrEntry
		DdaEntry dda_ent;
		bool dda_ent_found = false;
		for(int i = 0; i < int(this->_pddr->dda.entries.size()); i++)
		{
			if(this->_pddr->dda.entries[i].tag == ent.tag)
			{
				dda_ent = this->_pddr->dda.entries[i];
				dda_ent_found = true;
				break;
			}
		}
		if(!dda_ent_found)
		{
			std::stringstream ss;
			ss << "unable to retrieve DDA infor for tag " << ent.tag;
			throw std::runtime_error( ss.str() );
		}

		// set name and encoding
		ent.name = dda_ent.name;
		ent.encoding = dda_ent.fc.encoding();

		// check if labelled
		bool labelled = ( dda_ent.labels.flat.size() > 0 ) && ( dda_ent.labels.flat.size() == dda_ent.format.elements.size() );
		if(labelled)
		{
			ent.labels = dda_ent.labels.flat;
		}
		// std::cout << "labelled: " << ( labelled ? "yes" : "no" ) << std::endl;

		// read subfields
		std::size_t pos = 0;
		int repetitions = 0;
		while(pos < field_bytes.size())  // loop required for possible repeating subfields group
		{
			for(int i = 0; i < int(dda_ent.format.elements.size()); i++)
			{
				// store the declared element size
				int size = dda_ent.format.elements[i].size;

				// -> character
				if(dda_ent.format.elements[i].type == 'A')
				{
					if(size < 0)  // variable length -> read until U_T
					{
						std::string a_bytes = field_bytes.substr(pos);
						// std::cout << "A size: " << size  << " -> " << make_printable(a_bytes) << std::endl;

						pUdaSFString p_sf( new UdaSFString() );
						// std::cout << "A: " << read_to_ut( a_bytes, 0 ) << std::endl;
						p_sf->value = read_to_ut( a_bytes, 0 );
						ent.subfields.push_back( p_sf );
						size = static_cast<int>( p_sf->value.size() ) + 1;  // +1 for U_T

						// std::cout << "A size: " << size << std::endl;
					}
					else
					{
						pUdaSFString p_sf( new UdaSFString() );
						p_sf->value = field_bytes.substr( pos, size );
						ent.subfields.push_back( p_sf );
					}
					pos += size;
				}
				// -> binary bitstring
				else if(dda_ent.format.elements[i].type == 'T')
				{
					pUdaSFBytes p_sf( new UdaSFBytes() );
					p_sf->value = field_bytes.substr( pos, size );
					ent.subfields.push_back( p_sf );
					pos += size;
				}
				// -> binary big endian
				else if(dda_ent.format.elements[i].type == 'B')
				{
					if(dda_ent.format.elements[i].bin_type == 1) // "Integer, unsigned"
					{
						if(dda_ent.format.elements[i].size == 1)
						{
							pUdaSFUInt8 p_sf( new UdaSFUInt8() );
							p_sf->value = cast_bytes_to_uint8( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 2)
						{
							pUdaSFUInt16 p_sf( new UdaSFUInt16() );
							p_sf->value = cast_bytes_to_uint16( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 4)
						{
							pUdaSFUInt32 p_sf( new UdaSFUInt32() );
							p_sf->value = cast_bytes_to_uint32( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
					}
					else if(dda_ent.format.elements[i].bin_type == 2) // "Integer, signed"
					{
						if(dda_ent.format.elements[i].size == 1)
						{
							pUdaSFInt8 p_sf( new UdaSFInt8() );
							// std::cout << make_printable( field_bytes.substr( pos, size ) ) << std::endl;
							p_sf->value = cast_bytes_to_int8( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 2)
						{
							pUdaSFInt16 p_sf( new UdaSFInt16() );
							p_sf->value = cast_bytes_to_int16( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 4)
						{
							pUdaSFInt32 p_sf( new UdaSFInt32() );
							p_sf->value = cast_bytes_to_int32( field_bytes.substr( pos, size ), false );
							ent.subfields.push_back( p_sf );
						}
					}
					pos += size;
				}
				// -> binary little endian
				else if(dda_ent.format.elements[i].type == 'b')
				{
					if(dda_ent.format.elements[i].bin_type == 1) // "Integer, unsigned"
					{
						if(dda_ent.format.elements[i].size == 1)
						{
							pUdaSFUInt8 p_sf( new UdaSFUInt8() );
							p_sf->value = cast_bytes_to_uint8( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 2)
						{
							pUdaSFUInt16 p_sf( new UdaSFUInt16() );
							p_sf->value = cast_bytes_to_uint16( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 4)
						{
							pUdaSFUInt32 p_sf( new UdaSFUInt32() );
							p_sf->value = cast_bytes_to_uint32( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
					}
					else if(dda_ent.format.elements[i].bin_type == 2) // "Integer, signed"
					{
						if(dda_ent.format.elements[i].size == 1)
						{
							pUdaSFInt8 p_sf( new UdaSFInt8() );
							p_sf->value = cast_bytes_to_int8( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 2)
						{
							pUdaSFInt16 p_sf( new UdaSFInt16() );
							p_sf->value = cast_bytes_to_int16( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
						else if(dda_ent.format.elements[i].size == 4)
						{
							pUdaSFInt32 p_sf( new UdaSFInt32() );
							p_sf->value = cast_bytes_to_int32( field_bytes.substr( pos, size ), true );
							ent.subfields.push_back( p_sf );
						}
					}
					pos += size;
				}
				// -> explicit point
				else if(dda_ent.format.elements[i].type == 'R')
				{
					if(size < 0)
					{
						throw std::runtime_error( "variable-lengh real not implemented" );
					}
					else
					{
						pUdaSFDouble p_sf( new UdaSFDouble() );
						p_sf->value = interpret_chars_as_double( field_bytes.substr( pos, size ), 0, size );
						ent.subfields.push_back( p_sf );
						pos += size;
					}
				}
				else
				{
					std::cout << "WARNING: unimplemented type " << dda_ent.format.elements[i].type << std::endl;
					pos += size;
				}

				//std::cout << "pos: " << pos << std::endl;
			}
			repetitions++;
		}
		ent.repetitions = repetitions;
	}

}  // hydroffice namespace