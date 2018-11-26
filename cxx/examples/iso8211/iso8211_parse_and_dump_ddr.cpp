/// \file iso8211_parse_and_dump_ddr.cpp
/// \brief Example that reads and write only the DDR of a .000 file
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <string>

#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

#include "iso8211/iso8211.h"

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{

#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		Iso8211 iso;

		// set input file
		string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
		iso.set_input_filename( input_enc );
		cout << "input: " << iso.input_filename() << endl;

		// read all the bytes in memory
		iso.parser.read();
		cout << "blob size: " << iso.input_blob_size() << endl;

		// parse just the DDR
		iso.parser.parse_ddr();
		iso.parser.ddf.validate();
		
		// dump just the DDR
		string output_enc = "C:/code/hyo/basics/enc/tests/created/test.000";
		iso.set_output_filename(output_enc);
		cout << "output: " << iso.output_filename() << endl;

		// dump just the DDR
		iso.set_output_filename(output_enc);
		iso.set_output_ddf(iso.input_ddf()); // set the read DDF as source for output
		iso.write();
	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

