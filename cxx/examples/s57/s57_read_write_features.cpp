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

template<typename InputIterator1, typename InputIterator2>
bool range_equal(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
{
	long long counter = 0;
	while (first1 != last1 && first2 != last2)
	{
		if (*first1 != *first2)
		{
			cout << "Warning at file offset " << counter << " -> mismatch: " << *first1 << "!=" << *first2 << endl;
			return false;
		}
		++first1;
		++first2;
		counter++;
	}
	return (first1 == last1) && (first2 == last2);
}

bool compare_files(std::string& filename1, std::string& filename2)
{
	std::ifstream file1(filename1.c_str());
	std::ifstream file2(filename2.c_str());

	std::istreambuf_iterator<char> begin1(file1);
	std::istreambuf_iterator<char> begin2(file2);

	std::istreambuf_iterator<char> end;

	return range_equal(begin1, end, begin2, end);
}

void print_rec10s(vector<hyo::S57Record10>& rec10s, bool print_attrs=false, bool print_geoms = false, bool print_centroids = false )
{
    for(int i = 0; i < int(rec10s.size()); ++i)
    {
        S57Record10& rec = rec10s[i];
        cout << "type: " << rec.code() << " - " << rec.acronym() << " [" << rec.label() << "]" << endl;

        std::vector<uint16_t> attr_codes = rec.attributes_codes();
        std::vector<std::string> attr_acrs = rec.attributes_acronyms();
        std::vector<std::string> attr_names = rec.attributes_names();
        std::vector<std::string> attr_values = rec.attributes_values();

        if(print_attrs == true)
        {
            // attributes
            cout << "attributes:" << endl;
            for(int j = 0; j < int(attr_codes.size()); ++j)
            {
                cout << " - [" << attr_codes[j] << "] " << attr_acrs[j] << " (" << attr_names[j] << "): " << attr_values[j] << endl;
            }
        }

        // geometry
        std::vector<geo2> geo2s = rec.geometry_geo2s();
        std::vector<geo3> geo3s = rec.geometry_geo3s();
        if(print_geoms)
        {
            cout << "geometry:" << endl;
            for(int j = 0; j < int(geo2s.size()); ++j)
            {
                cout << " - " << get_geo2_x( geo2s[j] ) << ", " << get_geo2_y( geo2s[j] ) << endl;
            }
        }
        if(print_centroids)
        {
            if(geo2s.size())
            {
                geo2 centroid = geo2s_centroid( geo2s );
                cout << "centroid: " << get_geo2_x( centroid ) << ", " << get_geo2_y( centroid ) << endl;
            }
        }
        if(print_geoms)
        {
            for(int j = 0; j < int(geo3s.size()); ++j)
            {
                cout << " - " << get_geo3_x( geo3s[j] ) << ", " << get_geo3_y( geo3s[j] ) << ", " << get_geo3_z( geo3s[j] ) << endl;
            }
        }
        if(print_centroids)
        {
            if(geo3s.size())
            {
            	geo3 centroid = geo3s_centroid( geo3s );
            	cout << "centroid: " << get_geo3_x( centroid ) << ", " << get_geo3_y( centroid ) << ", " << get_geo3_z( centroid ) << endl;
            }
        }
        cout << endl;
    }
}


void print_rec13s( vector<hyo::S57Record13>& rec13s, bool print_attrs = false, bool print_geoms = false, bool print_centroids = false )
{
    for(int i = 0; i < int(rec13s.size()); ++i)
    {
        S57Record13& rec = rec13s[i];

        cout << "type: " << rec.info() << endl;

        cout << endl;
    }
}

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

	string input_enc = "C:/code/hyo/basics/enc/tests/downloaded/enc/US2EC03M/US2EC03M.000";
	string output_enc = "C:/code/hyo/basics/enc/tests/created/test.000";

	S57 s57_in, s57_out;

	try
	{
		// read data
		s57_in.set_input_filename( input_enc );
		s57_in.read();
        cout << "input: " << s57_in.input_filename() << " [size: " << s57_in.input_blob_size() << "B]" << endl << endl;
        S57File s57file_in = s57_in.input_s57file();
        cout << "input content: " << s57file_in.info() << endl << endl;

        // print rec10 features
        // print_rec10s( s57file_in.rec10s );

        // print rec13 features
        //print_rec13s( s57file_in.rec13s );

        // prepare output
        S57File s57file_out;
        s57file_out.rec01s = s57file_in.rec01s;
        s57file_out.rec02s = s57file_in.rec02s;
        s57file_out.rec03s = s57file_in.rec03s;
        s57file_out.rec04s = s57file_in.rec04s;
        s57file_out.rec05s = s57file_in.rec05s;
        s57file_out.rec06s = s57file_in.rec06s;
        s57file_out.rec07s = s57file_in.rec07s;
        s57file_out.rec08s = s57file_in.rec08s;
        s57file_out.rec09s = s57file_in.rec09s;
        s57file_out.rec10s = s57file_in.rec10s;
        s57file_out.rec11s = s57file_in.rec11s;
        s57file_out.rec12s = s57file_in.rec12s;
        s57file_out.rec13s = s57file_in.rec13s;
        s57file_out.rec14s = s57file_in.rec14s;
        s57file_out.validate();
        
        cout << "output content: " << s57file_out.info() << endl << endl;
		
        // save data
        s57_out.set_output_filename( output_enc );
        s57_out.set_output_s57file( s57file_out );
        s57_out.write();
        cout << "output: " << s57_out.output_filename() << endl << endl;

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
