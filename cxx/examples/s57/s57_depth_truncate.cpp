#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <fstream>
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
	string output_enc = "C:/code/hyo/basics/enc/tests/created/test.000";

	S57 s57;

	try
	{
		// read data
		s57.set_input_filename( input_enc );
		s57.read();
        cout << "input: " << s57.input_filename() << " [size: " << s57.input_blob_size() << "B]" << endl << endl;
        S57File s57file = s57.input_s57file();
        cout << "input content: " << s57file.info() << endl << endl;

        // truncate data
        s57.depth_truncate(output_enc, 1);
        cout << "output: " << s57.output_filename() << endl << endl;
		s57file = s57.output_s57file();
		cout << "output content: " << s57file.info() << endl << endl;

	}
	catch(std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
	}


#ifdef _MSC_VER
	system( "pause" );
#endif
}
