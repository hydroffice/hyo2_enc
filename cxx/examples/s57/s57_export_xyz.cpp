#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
#include "vld.h"
#endif

#include "s57/s57.h"
#include <fstream>

using namespace hyo;
using namespace std;

int main( int argc, char** argv )
{
#if defined( LEAKHUNTER ) && defined( _MSC_VER ) && defined( _DEBUG )   
	VLDEnable();
#endif

    string input_enc1 = "C:/_hyo_qc/seadog/data/encs/US2EC03M.000";

    //string input_enc1 = "C:/_hyo_qc/seadog/data/encs/US3DE01M.000";
    //string input_enc2 = "C:/_hyo_qc/seadog/data/encs/US3EC08M.000";

    // string input_enc1 = "C:/_hyo_qc/seadog/data/encs/US4NC32M.000";
    // string input_enc2 = "C:/_hyo_qc/seadog/data/encs/US4VA12M.000";

    //string input_enc1 = "C:/_hyo_qc/seadog/data/encs/US5VA13M.000";
    //string input_enc2 = "C:/_hyo_qc/seadog/data/encs/US5VA19M.000";

    vector<string> inputs;
    inputs.push_back( input_enc1 );
    //inputs.push_back( input_enc2 );

    string output = "A2.xyz";

    // area A
    double top = 37.03;
    double bottom = 36.93;
    double left = -76.07;
    double right = -75.94;

    //// area B
    //double top = 36.83;
    //double bottom = 36.65;
    //double left = -75.67;
    //double right = -75.52;

    // try to open the file
    std::ofstream of( output.c_str() );
    if(!of.is_open())
    {
        std::cerr << "ERROR: unable to open the output file" << std::endl;
        return false;
    }
    of << fixed << setprecision(7);

    for(size_t f = 0; f < inputs.size(); ++f)
    {
        S57 s57;

        // read data
        s57.set_input_filename( inputs[f] );
        s57.read();
        cout << "source: " << s57.input_filename() << " [size: " << s57.input_blob_size() << "B]" << endl << endl;

        // print features
        for(int i = 0; i < int(s57.parser.s57file.rec10s.size()); ++i)
        {
            S57Record10& rec = s57.parser.s57file.rec10s[i];

            if((rec.acronym() != "DEPCNT") && (rec.acronym() != "SOUNDG"))
            {
                continue;
            }

            cout << "type: " << rec.code() << " - " << rec.acronym() << " [" << rec.label() << "]" << endl;

            std::vector<uint16_t> attr_codes = rec.attributes_codes();
            std::vector<std::string> attr_acrs = rec.attributes_acronyms();
            std::vector<std::string> attr_names = rec.attributes_names();
            std::vector<std::string> attr_values = rec.attributes_values();

            // attributes
            cout << "attributes:" << endl;
            double valdco = 0.0;
            for(int j = 0; j < int(attr_codes.size()); ++j)
            {
                if(attr_acrs[j] == "VALDCO")
                {
					stringstream ss(attr_values[j]);
                    ss >> valdco;
                    cout << " - [" << attr_codes[j] << "] " << attr_acrs[j] << " (" << attr_names[j] << "): " << attr_values[j] << endl;
                }
            }

            // geometry
            std::vector<geo2> geo2s = rec.geometry_geo2s();
            std::vector<geo3> geo3s = rec.geometry_geo3s();
            cout << "geometry:" << endl;
            for(int j = 0; j < int(geo2s.size()); ++j)
            {
                if(rec.acronym() == "DEPCNT")
                {
                    if(get_geo2_x( geo2s[j] ) > left && get_geo2_x( geo2s[j] ) < right && get_geo2_y( geo2s[j] ) > bottom && get_geo2_y( geo2s[j] ) < top)
                    {
                        of << get_geo2_x( geo2s[j] ) << ", " << get_geo2_y( geo2s[j] ) << ", " << valdco << "\n";
                        cout << " - " << get_geo2_x( geo2s[j] ) << ", " << get_geo2_y( geo2s[j] ) << endl;
                    }
                }
            }
            if(geo2s.size())
            {
                geo2 centroid = geo2s_centroid( geo2s );
                cout << "centroid: " << get_geo2_x( centroid ) << ", " << get_geo2_y( centroid ) << endl;
            }

            for(int j = 0; j < int(geo3s.size()); ++j)
            {
                if(rec.acronym() == "SOUNDG")
                {
                    if(get_geo3_x( geo3s[j] ) > left && get_geo3_x( geo3s[j] ) < right && get_geo3_y( geo3s[j] ) > bottom && get_geo3_y( geo3s[j] ) < top)
                    {
                        of << get_geo3_x( geo3s[j] ) << ", " << get_geo3_y( geo3s[j] ) << ", " << get_geo3_z( geo3s[j] ) << "\n";
                    }
                }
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

    of.close();

#ifdef _MSC_VER
	system( "pause" );
#endif
}
