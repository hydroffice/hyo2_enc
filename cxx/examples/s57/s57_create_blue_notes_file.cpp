/// \file s57_create_blue_notes_file.cpp
/// \brief Example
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
#include "s57/data/geometries.h"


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
		// inputs
		std::vector<std::string> notes;
		std::vector<geo2> soundings;
		geo2 pnt;

		bg::read_wkt( "POINT( -71.8736 39.1595 )", pnt );
		soundings.push_back( pnt );
		notes.push_back( "test_1" );

		bg::read_wkt( "POINT( -74.4942 38.0295 )", pnt );
		soundings.push_back( pnt );
		notes.push_back( "test_2" );

		bg::read_wkt( "POINT( -75.1392 35.7583 )", pnt );
		soundings.push_back( pnt );
		notes.push_back( "test_3" );

		// actual creation
		s57.create_blue_notes_file( output_enc, soundings, notes );

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}
