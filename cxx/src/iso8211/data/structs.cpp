/// \file structs.cpp
/// \brief HydrOffice ISO 8211 structs
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include "iso8211/data/structs.h"
#include "iso8211/data/isodicts.h"


namespace hyo {

	DirEntry::DirEntry() : pos( -1 ), length( -1 ) {}

	// DDA
	
	DdaEntryFC::DdaEntryFC() : data_structure( -1 ), data_type( -1 ) {}

	std::string DdaEntryFC::encoding()
	{
		return IsoDicts::get_Encodings( this->trunc_esc_seq );
	}

	DdaEntryLabelsDesc::~DdaEntryLabelsDesc(){}

	DdaEntryFormat::DdaEntryFormat(){}

	bool operator==( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 )
	{
		return (e1.bin_type == e2.bin_type) &&
			(e1.delimiter == e2.delimiter ) &&
			(e1.size == e2.size) &&
			(e1.type == e2.type);
	}

	bool operator!=( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 )
	{
		return !(e1 == e2);
	}

	DdaEntryLabelsNumericDesc::DdaEntryLabelsNumericDesc() : dimensions(-1){}

	DdaEntryLabelsVectorDesc::DdaEntryLabelsVectorDesc() {}

	DdaEntryLabelsTableDesc::DdaEntryLabelsTableDesc() {}

	DdaEntryLabelsCartesianDesc::DdaEntryLabelsCartesianDesc() {}

	DdaEntryLabels::DdaEntryLabels(){}

	DdaEntry::DdaEntry() {}

	// UDA

	UdaSubfield::~UdaSubfield() {}

	UdaEntry::UdaEntry() : repetitions(-1) {}

}  // hydroffice namespace