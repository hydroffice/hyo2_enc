/// \file ddf.h
/// \brief HydrOffice ISO 8211 DDF
/// \author: gmasetti@ccom.unh.edu
///
/// A Data Descriptive File(DDF) is composed of several records. In the specific,
/// - 1 Data Descriptive Record( DDR )
/// - 1+ Data Record( DR )
///
/// A DDR can be seen as a specialized type of DR.
/// 
/// Remarks:
/// The ISO Standards provides a mechanism for both numeric and binary encoding of :
/// * leader rec_len[record length]
/// * leader area_offset[base address]
/// * directory field length
/// * directory field position
/// BUT the library assumes the numeric form( that is prescribed for IHO S57 )
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDF_H_
#define _HYDROFFICE_ISO8211_DDF_H_

#include <vector>
#include <string>

#include "iso8211/data/ddr.h"
#include "iso8211/data/dr.h"
#include "iso8211/data/rr.h"


namespace hyo {

	class Ddf
	{
	public:
		Ddf( bool is_valid = false ) : is_valid(is_valid) {}
		~Ddf();
		void validate();
		std::string info();

		// members
		bool is_valid;

		Ddr ddr;
		std::vector<Dr> drs;
		Rr rr;
	};

}

#endif