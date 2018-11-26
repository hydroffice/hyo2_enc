/// \file s57_write_soundings.cpp
/// \brief Example to directly call a function that create a .000 file with the passed points as soundings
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
		std::vector<geo2> edges_a;
		std::vector<geo2> edges_b;
		
		// start edges
		geo2 pnt;
		bg::read_wkt( "POINT( -71.8 38.1 )", pnt );
		edges_a.push_back( pnt );
		bg::read_wkt( "POINT( -72.4 38.0 )", pnt );
		edges_a.push_back( pnt );
		bg::read_wkt( "POINT( -72.3 38.7 )", pnt );
		edges_a.push_back( pnt );

		// end edges
		edges_b.push_back(edges_a[1]);
		edges_b.push_back(edges_a[2]);
		edges_b.push_back(edges_a[0]);

		// actual creation
		s57.create_tin_file( output_enc, edges_a, edges_b );

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}
