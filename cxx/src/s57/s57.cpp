/// \file s57.cpp
/// \brief HydrOffice S57
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>

#include "s57/s57.h"
#include "iso8211/data/uda.h"
#include "iso8211/data/structs.h"

#include "boost/geometry.hpp"

namespace bg = boost::geometry;


namespace hyo {

	void S57::read()
	{
		this->parser.read();
	}

	void S57::write()
	{
		this->dumper.write();
	}

	void S57::depth_truncate(std::string filename, uint32_t precision)
	{
		this->set_output_filename(filename);
		S57File s57file = this->input_s57file();

		uint32_t multi = uint32_t(std::pow(10, precision));
		double depth = 0.0;
		std::string depth_str;
		for (int i = 0; i < int(s57file.rec10s.size()); ++i)
		{
			for (int j = 0; j < int(s57file.rec10s[i].attf.attl.size()); ++j)
			{
				if( (s57file.rec10s[i].attf.attl[j] == 179)  // VALSOU
					|| (s57file.rec10s[i].attf.attl[j] == 174) // VALDCO
					|| (s57file.rec10s[i].attf.attl[j] == 87) // DRVAL1 
					|| (s57file.rec10s[i].attf.attl[j] == 88) // DRVAL2 
					|| (s57file.rec10s[i].attf.attl[j] == 95) // HEIGHT 
					)
				{
					//std::cout << "attr: " << s57file.rec10s[i].attf.attl[j]
					//	<< "(" << S57Dicts::get_ATTL(s57file.rec10s[i].attf.attl[j]) << "): "
					//	<< s57file.rec10s[i].attf.atvl[j] << std::endl;

					// skip empty string value
					if( s57file.rec10s[i].attf.atvl[j].empty() )
					{
						// std::cout << "empty" << std::endl;
						continue;
					}

					std::stringstream ss(s57file.rec10s[i].attf.atvl[j]);
					ss >> depth;
					depth = std::trunc(multi * depth) / double(multi);
					std::stringstream ss_out;
					ss_out << depth;
					ss_out >> depth_str;
					s57file.rec10s[i].attf.atvl[j] = depth_str;

					//std::cout << "*** attr: " << s57file.rec10s[i].attf.attl[j]
					//	<< "(" << S57Dicts::get_ATTL(s57file.rec10s[i].attf.attl[j]) << "): "
					//	<< s57file.rec10s[i].attf.atvl[j] << std::endl;
				}
			}
		}

		//s57file_out.rec11s = s57file_in.rec11s;
		for (int i = 0; i < int(s57file.rec11s.size()); ++i)
		{
			for (int j = 0; j < int(s57file.rec11s[i].sg3d.geo3s.size()); ++j)
			{
				depth = s57file.rec11s[i].sg3d.geo3s[j].get<2>();
				// std::cout << "depth: " << depth << std::endl;

				s57file.rec11s[i].sg3d.geo3s[j].set<2>(std::trunc(multi * depth) / double(multi));
				// std::cout << "*** depth: " << s57file.rec11s[i].sg3d.geo3s[j].get<2>() << std::endl;
			}
		}

		//cout << "output content: " << s57file_out.info() << endl << endl;

		this->set_output_s57file(s57file);
		this->write();
	}

	void S57::init_creation()
	{
		this->creator.init();
	}

	void S57::add_soundings( std::vector<geo3>& geo3s, bool splitting )
	{ 
		if(splitting)
		{
			for(int i = 0; i < int(geo3s.size()); ++i)
			{
				std::vector<geo3> tmp;
				tmp.push_back( geo3s[i] );
				this->creator.add_soundings( tmp );
			}
		}
		else  // no splitting
		{
			this->creator.add_soundings( geo3s );
		}
	}

	void S57::create_soundings_file( std::string filename, std::vector<geo3>& geo3s, bool splitting )
	{
		// data creation
		this->set_output_filename( filename );
		this->init_creation();
		this->add_soundings( geo3s, splitting );
		S57File s57file = this->created_s57file();
		// std::cout << "s57file geo3s: " << s57file.rec11s[0].sg3d.geo3s.size() << std::endl;

		// data saving
		this->set_output_s57file( s57file );
		this->write();
	}

	void S57::add_blue_note( geo2& pnt, const std::string& note )
	{
		this->creator.add_blue_note( pnt, note );
	}

	void S57::add_blue_note( geo2& pnt, const std::string& note, const std::string& info )
	{
		this->creator.add_blue_note( pnt, note, info );
	}

	void S57::create_blue_notes_file( std::string filename, std::vector<geo2>& geo2s, std::vector<std::string>& notes )
	{
		// data creation
		this->set_output_filename( filename );
		this->init_creation();
		// blue notes looping
		for(int i = 0; i < int(geo2s.size()); ++i)
		{
			this->add_blue_note( geo2s[i], notes[i] );
		}
		
		S57File s57file = this->created_s57file();
		// std::cout << "s57file geo3s: " << s57file.rec11s[0].sg3d.geo3s.size() << std::endl;

		// data saving
		this->set_output_s57file( s57file );
		this->write();
	}

	void S57::create_blue_notes_file( std::string filename, std::vector<geo2>& geo2s, std::vector<std::string>& notes, std::vector<std::string>& infos )
	{
		// data creation
		this->set_output_filename( filename );
		this->init_creation();
		// blue notes looping
		for(int i = 0; i < int( geo2s.size() ); ++i)
		{
			this->add_blue_note( geo2s[i], notes[i], infos[i] );
		}

		S57File s57file = this->created_s57file();
		// std::cout << "s57file geo3s: " << s57file.rec11s[0].sg3d.geo3s.size() << std::endl;

		// data saving
		this->set_output_s57file( s57file );
		this->write();
	}

	void S57::add_tin_edge(geo2& pnt_a, geo2& pnt_b)
	{
		this->creator.add_tin_edge(pnt_a, pnt_b);
	}

	void S57::create_tin_file(std::string filename, std::vector<geo2>& geo2s_a, std::vector<geo2>& geo2s_b)
	{
		// data creation
		this->set_output_filename(filename);
		this->init_creation();
		// blue notes looping
		for (int i = 0; i < int(geo2s_a.size()); ++i)
		{
			this->add_tin_edge(geo2s_a[i], geo2s_b[i]);
		}

		S57File s57file = this->created_s57file();
		// std::cout << "s57file geo3s: " << s57file.rec11s[0].sg3d.geo3s.size() << std::endl;

		// data saving
		this->set_output_s57file(s57file);
		this->write();
	}

}  // hyo namespace