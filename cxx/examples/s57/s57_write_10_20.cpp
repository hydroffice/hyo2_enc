/// \file s57_write_10_20.cpp
/// \brief Example that create a S57 file with DDR + Record 10 + Record 20 (but not features!)
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

#include "s57/s57.h"
#include "s57/data/s57file.h"

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	string output_enc = "C:/code/hyo/basics/enc/tests/created/test.000";
	S57 s57;

	try
	{
		s57.set_output_filename( output_enc );
		s57.init_creation();
		S57File s57file = s57.created_s57file();
		cout << s57file.info() << endl << endl;
		cout << s57file.rec01s[0].info() << endl << endl;
		cout << s57file.rec02s[0].info() << endl;

		s57.set_output_s57file( s57file );
		s57.write();

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}
