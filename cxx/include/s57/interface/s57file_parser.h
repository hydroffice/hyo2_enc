/// \file s57file_parser.h
/// \brief HydrOffice S57 File parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#ifndef _HYDROFFICE_S57FILE_PARSER_H_
#define _HYDROFFICE_S57FILE_PARSER_H_

#include <vector>
#include <string>

#include "iso8211/iso8211.h"
#include "s57/data/s57file.h"


namespace hyo {

class S57FileParser
{
public:
    S57FileParser() : comf( 1 ), somf( 1 ) {}

	// input filename
	void set_input_filename( std::string filename ) { this->iso.set_input_filename( filename ); }
	std::string input_filename() { return this->iso.input_filename(); }
	void set_input_blob( std::string blob ) { this->iso.set_input_blob( blob ); }
	std::size_t input_blob_size() { return this->iso.input_blob_size(); }
	void read();

	// members
	Iso8211 iso;
	S57File s57file;

	double comf;
	double somf;

private:
	void _parse_10( int i );
	void _parse_20( int i );
	void _parse_30( int i );
	void _parse_40( int i );
	void _parse_50( int i );
	void _parse_60( int i );
	void _parse_70( int i );
	void _parse_80( int i );
	void _parse_90( int i );
	void _parse_100( int i );
	void _parse_110( int i );
	void _parse_120( int i );
	void _parse_130( int i );
	void _parse_140( int i );
};

}

#endif