/// \file ddf_dumper.h
/// \brief HydrOffice ISO 8211 DDF dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDF_DUMPER_H_
#define _HYDROFFICE_ISO8211_DDF_DUMPER_H_

#include <string>
#include <vector>

#include "iso8211/data/ddf.h"


namespace hyo {

	class DdfDumper
	{
	public:
		DdfDumper() : ddr_tag_sz(4), ddr_len_sz(0), ddr_pos_sz(0), dr_tag_sz(4), dr_len_sz(0), dr_pos_sz(0) { }

		void set_output_filename( std::string filename ) { this->_output_filename = filename; }
		std::string output_filename() { return this->_output_filename; }
		void write();

		// bytes serialization
		void dump();
		void dump_ddr();
		void dump_drs();

		// members
		Ddf ddf;

		int ddr_tag_sz;
		int ddr_len_sz;
		int ddr_pos_sz;
		int dr_tag_sz;
		int dr_len_sz;
		int dr_pos_sz;

	private:
		std::string _ob;
		std::string _output_filename;
	};

}

#endif