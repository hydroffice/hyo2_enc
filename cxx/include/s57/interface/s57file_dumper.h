/// \file s57file_dumper.h
/// \brief HydrOffice S57 File dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_S57FILE_DUMPER_H_
#define _HYDROFFICE_S57FILE_DUMPER_H_

#include <vector>
#include <string>

#include "iso8211/iso8211.h"
#include "s57/data/s57file.h"


namespace hyo {

	class S57FileDumper
	{
	public:
		S57FileDumper() : _counter(1), comf( 1 ), somf( 1 ) {}

		// output filename
		void set_output_filename( std::string filename ) { this->iso.set_output_filename( filename ); }
		std::string output_filename() { return this->iso.output_filename(); }
		void set_output_s57file( S57File s57file ) { this->s57file = s57file; }
		void write();

		// members
		Iso8211 iso;
		Ddf ddf;
		S57File s57file;

		double comf;
		double somf;

	private:
		uint16_t _counter;  // used for 0001 id
		void _set_ddr();
		void _dump_10();
		void _dump_20();
		void _dump_100();
		void _dump_110();
		void _dump_120();
		void _dump_130();
	};

}

#endif