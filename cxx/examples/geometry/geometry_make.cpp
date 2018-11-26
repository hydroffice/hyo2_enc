/// \file geometry_make.cpp
/// \brief Example
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <vector>

#include "s57/data/geometries.h"

#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		std::vector<double> xvec, yvec;
		xvec.push_back( 10.0 );
		xvec.push_back( 21.4 );
		yvec.push_back( 10.3 );
		yvec.push_back( -23.2 );

		std::vector<geo2> geo2vec = make_vector_geo2(xvec, yvec);
		for(int i = 0; i < int(geo2vec.size()); ++i)
		{
			set_geo2_x(geo2vec[i], 99.9);
			std::cout << get_geo2_x(geo2vec[i]) << " " << geo2vec[i].get<1>() << std::endl;
		}

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

