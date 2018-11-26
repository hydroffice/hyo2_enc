/// \file geometry_distance.cpp
/// \brief Example
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <fstream>

//#include "boost/geometry/geometry.hpp"
#include "boost/geometry/algorithms/distance.hpp"
#include "boost/geometry/algorithms/make.hpp"
#include "boost/geometry/geometries/register/point.hpp"
#include "boost/geometry/geometries/geometries.hpp"
#include "boost/geometry/strategies/strategies.hpp"
#include "boost/geometry/io/dsv/write.hpp"
#include "boost/geometry/io/wkt/write.hpp"
#include "boost/geometry/io/svg/svg_mapper.hpp"

#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

struct MyPoint
{
	float x;
	float y;
};

using namespace boost;
using namespace std;

BOOST_GEOMETRY_REGISTER_POINT_2D( MyPoint, float, cs::spherical_equatorial<boost::geometry::degree>, x, y );


int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		MyPoint p1 = geometry::make<MyPoint>( 0.0, 1.0 );
		cout << "p1: " << geometry::dsv(p1) << endl;
		cout << "p1: " << geometry::wkt( p1 ) << endl;
		MyPoint p2 = geometry::make<MyPoint>( 30.0, 40.0 );
		cout << "p2: " << geometry::dsv( p2 ) << endl;
		cout << "p2: " << geometry::wkt( p2 ) << endl;

		double p1_p2_d = geometry::distance( p1, p2 );
		// double const earth_radius = 3959; // miles
		double const earth_radius = 6367445;  // meters
		cout << "distance: " << std::fixed << p1_p2_d * earth_radius << endl;

		// create SVG file
		// - declare a stream and an SVG mapper
		std::ofstream svg( "map.svg" );
		geometry::svg_mapper<MyPoint> mapper(svg, 400, 400);
		// - add geometries such that all these geometries fit on the map
		mapper.add( p1 );
		mapper.add( p2 );
		// - draw the geometries using specific style
		mapper.map( p1, "fill-opacity:0.5;fill:rgb(153,204,0);stroke:rgb(153,204,0);stroke-width:2" );
		mapper.map( p2, "fill-opacity:0.5;fill:rgb(153,204,0);stroke:rgb(153,204,0);stroke-width:2" );

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

