/// \file dda.cpp
/// \brief HydrOffice ISO 8211 dda
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/data/dda.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	// Perform several sanity checks on the read data
	void Dda::validate()
	{
		this->is_valid = false;

		for(int i = 0; i < int(this->entries.size()); i++)
		{
			if(!IsoDicts::is_valid_DataStructure( entries[i].fc.data_structure ))
			{
				std::stringstream ss;
				ss << "invalid data structure in DDA: " << entries[i].fc.data_structure;
				throw std::runtime_error( ss.str() );
			}
			if(!IsoDicts::is_valid_DataType( entries[i].fc.data_type ))
			{
				std::stringstream ss;
				ss << "invalid data type in DDA: " << entries[i].fc.data_type;
				throw std::runtime_error( ss.str() );
			}
		}

		this->is_valid = true;
	}

	std::string Dda::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<DDA>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<is valid: " << ( this->is_valid ? "yes" : "no" ) << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<entries: " << this->entries.size() << ">" << std::endl;

		for(int i = 0; i < int(this->entries.size()); i++)
		{
			ss << std::endl << this->info_entry( i, spaces + 4 );
		}

		return ss.str();
	}

	std::string Dda::info_entry( int ent_nr, int spaces )
	{
		if(( ent_nr < 0 ) || ( ent_nr >= int(this->entries.size()) ))
		{
			throw std::runtime_error( "invalid entry number:" + ent_nr );
		}

		std::stringstream ss;
		ss << std::noskipws;

		DdaEntry& ent = this->entries[ent_nr];  // to reduce verbosity

		ss << std::string( spaces, ' ' ) << "<" << ent.tag << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<name: " << ent.name << ">" << std::endl;
		if(ent.external_file_title.size() > 0)
		{
			ss << std::string( spaces + 2, ' ' ) << "<external file title: " << ent.external_file_title << ">" << std::endl;
		}
		ss << std::string( spaces + 2, ' ' ) << "<field control>" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<truncated escape sequence: " << make_printable( ent.fc.trunc_esc_seq ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<data structure: " << IsoDicts::get_DataStructure( ent.fc.data_structure ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<data type: " << IsoDicts::get_DataType( ent.fc.data_type ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<aux controls: " << make_printable( ent.fc.aux_controls ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<printable F_T: " << make_printable( ent.fc.printable_ft ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<printable U_T: " << make_printable( ent.fc.printable_ut ) << ">" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<encoding*: " << IsoDicts::get_Encodings( ent.fc.trunc_esc_seq ) << ">" << std::endl;

		if(ent.tag_pairs.size() > 0)
		{
			ss << std::string( spaces + 2, ' ' ) << "<tag pairs:";
			for(int i = 0; i < int(ent.tag_pairs.size()); i++)
			{
				ss << " " << ent.tag_pairs[i].first << "-" << ent.tag_pairs[i].second;
			}
			ss << ">" << std::endl;
		}

		ss << std::string( spaces + 2, ' ' ) << "<labels [concatenated " << ent.labels.concatenated.size() << "]>" << std::endl;
		for(int i = 0; i < int(ent.labels.concatenated.size()); i++)
		{
			pDdaEntryLabelsTableDesc p_tab( std::tr1::dynamic_pointer_cast<DdaEntryLabelsTableDesc>( ent.labels.concatenated[i] ) );
			if(p_tab)
			{
				ss << std::string( spaces + 4, ' ' ) << "<table>" << std::endl;
				ss << std::string( spaces + 6, ' ' ) << "<headers:";
				for(int j = 0; j < int(p_tab->headers.size()); j++)
				{
					ss << " " << p_tab->headers[j];
				}
				ss << ">" << std::endl;
				continue;
			}
			pDdaEntryLabelsVectorDesc p_vec( std::tr1::dynamic_pointer_cast<DdaEntryLabelsVectorDesc>( ent.labels.concatenated[i] ) );
			if(p_vec)
			{
				ss << std::string( spaces + 4, ' ' ) << "<vector>" << std::endl;
				ss << std::string( spaces + 6, ' ' ) << "<subfields[" << p_vec->subfields.size() << "]:";
				for(int j = 0; j < int(p_vec->subfields.size()); j++)
				{
					ss << " " << p_vec->subfields[j];
				}
				ss << ">" << std::endl;
				continue;
			}
			pDdaEntryLabelsNumericDesc p_num( std::tr1::dynamic_pointer_cast<DdaEntryLabelsNumericDesc>( ent.labels.concatenated[i] ) );
			if(p_num)
			{
				ss << std::string( spaces + 4, ' ' ) << "<numeric>" << std::endl;
				ss << std::string( spaces + 6, ' ' ) << "<dimension: " << p_num->dimensions << ">" << std::endl;
				ss << std::string( spaces + 6, ' ' ) << "<extents:";
				for(int j = 0; j < int(p_num->extents.size()); j++)
				{
					ss << " " << p_num->extents[j];
				}
				ss << ">" << std::endl;
				continue;
			}
			pDdaEntryLabelsCartesianDesc p_cart( std::tr1::dynamic_pointer_cast<DdaEntryLabelsCartesianDesc>( ent.labels.concatenated[i] ) );
			if(p_cart)
			{
				ss << std::string( spaces + 4, ' ' ) << "<cartesian>" << std::endl;
				continue;
			}
		}
		ss << std::string( spaces + 2, ' ' ) << "<labels [flat " << ent.labels.flat.size() << "]>" << std::endl;
		ss << std::string( spaces + 4, ' ' ) << "<";
		for(int i = 0; i < int(ent.labels.flat.size()); i++)
		{
			ss << " " << ent.labels.flat[i];
		}
		ss << " >" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<format [elements " << ent.format.elements.size() << "]>" << std::endl;
		for(int i = 0; i < int(ent.format.elements.size()); i++)
		{
			DdaEntryFormatElement& el = ent.format.elements[i];
			ss << std::string( spaces + 4, ' ' ) << "<element:";
			ss << IsoDicts::get_FormatDataTypes( el.type );
			if(IsoDicts::get_BinDataType( el.bin_type ).size())
			{
				ss << ", type:" << IsoDicts::get_BinDataType( el.bin_type );
			}
			if(el.size > 0)
			{
				ss << ", size:" << el.size;
			}
			if(el.delimiter.size() > 0)
			{
				ss << ", delimiter:" << el.delimiter;
			}
			ss << ">" << std::endl;
		}

		return ss.str();
	}

}  // hydroffice namespace