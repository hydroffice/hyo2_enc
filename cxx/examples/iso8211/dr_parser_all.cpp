/// \file dr_parser_all.cpp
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
#include "iso8211/iso8211.h"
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
		std::string ddr_blob = blob_from_hex_string( ddr_hex_str );  // DDR blob
		std::string dr_0001_blob = blob_from_hex_string( dr_0001_hex_str );  // DR 0001 blob
		std::string blob = ddr_blob + dr_0001_blob;
		std::cout << "DDR+DR 0001 blob:\n" << blob << std::endl << std::endl;

		Iso8211 iso;
		iso.set_input_blob( blob );
		std::cout << "blob size:" << iso.input_blob_size() << std::endl;
		
		// parse the DDR
		iso.parser.parse_ddr();		
		std::cout << "DDR parsed:" << std::endl; 
		std::cout << iso.parser.ddf.ddr.ldr.info() << std::endl;
		std::cout << iso.parser.ddf.ddr.dir.info() << std::endl;
		std::cout << iso.parser.ddf.ddr.dda.info() << std::endl;

		// parse all DRs
		iso.parser.parse_drs();
		std::cout << std::endl << "DRs parsed:" << std::endl;
		std::cout << iso.parser.ddf.drs[0].ldr.info() << std::endl;
		std::cout << iso.parser.ddf.drs[0].dir.info() << std::endl;
		std::cout << iso.parser.ddf.drs[0].uda.info() << std::endl;

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

