/// \file iso8211_indices.cpp
/// \brief Example that read the bytes, then makes indices for all the records in a .000 file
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

#include "iso8211/iso8211.h"
#include "iso8211/interface/structs.h"

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	try
	{
		Iso8211 iso;

		// set input file
		string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
		iso.set_input_filename( input_enc );
		cout << "input: " << iso.input_filename() << endl;

		// read all the bytes in memory
		iso.parser.read();
		cout << "blob size: " << iso.parser.input_blob_size() << endl;

		// make indices
		iso.parser.make_indices();
		std::vector<Index>& idxs = iso.parser.indices;
		cout << "input indexed: " << idxs.size() << " records" << endl;
		for(int i = 0; i < int(idxs.size()); i++)
		{
			if(( i < 3 ) || ( i > int(idxs.size()) - 4 ))
			{ 
				cout << "rec: " << idxs[i].id << " [offset: " << idxs[i].offset << ", len: " << idxs[i].rec_len << "]" << endl;
			}
			else if(i == 3)
			{
				cout << "... ... ..." << endl;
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

