/// \file s57_write_soundings.cpp
/// \brief Example that create a S57 file with DDR + Record 10 + Record 20 + a few soundings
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
		
		std::vector<geo3> soundings;
		geo3 pnt;
		bg::read_wkt( "POINT( -71.8736 39.1595 1898.2 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -74.4942 38.0295 36.5 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -75.1392 35.7583 29.2 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -74.4529 37.1077 1130.1 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -68.7737 39.5136 2633.4 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -74.7636 36.596 84.1 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -74.8352 37.0397 56.6 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -71.116 35.66 4297.6 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -71.8041 39.4272 1455.7 )", pnt );
		soundings.push_back( pnt );
		bg::read_wkt( "POINT( -72.4942 39.0345 1102.7 )", pnt );
		soundings.push_back( pnt );
		s57.add_soundings( soundings );

		S57File s57file = s57.created_s57file();
		std::cout << "s57file geo3s: " << s57file.rec11s[0].sg3d.geo3s.size() << std::endl;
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
