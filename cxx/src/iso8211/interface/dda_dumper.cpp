/// \file dda_dumper.cpp
/// \brief HydrOffice ISO 8211 DDA dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/dda_dumper.h"
#include "iso8211/data/dda.h"

#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"

#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	// A DDA contains 1 and only 1 "Data Descriptive Field" [DdaEntry] for each
	// data Field Tag that may be used in the Data Records: 5.3.1
	// A data field, described in the DDR, may have zero or more instances
	// in a DR field area: 5.3.2
	std::vector<std::string> DdaDumper::operator()( const Leader& ldr, const Directory& dir, const Dda& dda )
	{
		std::vector<std::string> output;

		int tag_sz = ldr.field_tag_sz;
		for(int i = 0; i < int(dda.entries.size()); i++)
		{
			long long pos = 0;
			std::stringstream ss;
			ss << std::setfill( '0' );

			const DdaEntry& ent = dda.entries[i];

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

			// special field 0..0
			if(tag_nr == 0)
			{
				this->_dump_fc( ldr, ent, pos, ss );

				ss << std::setw( 1 ) << IsoDicts::get_Tokens( "U_T" );
				pos += 1;

				for(int j = 0; j < int(ent.tag_pairs.size()); j++)
				{
					const std::pair<std::string, std::string>& pair = ent.tag_pairs[j];
					// - data type
					ss << std::setw( tag_sz ) << pair.first << pair.second;
					pos += 2 * tag_sz;
					if(pos != ss.tellp())
					{
						throw std::runtime_error( "invalid dda size at 0...0 tag pairs: " + ss.str() );
					}
				}

				ss << std::setw( 1 ) << IsoDicts::get_Tokens( "F_T" );
				pos += 1;
			}
			else
			{
				this->_dump_fc( ldr, ent, pos, ss );

				// - name
				ss << ent.name;
				pos += ent.name.size();
				if(pos != ss.tellp())
				{
					throw std::runtime_error( "invalid dda size at DDA entry name: " + ss.str() );
				}

				if(ldr.level == '1')
				{
					// At level 1, the data field name represents the end of the data description, so FIELD_TERM
					ss << std::setw( 1 ) << IsoDicts::get_Tokens( "F_T" );
					pos += 1;
					continue;
				}

				// 6.4.1, para 1: "Missing elements of the data description shall be represented by adjacent delimiters
				// and a terminal string of adjacent delimiters shall NOT be replaced by the field delimiter."
				ss << std::setw( 1 ) << IsoDicts::get_Tokens( "U_T" );
				pos += 1;

				// - tag pairs
				std::size_t conc_nr = ent.labels.concatenated.size();
				for(int ii = 0; ii < int(conc_nr); ii++)
				{
					if(ii > 0)
					{
						ss << std::setw( 2 ) << "\\\\";  // concatenation token
						pos += 2;
					}

					pDdaEntryLabelsTableDesc p_tab( std::tr1::dynamic_pointer_cast<DdaEntryLabelsTableDesc>( ent.labels.concatenated[ii] ) );
					if(p_tab)
					{
						ss << std::setw( 1 ) << "*";  // repetition token
						pos += 1;
						for(int jj = 0; jj < int(p_tab->headers.size()); jj++)
						{
							if(jj > 0)
							{
								ss << "!";
								pos += 1;
							}
							ss << std::setw( tag_sz ) << p_tab->headers[jj];
							pos += tag_sz;
						}
						continue;
					}
					pDdaEntryLabelsVectorDesc p_vec( std::tr1::dynamic_pointer_cast<DdaEntryLabelsVectorDesc>( ent.labels.concatenated[ii] ) );
					if(p_vec)
					{
						for(int jj = 0; jj < int(p_vec->subfields.size()); jj++)
						{
							if(jj > 0)
							{
								ss << "!";
								pos += 1;
							}
							ss << std::setw( tag_sz ) << p_vec->subfields[jj];
							pos += tag_sz;
						}
						continue;
					}
					pDdaEntryLabelsNumericDesc p_num( std::tr1::dynamic_pointer_cast<DdaEntryLabelsNumericDesc>( ent.labels.concatenated[ii] ) );
					if(p_num)
					{
						// dims
						std::stringstream ss_dims;
						ss_dims << p_num->dimensions;
						std::size_t dims_sz = size_t(ss_dims.tellp());
						ss << ss_dims.str();
						pos += dims_sz;

						// the extents
						for(int jj = 0; jj < int(p_num->extents.size()); jj++)
						{
							std::stringstream ss_ext;
							ss_ext << p_num->extents[jj];
							std::size_t ext_sz = size_t(ss_ext.tellp());
							ss << "," << ss_ext.str();
							pos += ext_sz + 1;
						}
						continue;
					}
					pDdaEntryLabelsCartesianDesc p_cart( std::tr1::dynamic_pointer_cast<DdaEntryLabelsCartesianDesc>( ent.labels.concatenated[i] ) );
					if(p_cart)
					{
						for(int jj = 0; jj < int(p_cart->vectors.size()); jj++)
						{
							if(jj > 0)
							{
								ss << std::setw( 1 ) << "*";  // repetition token
								pos += 1;
							}

							for(int zz = 0; zz < int(p_cart->vectors[jj].size()); zz++)  // a single cartesian vector
							{
								if(zz > 0)
								{
									ss << "!";
									pos += 1;
								}
								ss << std::setw( tag_sz ) << p_cart->vectors[jj][zz];
								pos += tag_sz;
							}
						}
						continue;
					}

				}


				ss << std::setw( 1 ) << IsoDicts::get_Tokens( "U_T" );
				pos += 1;

				// - format
				std::size_t ent_nr = ent.format.elements.size();
				if(ent_nr > 0)  // opening parenthesis
				{
					ss << std::setw( 1 ) << "(";
					pos += 1;
				}
				for(int ii = 0; ii < int(ent_nr); ii++)
				{
					if(ii > 0)
					{
						ss << std::setw( 1 ) << ",";
						pos += 1;
					}

					int repetitions = 1;
					const DdaEntryFormatElement& cur_el = ent.format.elements[ii];

					// evaluate repetitions
					for(int jj = ii; jj < int(ent_nr); jj++)
					{
						if(jj == ii)  // skip the first comparison (itself)
						{
							continue;
						}
						if(cur_el == ent.format.elements[jj])
						{
							repetitions++;
						}
						else
						{
							break;
						}
					}
					if(repetitions > 1)
					{
						std::stringstream ss_rep;
						ss_rep << repetitions;
						std::size_t rep_sz = size_t(ss_rep.tellp());
						ss << ss_rep.str();
						pos += rep_sz;
						ii += repetitions - 1;
					}

					// type
					switch(cur_el.type)
					{
					case 'A': // "A"
						ss << std::setw( 1 ) << "A";
						break;
					case 'I': // "I"
						ss << std::setw( 1 ) << "I";
						break;
					case 'R': // "R"
						ss << std::setw( 1 ) << "R";
						break;
					case 'S': // "S"
						ss << std::setw( 1 ) << "S";
						break;
					case 'C': // "C"
						ss << std::setw( 1 ) << "C";
						break;
					case 'T': // "BS"
						ss << std::setw( 1 ) << "B";
						break;
					case 'X': // "X"
						ss << std::setw( 1 ) << "X";
						break;
					case 'B': // "B"
						ss << std::setw( 1 ) << "B";
						break;
					case 'b': // "b"
						ss << std::setw( 1 ) << "b";
						break;
					default:
						throw std::runtime_error( "unknown data type" );
					}
					pos += 1;

					// size
					switch(cur_el.type)
					{
					case 'A': // "A"
					case 'I': // "I"
					case 'R': // "R"
					case 'S': // "S"
					case 'C': // "C"
					case 'T': // "BS"
					case 'X': // "X"
						if(!cur_el.delimiter.empty())
						{
							ss << "(" << cur_el.delimiter << ")";
							pos += cur_el.delimiter.size() + 2;  // +2 for the parentheses
						}
						else if(cur_el.size > 0)
						{
							std::stringstream ss_size;
							if(cur_el.type == 'T') // BS
							{
								ss_size << ( cur_el.size * 8 );  // size in bits
							}
							else
							{
								ss_size << cur_el.size;
							}
							std::size_t size_sz = size_t(ss_size.tellp());
							ss << "(" << ss_size.str() << ")";
							pos += size_sz + 2;  // +2 for the parentheses
						}
						break;
					case 'B': // "B"
					case 'b': // "b"
						ss << std::setw( 1 ) << cur_el.bin_type;  // type
						ss << std::setw( 1 ) << cur_el.size;  // width
						pos += 2;
						break;
					default:
						throw std::runtime_error( "unknown data type" );
					}

				}
				if(ent_nr > 0)  // closing parenthesis
				{
					ss << std::setw( 1 ) << ")";
					pos += 1;
				}
				if(pos != ss.tellp())
				{
					throw std::runtime_error( "invalid dda size at DDA format: " + ss.str() );
				}

				// end of record
				ss << std::setw( 1 ) << IsoDicts::get_Tokens( "F_T" );
				pos += 1;
			}

			output.push_back( ss.str() );
		}

		// std::cout << ss.tellp() << std::endl;
		return output;
	}

	void DdaDumper::_dump_fc( const Leader& ldr, const DdaEntry& ent, long long& pos, std::stringstream& ss )
	{
		if(ldr.level == '1')  // at level 1, there is just an optional truncated escape sequence: 6.3
		{
			// trunc_esc_seq
			ss << ent.fc.trunc_esc_seq;
			pos += ent.fc.trunc_esc_seq.size();
			return;
		}

		// level 2 and 3
		// - data structure
		ss << std::setw( 1 ) << ent.fc.data_structure;
		pos += 1;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC data structure: " + ss.str() );
		}

		// - data type
		ss << std::setw( 1 ) << ent.fc.data_type;
		pos += 1;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC data type: " + ss.str() );
		}

		// - auxcontrols
		ss << std::setw( 2 ) << ent.fc.aux_controls;
		pos += 2;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC aux controls: " + ss.str() );
		}

		// - printable F_T
		ss << std::setw( 1 ) << ent.fc.printable_ft;
		pos += 1;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC printable F_T: " + ss.str() );
		}

		// - printable U_T
		ss << std::setw( 1 ) << ent.fc.printable_ut;
		pos += 1;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC printable U_T: " + ss.str() );
		}

		// - truncated escape sequence
		ss << std::setw( 3 ) << ent.fc.trunc_esc_seq;
		pos += 3;
		if(pos != ss.tellp())
		{
			throw std::runtime_error( "invalid dda size at FC truncated escape sequence: " + ss.str() );
		}

	}

}  // hyo namespace