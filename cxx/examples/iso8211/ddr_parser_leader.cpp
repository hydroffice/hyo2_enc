/// \file iso8211_00_open.cpp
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

#include "iso8211/interface/helper.h"
#include "iso8211/interface/ddr_parser.h"
#include "iso8211/data/ddr.h"
#include "data.h"

using namespace hyo;
using namespace std;


int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		std::string blob = blob_from_hex_string( ldr_hex_str );
		std::cout << "DDR leader blob:\n" << blob << std::endl << std::endl;

		DdrParser ddr_parser;
		Ddr ddr;
		ddr_parser.set_ddr( &ddr );
		ddr_parser.set_blob( &blob, blob.size() );
		std::cout << "blob size: " << ddr_parser.blob_size() << std::endl;

		ddr_parser.parse_leader();
		Leader ldr = ddr.ldr;
		std::cout << "leader parsed:\n" << ldr.info() << std::endl;

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

