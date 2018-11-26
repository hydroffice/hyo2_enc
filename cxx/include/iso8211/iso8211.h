/// \file iso8211.h
/// \brief HydrOffice ISO 8211
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_H_
#define _HYDROFFICE_ISO8211_H_

#include <vector>
#include <string>

#include "iso8211/interface/ddf_parser.h"
#include "iso8211/interface/ddf_dumper.h"

#include "iso8211/data/ddf.h"


namespace hyo {

	class Iso8211
	{
	public:
		Iso8211() {}
		~Iso8211() {}

		// parsing
		void set_input_filename( std::string filename ) { this->parser.set_input_filename(filename); }
		std::string input_filename() const { return this->parser.input_filename(); }
		void set_input_blob( std::string blob ) { this->parser.set_input_blob(blob); }
		std::size_t input_blob_size() const { return this->parser.input_blob_size(); }
		void parse_input_blob() { this->parser.parse(); }  // just parse the blob 
		Ddf input_ddf() const { return this->parser.ddf; }
		void read();

		// dumping
		void set_output_filename( std::string filename ){ this->dumper.set_output_filename(filename); }
		std::string output_filename() { return this->dumper.output_filename(); }
		void set_output_ddf( Ddf ddf ) { this->dumper.ddf = ddf; }
		void write();

		DdfParser parser;
		DdfDumper dumper;
	};

}  // hyo namespace

#endif