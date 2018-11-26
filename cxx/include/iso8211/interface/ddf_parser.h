/// \file ddf_parser.h
/// \brief HydrOffice ISO 8211 DDF parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DDF_PARSER_H_
#define _HYDROFFICE_ISO8211_DDF_PARSER_H_

#include <string>
#include <vector>

#include "iso8211/interface/structs.h"
#include "iso8211/data/ddf.h"


namespace hyo {

	class DdfParser
	{
	public:
		DdfParser() {}

		// bytes reading
		void set_input_filename( std::string filename );
		std::string input_filename() const { return this->_input_filename; }
		void set_input_blob( std::string blob );
		std::size_t input_blob_size() const { return this->_ib.size(); }
		void read();

		// bytes parsing	
		void parse();
		void parse_ddr();
		void parse_drs();
		void clear_drs() { this->ddf.drs.clear(); }
		void parse_dr( Index& idx );
		void make_indices();

		// members
		Ddf ddf;
		std::vector<Index> indices;

	private:
		std::string _ib;
		std::string _input_filename;

	};

}

#endif