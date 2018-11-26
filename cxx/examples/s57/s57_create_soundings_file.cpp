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

	string output_enc_1 = "C:/code/hyo/basics/enc/tests/created/test.no_split.000";
	string output_enc_2 = "C:/code/hyo/basics/enc/tests/created/test.splitted.000";
	S57 s57_1;
	S57 s57_2;

	try
	{
		// inputs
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

		// actual creation
		s57_1.create_soundings_file( output_enc_1, soundings, false );
		s57_2.create_soundings_file( output_enc_2, soundings, true );

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}
