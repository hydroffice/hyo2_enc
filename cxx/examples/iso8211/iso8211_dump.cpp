/// \file iso8211_dump.cpp
/// \brief Example
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <fstream>
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

#include "iso8211/interface/leader_dumper.h"
#include "iso8211/data/leader.h"

#include "iso8211/interface/directory_dumper.h"
#include "iso8211/interface/directory_parser.h"
#include "iso8211/interface/helper.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/structs.h"

using namespace hyo;
using namespace std;


int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		LeaderDumper ldr_dumper;

		// DDR leader
		Leader ddr_ldr( true );
		ddr_ldr.rec_len = 1641;
		ddr_ldr.area_offset = 281;
		ddr_ldr.field_len_sz = 6;
		ddr_ldr.field_pos_sz = 6;
		std::string ddr_ldr_blob = ldr_dumper(ddr_ldr);
		cout << "DDR Leader (size " << ddr_ldr_blob.size() << "):\n" << make_printable( ddr_ldr_blob ) << endl << endl;

		// DR leader
		Leader dr_ldr( false );
		dr_ldr.rec_len = 280;
		dr_ldr.area_offset = 67;
		dr_ldr.field_len_sz = 5;
		dr_ldr.field_pos_sz = 5;
		std::string dr_ldr_blob = ldr_dumper( dr_ldr );
		cout << "DR Leader (size " << dr_ldr_blob.size() << "):\n" << make_printable( dr_ldr_blob ) << endl << endl;


		DirectoryDumper dir_dumper;

		// DDR directory
		Directory ddr_dir;
		DirEntry ent0;
		ent0.tag = "0000";
		ent0.length = 123;
		ent0.pos = 0;
		ddr_dir.entries.push_back( ent0 );
		DirEntry ent1;
		ent1.tag = "0001";
		ent1.length = 43;
		ent1.pos = 123;
		ddr_dir.entries.push_back( ent1 );
		DirEntry ent2;
		ent2.tag = "DSID";
		ent2.length = 165;
		ent2.pos = 166;
		ddr_dir.entries.push_back( ent2 );
		DirEntry ent3;
		ent3.tag = "DSSI";
		ent3.length = 113;
		ent3.pos = 331;
		ddr_dir.entries.push_back( ent3 );
		std::string ddr_dir_blob = dir_dumper( ddr_ldr, ddr_dir, 4, 6, 6 );
		cout << "DDR Directory (size " << ddr_dir_blob.size() << "):\n" << make_printable( ddr_dir_blob ) << endl << endl;

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

#ifdef _MSC_VER
	system( "pause" );
#endif
}

