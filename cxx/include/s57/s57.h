/// \file s57.h
/// \brief HydrOffice S57
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57_H_
#define _HYDROFFICE_S57_H_

#include <vector>
#include <string>

#include "s57/interface/s57file_parser.h"
#include "s57/interface/s57file_dumper.h"
#include "s57/interface/s57file_creator.h"
#include "s57/data/s57file.h"


namespace hyo {

	class S57
	{
	public:
		S57() {}

		// input filename
		void set_input_filename( std::string filename ) { this->parser.set_input_filename( filename ); }
		std::string input_filename() { return this->parser.input_filename(); }
		void set_input_blob( std::string blob ) { this->parser.set_input_blob( blob ); }
		std::size_t input_blob_size() { return this->parser.input_blob_size(); }
		S57File input_s57file() { return this->parser.s57file; }
		void read();

		// output filename
		void set_output_filename( std::string filename ) { this->dumper.set_output_filename( filename ); }
		std::string output_filename() { return this->dumper.output_filename(); }
		void set_output_s57file( S57File s57file ) { this->dumper.set_output_s57file( s57file ); }
		S57File output_s57file() { return this->parser.s57file; }
		void write();

		// depth truncate
		void depth_truncate(std::string filename, uint32_t precision=1);

		// create s57file
		S57File created_s57file() { return this->creator.s57file; }
		void init_creation();
		void add_soundings( std::vector<geo3>& geo3s, bool splitting = false );
		void add_blue_note( geo2& pnt, const std::string& note );
		void add_blue_note( geo2& pnt, const std::string& note, const std::string& info );
		void add_tin_edge(geo2& pnt_a, geo2& pnt_b);

		// create s57 soundings file
		void create_soundings_file( std::string filename, std::vector<geo3>& geo3s, bool splitting = false );

		// create s57 blue notes file
		void create_blue_notes_file( std::string filename, std::vector<geo2>& geo2s, std::vector<std::string>& notes );
		void create_blue_notes_file( std::string filename, std::vector<geo2>& geo2s, std::vector<std::string>& notes, std::vector<std::string>& infos );


		// create s57 tin file
		void create_tin_file(std::string filename, std::vector<geo2>& geo2s_a, std::vector<geo2>& geo2s_b);

		S57FileParser parser;
		S57FileDumper dumper;
		S57FileCreator creator;

	};

}

#endif