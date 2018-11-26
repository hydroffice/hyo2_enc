/// \file dda_parser.cpp
/// \brief HydrOffice ISO 8211 DDA parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/dda_parser.h"
#include "iso8211/data/dda.h"

#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"

#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	void DdaParser::set_blob( std::string* blob, long long offset, long long size )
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

		//print_blob_python_raw( *this->_pb, this->_offset, this->_size );
		//print_blob_cpp_raw( *this->_pb, this->_offset, this->_size );
		//print_blob_hex( *this->_pb, this->_offset, this->_size );
		//print_blob_ascii( *this->_pb, this->_offset, this->_size );
	}

	// This function make a copy of the byte blob selected as part of the record
	std::string DdaParser::blob()
	{
		if(this->pb == NULL)
		{
			std::string empty;
			return empty;
		}

		return this->pb->substr(size_t(this->_offset), size_t(this->_size) );
	}

	// A DDA contains 1 and only 1 "Data Descriptive Field" [DdaEntry] for each
	// data Field Tag that may be used in the Data Records: 5.3.1
	// A data field, described in the DDR, may have zero or more instances
	// in a DR field area: 5.3.2
	void DdaParser::parse()
	{
		// some sanity checks
		if(this->_pdda == NULL)
		{
			throw std::runtime_error( "missing pointer for DDA" );
		}
		// some sanity checks
		if(this->pb == NULL)
		{
			throw std::runtime_error( "missing blob pointer for DDA" );
		}
		if(this->pldr == NULL)
		{
			throw std::runtime_error( "missing leader pointer for DDA" );
		}
		if(this->pdir == NULL)
		{
			throw std::runtime_error( "missing directory pointer for DDA" );
		}

		this->_pdda->entries.clear();
		long long offset = 0;
		long long ent_end = 0;
		for(int i = 0; i < int(this->pdir->entries.size()); i++)
		{
			DdaEntry ent;
			// tag
			ent.tag = this->pdir->entries[i].tag;
			// file offset
			offset = this->blob_offset() + this->pdir->entries[i].pos;

			// sanity check
			ent_end = offset + this->pdir->entries[i].length - 1;
			std::string end_byte = this->pb->substr(size_t(ent_end), 1 );
			if(end_byte[0] != IsoDicts::get_Tokens( "F_T" ))
			{
				std::stringstream ss;
				ss << "the tag " << ent.tag << " entry does not end with a FIELD_TERM";
				throw std::runtime_error( ss.str() );
			}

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
				this->_parse_0000( ent, offset, this->pdir->entries[i].length );
			}
			else
			{
				this->_parse_default( ent, offset, this->pdir->entries[i].length );
			}

			// store the just populated entry
			this->_pdda->entries.push_back( ent );
		}

		this->_pdda->validate();
	}

	// The file control field shall be present only in the DDR: 6.2.1
	void DdaParser::_parse_0000( DdaEntry& ent, long long& offset, long long& length )
	{
		// sanity check: the 0..0 field control is always: "0000;&<SPACE><SPACE><SPACE>"
		std::string fc0000_bytes = this->pb->substr(size_t(offset), size_t(this->pldr->field_control_len) );
		if(fc0000_bytes.compare( "0000;&   " ) != 0)
		{
			throw std::runtime_error( "invalid field control for 0..0" );
		}

		// field control
		this->_parse_fc( ent, offset, this->pldr->field_control_len );
		// name
		ent.name = "File control field";  // there is not field name
		// ext file title
		long long eft_offset = offset + this->pldr->field_control_len;
		ent.external_file_title = read_to_ut( *this->pb, eft_offset );

		if(this->pldr->level != '3')  // the tag pairs are only at level 3: 6.2.1
			return;

		// tag pairs
		long long tp_offset = eft_offset + ent.external_file_title.size() + 1;   // +1 for the U_T
		std::string tag_pairs = read_to_ft( *this->pb, tp_offset );
		int tag_len = this->pldr->field_tag_sz;
		if(( tag_pairs.size() % ( 2 * tag_len ) ) != 0)
		{
			throw std::runtime_error( "invalid tag pairs size: " + tag_pairs );
		}
		std::size_t tag_offset = 0;
		while(tag_offset < tag_pairs.size())
		{
			std::pair<std::string, std::string> tp( tag_pairs.substr( tag_offset, 4 ), tag_pairs.substr( tag_offset + 4, 4 ) );
			ent.tag_pairs.push_back( tp );
			tag_offset += 2 * tag_len;
		}

	}

	void DdaParser::_parse_default( DdaEntry& ent, long long& offset, long long& length )
	{
		// field control
		this->_parse_fc( ent, offset, this->pldr->field_control_len );
		// name
		long long name_offset = offset + this->pldr->field_control_len;
		this->_parse_name( ent, name_offset );
		// labels
		//this->_init_labels( ent );
		long long labels_offset = name_offset + ent.name.size() + 1;   // +1 for the U_T
		long long labels_size = this->_parse_labels( ent, labels_offset );
		// format
		long long format_offset = labels_offset + labels_size + 1;   // +1 for the U_T
		this->_parse_format( ent, format_offset );
	}

	void DdaParser::_parse_fc( DdaEntry& ent, long long& offset, int& length )
	{
		// std::cout << make_printable(this->_pb->substr( offset, length )) << std::endl;

		if(this->pldr->level == '1')  // at level 1, there is just an optional truncated escape sequence: 6.3
		{
			if(length > 0)
			{
				ent.fc.trunc_esc_seq = this->pb->substr(size_t(offset), size_t(length) );
			}
			ent.fc.data_structure = 0;  // all fields are elementary
			ent.fc.data_type = 'A';  // all fields are character type (string)

			return;
		}

		// level 2 and 3
		// - data structure
		std::string ds_byte = this->pb->substr(size_t(offset), 1 );
		if(ds_byte[0] == ' ')  // for DIGEST( USRP and ASRP ) and ADRG
		{
			ent.fc.data_structure = 0;  // elementary
		}
		else
		{
			ent.fc.data_structure = interpret_chars_as_int( *this->pb, offset, 1 );
		}
		// - data type
		std::string dt_byte = this->pb->substr(size_t(offset + 1), 1 );
		if(dt_byte[0] == ' ')  // for DIGEST( USRP and ASRP ) and ADRG
		{
			ent.fc.data_type = 'A';  // character
		}
		else
		{
			ent.fc.data_type = interpret_chars_as_int( *this->pb, offset + 1, 1 );
		}
		// - auxiliary controls
		ent.fc.aux_controls = this->pb->substr(size_t(offset + 2), 2 );
		//   checks
		if(ent.fc.aux_controls.compare( "00" ) != 0)
		{
			if(ent.fc.data_type == 5)  // binary bitstring
			{
				throw std::runtime_error( "binary bitstring must have \"00\" aux controls" );
			}
			else  // Check against 6.4.3.3 h) table 3
			{
				char what = ent.fc.aux_controls[0];
				char width = ent.fc.aux_controls[1];

				if(( ( what == '1' ) || ( what == '2' ) ) && ( ( width != '1' ) && ( width != '2' ) && ( width != '3' ) && ( width != '4' ) ))
				{
					std::stringstream ss;
					ss << "aux controls " << what << " has width != 1-4:" << width;
					throw std::runtime_error( ss.str() );
				}
				else if(( ( what == '3' ) || ( what == '4' ) || ( what == '5' ) ) && ( ( width != '4' ) && ( width != '8' ) ))
				{
					std::stringstream ss;
					ss << "aux controls " << what << " has width != 4 or 8:" << width;
					throw std::runtime_error( ss.str() );
				}
			}
		}
		// - printable F_T
		ent.fc.printable_ft = this->pb->substr(size_t(offset + 4), 1 );
		// - printable U_T
		ent.fc.printable_ut = this->pb->substr(size_t(offset + 5), 1 );
		// - truncated escape sequence
		if(length > 6)
		{
			ent.fc.trunc_esc_seq = this->pb->substr(size_t(offset + 6), size_t(length - 6) );
		}
	}

	void DdaParser::_parse_name( DdaEntry& ent, long long& offset )
	{
		if(this->pldr->level == '1')
		{
			// At level 1, the data field name represents the end of the data description, so FIELD_TERM
			ent.name = read_to_ft( *this->pb, offset );
			return;
		}

		// 6.4.1, para 1: "Missing elements of the data description shall be represented by adjacent delimiters
		// and a terminal string of adjacent delimiters shall NOT be replaced by the field delimiter."
		// BUT some data( e.g., SDTS FIPS 123 library ) omits UT and they may use FT

		std::string name_ut = read_to_ut( *this->pb, offset );
		std::string name_ft = read_to_ft( *this->pb, offset );
		if(name_ft.size() > name_ut.size())  // correct case
		{
			ent.name = name_ut;
		}
		else  // fix (but complaints)
		{
			ent.name = name_ft;
			std::cout << "Warning: unusual field name termination with FIELD_TERM" << std::endl;
		}
	}

	std::size_t DdaParser::_parse_labels( DdaEntry& ent, long long& offset )
	{
		std::string labels_bytes = read_to_ut_or_ft( *this->pb, offset );
		std::size_t labels_size = labels_bytes.size();

		// std::cout << std::endl << ent.tag << " LABELS: " << labels_bytes << " sz:" << labels_size << std::endl;

		// If labels are empty, but the data are multi - dimensional,
		// then we have variable array dimensions( data have values indicating array dimension and extents
		if(labels_size == 0)
		{
			// However, if we NEED labels, this is an error
			if(ent.fc.data_structure == 3)  // Concatenated: 6.4.1 table 2
			{
				throw std::runtime_error( "unable to read labels for a concatenated data structure" );
			}
			return labels_size;
		}

		// a concatenated comprises 2 or more cartesians concatenated by "\\": 6.4.3.2.5 NOTE 20
		std::vector<std::string> concatenated_list = split_string( labels_bytes, "\\\\" );
		if(( concatenated_list.size() > 1 ) && ( ent.fc.data_structure != 3 ))
		{
			throw std::runtime_error( "[6.4.3.2.5] the data structure code on a filed containing concatenated"
				"structures must be 3: " + ent.fc.data_structure );
		}
		for(int i = 0; i < int(concatenated_list.size()); i++)
		{
			// std::cout << i << " CONC: " << concatenated_list[i] << std::endl;

			// try to parse as numeric descriptor
			if(this->_parse_as_numeric_descriptor( ent, concatenated_list[i] ))
			{
				continue;
			}

			// try to identify the kind of descriptor
			std::vector<std::string> cartesian_list = split_string( concatenated_list[i], "*" );
			// std::cout << i << " CART LIST: " << cartesian_list.size() << std::endl;
			if(cartesian_list.size() == 1)  // vector
			{
				pDdaEntryLabelsVectorDesc p_desc( new DdaEntryLabelsVectorDesc() );
				p_desc->subfields = split_string( cartesian_list[0], "!" );
				ent.labels.concatenated.push_back( p_desc );
			}
			else
			{
				if(cartesian_list[0].empty())
				{
					if(cartesian_list.size() == 2)  // table
					{
						pDdaEntryLabelsTableDesc p_desc( new DdaEntryLabelsTableDesc() );
						p_desc->headers = split_string( cartesian_list[1], "!" );
						ent.labels.concatenated.push_back( p_desc );
					}
					else
					{
						throw std::runtime_error( "invalid empty cartesian" );
					}
				}
				else  // cartesian
				{
					pDdaEntryLabelsCartesianDesc p_desc( new DdaEntryLabelsCartesianDesc() );
					for(int j = 0; j < int(cartesian_list.size()); j++)
					{
						p_desc->vectors.push_back( split_string( cartesian_list[j], "!" ) );
					}
					ent.labels.concatenated.push_back( p_desc );
				}
			}
		}

		// flat labels list
		ent.labels.flat.clear();
		for(int i = 0; i < int(ent.labels.concatenated.size()); i++)
		{
			pDdaEntryLabelsTableDesc p_tab( std::tr1::dynamic_pointer_cast<DdaEntryLabelsTableDesc>( ent.labels.concatenated[i] ) );
			if(p_tab)
			{
				for(int j = 0; j < int(p_tab->headers.size()); j++)
				{
					ent.labels.flat.push_back( p_tab->headers[j] );
				}
				continue;
			}
			pDdaEntryLabelsVectorDesc p_vec( std::tr1::dynamic_pointer_cast<DdaEntryLabelsVectorDesc>( ent.labels.concatenated[i] ) );
			if(p_vec)
			{
				for(int j = 0; j < int(p_vec->subfields.size()); j++)
				{
					ent.labels.flat.push_back( p_vec->subfields[j] );
				}
				continue;
			}
			pDdaEntryLabelsNumericDesc p_num( std::tr1::dynamic_pointer_cast<DdaEntryLabelsNumericDesc>( ent.labels.concatenated[i] ) );
			if(p_num)
			{
				if(p_num->extents.size() == 1)
				{
					for(int j = 0; j < p_num->extents[0]; j++)
					{
						std::stringstream ss;
						ss << j;
						ent.labels.flat.push_back( ss.str() );
					}
				}
				else if(p_num->extents.size() == 2)
				{
					for(int j = 0; j < p_num->extents[0]; j++)
					{
						for(int ii = 0; ii < p_num->extents[1]; ii++)
						{
							std::stringstream ss;
							ss << j << ii;
							ent.labels.flat.push_back( ss.str() );
						}
					}
				}
				else if(p_num->extents.size() == 3)
				{
					for(int j = 0; j < p_num->extents[0]; j++)
					{
						for(int ii = 0; ii < p_num->extents[1]; ii++)
						{
							for(int jj = 0; jj < p_num->extents[2]; jj++)
							{
								std::stringstream ss;
								ss << j << ii << jj;
								ent.labels.flat.push_back( ss.str() );
							}
						}
					}
				}
				else
				{
					throw std::runtime_error( "not implemented numeric array of dims > 3" );
				}
				continue;
			}
			pDdaEntryLabelsCartesianDesc p_cart( std::tr1::dynamic_pointer_cast<DdaEntryLabelsCartesianDesc>( ent.labels.concatenated[i] ) );
			if(p_cart)
			{
				if(p_cart->vectors.size() == 1)
				{
					for(int j = 0; j < int(p_cart->vectors[0].size()); j++)
					{
						std::stringstream ss;
						ss << p_cart->vectors[0][j];
						ent.labels.flat.push_back( ss.str() );
					}
				}
				else if(p_cart->vectors.size() == 2)
				{
					for(int j = 0; j < int(p_cart->vectors[0].size()); j++)
					{
						for(int ii = 0; ii < int(p_cart->vectors[1].size()); ii++)
						{
							std::stringstream ss;
							ss << p_cart->vectors[0][j] << p_cart->vectors[1][ii];
							ent.labels.flat.push_back( ss.str() );
						}
					}
				}
				else if(p_cart->vectors.size() == 3)
				{
					for(int j = 0; j < int(p_cart->vectors[0].size()); j++)
					{
						for(int ii = 0; ii < int(p_cart->vectors[1].size()); ii++)
						{
							for(int jj = 0; jj < int(p_cart->vectors[2].size()); jj++)
							{
								std::stringstream ss;
								ss << p_cart->vectors[0][j] << p_cart->vectors[1][ii] << p_cart->vectors[2][jj];
								ent.labels.flat.push_back( ss.str() );
							}
						}
					}
				}
				else
				{
					throw std::runtime_error( "not implemented cartesian labels of dims > 3" );
				}
				continue;
			}
		}

		return labels_size;
	}

	// attempt to parse the passed bytes as dimensions of a fixed array
	bool DdaParser::_parse_as_numeric_descriptor( DdaEntry& ent, std::string& dims_bytes )
	{
		std::vector<std::string> numbers = split_string( dims_bytes, "," );
		for(int i = 0; i < int(numbers.size()); i++)
		{
			if(!is_integer( numbers[i] ))
			{
				// std::cout << "not integer: " << numbers[i] << std::endl;
				return false;
			}
		}

		std::tr1::shared_ptr<DdaEntryLabelsNumericDesc> el( new DdaEntryLabelsNumericDesc() );

		// order of numberic array descriptors: 6.4.4.1
		for(int i = 0; i < int(numbers.size()); i++)
		{
			if(i == 0)  // dimensions
			{
				el->dimensions = interpret_chars_as_int( numbers[0], 0, numbers[0].size() );
			}
			else
			{
				el->extents.push_back( interpret_chars_as_int( numbers[0], 0, numbers[0].size() ) );
			}
		}
		// sanity check: the declared dimensions matches with the size of the extent vector
		if(el->dimensions != el->extents.size())
		{
			return false;
		}

		// store the element
		ent.labels.concatenated.push_back( el );
		return true;
	}

	void DdaParser::_parse_format( DdaEntry& ent, long long& offset )
	{
		// create a format string and check the size
		std::string format_bytes = read_to_ft( *this->pb, offset );
		std::size_t format_size = format_bytes.size();
		// std::cout << ent.tag << " FORMAT: " << format_bytes << " sz:" << format_size << std::endl;
		if(format_size == 0)
		{
			return;
		}

		// sanity checks: the open '(' and close ')'
		if(( format_bytes[0] != '(' ) || ( format_bytes[format_bytes.size() - 1] != ')' ))
		{
			throw std::runtime_error( "missing parentheses in format: " + format_bytes );
		}
		// remove '(' and ')'
		format_bytes = format_bytes.substr( 1, format_bytes.size() - 2 );
		//std::cout << ent.tag << " FORMAT: " << format_bytes << " sz:" << format_size << std::endl;

		std::vector<std::string> entry_list = split_string( format_bytes, "," );
		// std::cout << ent.tag << " ENTRIES: " << entry_list.size() << std::endl;
		for(int i = 0; i < int(entry_list.size()); i++)
		{
			std::string el_bytes = entry_list[i];
			// std::cout << ent.tag << " ENTRY: " << el_bytes << std::endl;

			// evaluate repetitions
			int repeat = 1;
			int digit_counter = 0;
			for(int j = 0; j < int(el_bytes.size()); j++)
			{
				if(!isdigit( el_bytes[j] ))
				{
					break;
				}
				digit_counter++;
			}
			if(digit_counter != 0)
			{
				repeat = interpret_chars_as_int( el_bytes, 0, digit_counter );
			}
			//std::cout << ent.tag << " ENTRY repeat: " << repeat << std::endl;
			el_bytes = el_bytes.substr( digit_counter ); // drop the repeater chars

			// check if a group of data types
			// TODO: implement it as specified in 6.4.3.3
			// std::cout << ent.tag << " ENTRY: " << el_bytes << std::endl;
			if(( el_bytes[0] == '(' ) && ( el_bytes[el_bytes.size() - 1] == ')' ))
			{
				throw std::runtime_error( "GROUP OF DATA TYPES NOT IMPLEMENTED IN FORMAT: " + el_bytes );
			}

			// check for data type
			DdaEntryFormatElement el;
			switch(el_bytes[0])
			{
			case 'A':
				el.type = el_bytes[0];
				break;
			case 'I':
				el.type = el_bytes[0];
				break;
			case 'R':
				el.type = el_bytes[0];
				break;
			case 'S':
				el.type = el_bytes[0];
				break;
			case 'C':
				el.type = el_bytes[0];
				break;
			case 'b':
				el.type = el_bytes[0];
				break;
			case 'B':  // it can be both a binary bit string or a binary MSOF
				if(el_bytes.size() > 1)
				{
					if(isdigit( el_bytes[1] ))
					{
						el.type = el_bytes[0];  // Binary MSOF
						break;
					}
				}
				el.type = 'T'; // "BS"
				break;
			case 'X':
				el.type = el_bytes[0]; // "X"
				break;
			default:
				throw std::runtime_error( "unknown data type" );
			}
			el_bytes = el_bytes.substr( 1 );  // drop the type char
			//std::cout << ent.tag << " ENTRY: " << el_bytes << std::endl;

			// finish up reading the format with size info
			if(( el.type == 'B' ) || ( el.type == 'b' ))  // 11->"B", 12->"b"
			{
				if(el_bytes.size() < 2)
				{
					throw std::runtime_error( "invalid binary" );
				}
				el.bin_type = interpret_chars_as_int( el_bytes, 0, 1 );
				el.size = interpret_chars_as_int( el_bytes, 1, 1 );
				el_bytes = el_bytes.substr( 2 );
			}
			else
			{
				if(el_bytes.size() != 0)
				{

					// sanity checks: the open '(' and close ')'
					if(( el_bytes[0] != '(' ) || ( el_bytes[el_bytes.size() - 1] != ')' ))
					{
						throw std::runtime_error( "missing parentheses in format: " + format_bytes );
					}
					// remove '(' and ')'
					el_bytes = el_bytes.substr( 1, el_bytes.size() - 2 );

					// size
					int digit_counter = 0;
					for(int j = 0; j < int(el_bytes.size()); j++)
					{
						if(!isdigit( el_bytes[j] ))
						{
							break;
						}
						digit_counter++;
					}
					if(digit_counter != 0)
					{
						el.size = interpret_chars_as_int( el_bytes, 0, digit_counter );
						// only for byte string, we divide for 8
						// TODO: there might be cases when the bit string is not a multiple of 8
						if(el.type == 'T') // "BS"
						{
							el.size = ( el.size + 8 - 1 ) / 8;  // this ceils the result
						}
					}
					el_bytes = el_bytes.substr( digit_counter ); // drop the repeater chars

																 // delimiter
					if(el_bytes.size() > 0)
					{
						if(el.size > 0)  // we cannot have size + delimiter
						{
							throw std::runtime_error( "unuspected bytes: " + el_bytes );
						}
						el.delimiter = el_bytes;
						el_bytes = el_bytes.substr( el.delimiter.size() ); // drop the delimiter chars
					}
				}
			}
			// std::cout << ent.tag << " ENTRY: " << el_bytes << std::endl << std::endl;

			for(int j = 0; j < repeat; j++)
			{
				ent.format.elements.push_back( el );
			}
			if(el_bytes.size() > 0)
			{
				std::cout << "Warning: unread bytes in format:" << el_bytes << std::endl;
			}
		}

	}

}  // hydroffice namespace