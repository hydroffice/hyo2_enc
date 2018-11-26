/// \file s57_00_open.cpp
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

	//string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
  string input_enc = "C:/Users/gmasetti/Desktop/M_QUAL.hob.000";
	S57 s57;

	try
	{
		// read data
		s57.set_input_filename( input_enc );
		s57.read();
		cout << "source: " << s57.input_filename() << " [size: " << s57.input_blob_size() << "B]" << endl << endl;

		// print features
		for(int i = 0; i < int(s57.parser.s57file.rec10s.size()); ++i)
		{
			S57Record10& rec = s57.parser.s57file.rec10s[i];
			cout << "type: " << rec.code() << " - " << rec.acronym() << " [" << rec.label() << "]" << endl;

			std::vector<uint16_t> attr_codes = rec.attributes_codes();
			std::vector<std::string> attr_acrs = rec.attributes_acronyms();
			std::vector<std::string> attr_names = rec.attributes_names();
			std::vector<std::string> attr_values = rec.attributes_values();

			// attributes
			cout << "attributes:" << endl;
			for(int j = 0; j < int(attr_codes.size()); ++j)
			{
				cout << " - [" << attr_codes[j] << "] " << attr_acrs[j] << " (" << attr_names[j] << "): " << attr_values[j]  << endl;
			}

			// geometry
			std::vector<geo2> geo2s = rec.geometry_geo2s();
			std::vector<geo3> geo3s = rec.geometry_geo3s();
			cout << "geometry:" << endl;
			for(int j = 0; j < int(geo2s.size()); ++j)
			{
				cout << " - " << get_geo2_x(geo2s[j]) << ", " << get_geo2_y( geo2s[j] ) << endl;
			}
			if(geo2s.size())
			{
				geo2 centroid = geo2s_centroid( geo2s );
				cout << "centroid: " << get_geo2_x( centroid ) << ", " << get_geo2_y( centroid ) << endl;
			}
			for(int j = 0; j < int(geo3s.size()); ++j)
			{
				cout << " - " << get_geo3_x( geo3s[j] ) << ", " << get_geo3_y( geo3s[j] ) << ", " << get_geo3_z( geo3s[j] ) << endl;
			}
			if(geo3s.size())
			{
				geo3 centroid = geo3s_centroid( geo3s );
				cout << "centroid: " << get_geo3_x( centroid ) << ", " << get_geo3_y( centroid ) << ", " << get_geo3_z( centroid ) << endl;
			}
			cout << endl;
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
