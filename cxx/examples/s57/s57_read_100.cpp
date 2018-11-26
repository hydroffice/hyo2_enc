/// \file s57_read_100.cpp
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

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
	S57 s57;

	try
	{
		// set input file
		s57.set_input_filename( input_enc );
		cout << "filename: " << s57.input_filename() << endl;

		// read all the bytes in memory
		s57.read();
		cout << "blob size: " << s57.input_blob_size() << endl;
		cout << "blob parsed" << endl;

		cout << s57.parser.s57file.info() << endl;

		// print record 10
		if(s57.parser.s57file.rec01s.size())
		{
			for(int i = 0; i < int(s57.parser.s57file.rec01s.size()); i++)
			{
				cout << s57.parser.s57file.rec01s[i].info() << endl;
			}
		}

		// print record 20
		if(s57.parser.s57file.rec02s.size())
		{
			for(int i = 0; i < int(s57.parser.s57file.rec02s.size()); i++)
			{
				cout << s57.parser.s57file.rec02s[i].info() << endl;
			}
		}

		// print record 100
		if(s57.parser.s57file.rec10s.size())
		{
			for(int i = 0; i < int(s57.parser.s57file.rec10s.size()); i++)
			{
				if(i > 2)
				{
					continue;
				}

				cout << s57.parser.s57file.rec10s[i].info() << endl;
			}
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
