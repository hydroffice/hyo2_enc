/// \file s57_write_soundings.cpp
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
		s57.set_output_filename( output_enc );		
		s57.init_creation();
		
		geo2 pnt;
		bg::read_wkt( "POINT( -71.8736 39.1595 )", pnt );
		s57.add_blue_note( pnt, "test" );

		S57File s57file = s57.created_s57file();
		std::cout << "s57file geo2s: " << s57file.rec11s[0].sg2d.geo2s.size() << std::endl;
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
