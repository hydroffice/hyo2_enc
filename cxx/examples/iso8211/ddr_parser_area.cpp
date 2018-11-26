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
		DdrParser ddr_parser;
		Ddr ddr;
		std::string ldr_blob = blob_from_hex_string( ldr_hex_str );  // leader
		std::string dir_blob = blob_from_hex_string( dir_hex_str );  // directory
		std::string dda_blob = blob_from_hex_string( dda_hex_str );  // area
		std::string blob = ldr_blob + dir_blob + dda_blob;  // leader + directory + area
		std::cout << "DDR leader+directory+area blob:\n" << blob << std::endl << std::endl;

		ddr_parser.set_blob( &blob, blob.size() );
		ddr_parser.set_ddr(&ddr);

		// parse leader
		ddr_parser.parse_leader();
		Leader ldr = ddr.ldr;
		std::cout << "leader parsed:\n" << ldr.info() << std::endl << std::endl;

		// parse directory
		ddr_parser.parse_directory();
		Directory dir = ddr.dir;
		std::cout << "directory parsed:\n" << dir.info() << std::endl << std::endl;

		// parse dda
		ddr_parser.parse_dda();
		Dda dda = ddr.dda;
		std::cout << "dda parsed:\n" << dda.info() << std::endl << std::endl;

		std::cout << "\nddr:\n" << ddr.info() << std::endl;

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

