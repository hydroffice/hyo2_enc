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
    string input_enc = "G:\\My Drive\\_ccom\\QC Tools\\data\\_issues\\20260727_VALSOU\\H14214_FFF.000";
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
			for(int j = 0; j < int(geo3s.size()); ++j)
			{
				cout << " - " << get_geo3_x( geo3s[j] ) << ", " << get_geo3_y( geo3s[j] ) << ", " << get_geo3_z( geo3s[j] ) << endl;
			}

			if (rec.prim() == 1)
			{
				cout << "prim: point" << endl;
				if (geo2s.size())
				{
					std::vector<geo2> p_geo2s = rec.point_geo2s();
					for (int j = 0; j < int(p_geo2s.size()); ++j)
					{
						cout << " - " << get_geo2_x(p_geo2s[j]) << ", " << get_geo2_y(p_geo2s[j]) << endl;
					}
				}
				if (geo3s.size())
				{
					std::vector<geo3> p_geo3s = rec.point_geo3s();
					for (int j = 0; j < int(p_geo3s.size()); ++j)
					{
						cout << " - " << get_geo3_x(p_geo3s[j]) << ", " << get_geo3_y(p_geo3s[j]) << endl;
					}
				}
			}
			if (rec.prim() == 2)
			{
				cout << "prim: line" << endl;
				if (geo2s.size())
				{
					std::vector<geo2> p_geo2s = rec.line_geo2s();
					for (int j = 0; j < int(p_geo2s.size()); ++j)
					{
						cout << " - " << get_geo2_x(p_geo2s[j]) << ", " << get_geo2_y(p_geo2s[j]) << endl;
					}
				}
			}
			if (rec.prim() == 3)
			{
				cout << "prim: area" << endl;
				if (geo2s.size())
				{
					std::vector<geo2> p_geo2s = rec.area_geo2s();
					for (int j = 0; j < int(p_geo2s.size()); ++j)
					{
						cout << " - " << get_geo2_x(p_geo2s[j]) << ", " << get_geo2_y(p_geo2s[j]) << endl;
					}
				}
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
