/// \file s57file_creator.h
/// \brief HydrOffice S57 File creator
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#ifndef _HYDROFFICE_S57FILE_CREATOR_H_
#define _HYDROFFICE_S57FILE_CREATOR_H_

#include <vector>
#include <string>

#include "s57/data/s57file.h"


namespace hyo {

class S57FileCreator
{
public:
    S57FileCreator() {}
	void init();
	void create_rec01();
	void create_rec02();

	void add_soundings( std::vector<geo3>& geo3s );
	void add_blue_note( geo2& pnt, const std::string& note, const std::string& info = "");
	void add_tin_edge(geo2& pnt_a, geo2& pnt_b);

	S57File s57file;
};

}

#endif