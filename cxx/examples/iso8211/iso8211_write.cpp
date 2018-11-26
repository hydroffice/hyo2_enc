/// \file iso8211_write.cpp
/// \brief Example read and write the content of a .000 file, checking if they exactly match at a byte level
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

#include "iso8211/iso8211.h"

using namespace hyo;
using namespace std;

template<typename InputIterator1, typename InputIterator2>
bool range_equal( InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2 )
{
	long long counter = 0;
	while(first1 != last1 && first2 != last2)
	{
		if(*first1 != *first2)
		{
			cout << "Warning at file offset " << counter << " -> mismatch: " << *first1 << "!=" << *first2 << endl;
			return false;
		}
		++first1;
		++first2;
		counter++;
	}
	return ( first1 == last1 ) && ( first2 == last2 );
}

bool compare_files( std::string& filename1, std::string& filename2 )
{
	std::ifstream file1( filename1.c_str() );
	std::ifstream file2( filename2.c_str() );

	std::istreambuf_iterator<char> begin1( file1 );
	std::istreambuf_iterator<char> begin2( file2 );

	std::istreambuf_iterator<char> end;

	return range_equal( begin1, end, begin2, end );
}

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
	string output_enc = "C:/code/hyo/basics/enc/tests/created/test.000";
	Iso8211 iso;

	try
	{
		// read bytes
		iso.set_input_filename( input_enc );
		cout << "input filename: " << iso.input_filename() << endl;
		iso.read();
		cout << "size of read blob: " << iso.input_blob_size() << endl;

		// write bytes
		iso.set_output_filename( output_enc );
		iso.set_output_ddf( iso.input_ddf() ); // set the read DDF as source for output
		iso.write();
		cout << "written to " << output_enc << endl;
	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}

	cout << "comparison:" << boolalpha << compare_files(input_enc, output_enc) << endl;

#ifdef _MSC_VER
	system( "pause" );
#endif
}

