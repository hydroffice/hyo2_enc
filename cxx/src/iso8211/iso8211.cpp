/// \file iso8211.cpp
/// \brief HydrOffice ISO 8211
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///


#include "iso8211/iso8211.h"
#include <iostream>


namespace hyo {

	// read the blob from the selected file
	void Iso8211::read()
	{
    //std::cout << "iso parser reading ..." << std::endl;
		this->parser.read();
    //std::cout << "iso parser reading: DONE" << std::endl;
    //std::cout << "iso parser parsing ..." << std::endl;
		this->parser.parse();
    //std::cout << "iso parser parsing: DONE" << std::endl;
	}

	// write the blob to the selected file
	void Iso8211::write()
	{
		this->dumper.dump();
		this->dumper.write();
	}

}  // hyo namespace