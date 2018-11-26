/// \file directory_dumper.cpp
/// \brief HydrOffice ISO 8211 directory dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/directory_dumper.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/directory.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	std::string DirectoryDumper::operator()( const Leader& ldr, const Directory& dir, int tag_sz, int len_sz, int pos_sz )
	{
		std::stringstream ss;
		ss << std::setfill( '0' );

		int pos = 0;
		for(int i = 0; i < int(dir.entries.size()); i++)
		{
			const DirEntry& ent = dir.entries[i];

			// tag
			ss << std::setw( tag_sz ) << ent.tag;
			pos += tag_sz;
			if(pos != ss.tellp())
			{
				throw std::runtime_error( "invalid directory size at tag_sz: " + ss.str() );
			}

			// len
			ss << std::setw( len_sz ) << ent.length;
			pos += len_sz;
			if(pos != ss.tellp())
			{
				throw std::runtime_error( "invalid directory size at len_sz: " + ss.str() );
			}

			// pos
			ss << std::setw( pos_sz ) << ent.pos;
			pos += pos_sz;
			if(pos != ss.tellp())
			{
				throw std::runtime_error( "invalid directory size at pos_sz: " + ss.str() );
			}
		}

		ss << std::setw( 1 ) << IsoDicts::get_Tokens( "F_T" );

		// std::cout << ss.tellp() << std::endl;
		return ss.str();
	}
}  // hydroffice namespace