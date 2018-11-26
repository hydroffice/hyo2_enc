/// \file leader_dumper.cpp
/// \brief HydrOffice ISO 8211 leader dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <sstream>

#include "iso8211/interface/leader_dumper.h"
#include "iso8211/data/leader.h"
#include "iso8211/data/isodicts.h"
#include "iso8211/interface/helper.h"


namespace hyo {

	// TODO: this method assumes the character form, but the standard supports also binary 
	//       forms ('B': big endian, 'b': little endian): 5.2.1.6
	std::string LeaderDumper::operator()( const Leader& leader )
	{
		std::stringstream ss;
		ss << std::setfill( '0' );

		// rec_len
		ss << std::setw( 5 ) << leader.rec_len;
		if(5 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at rec_len: " + ss.str() );
		}

		// interchange level
		if(leader.is_ddr)
		{
			ss << std::setw( 1 ) << leader.level;
		}
		else
		{
			ss << std::setw( 1 ) << " ";
		}

		if(6 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at level: " + ss.str() );
		}

		// leader id
		ss << std::setw( 1 ) << leader.leader_id;
		if(7 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at leader_id: " + ss.str() );
		}

		// code extension
		if(leader.is_ddr)
		{
			ss << std::setw( 1 ) << leader.code_ext;
		}
		else
		{
			ss << std::setw( 1 ) << " ";
		}
		if(8 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at code_ext: " + ss.str() );
		}

		// standard version
		if(leader.is_ddr)
		{
			ss << std::setw( 1 ) << leader.version;
		}
		else
		{
			ss << std::setw( 1 ) << " ";
		}
		if(9 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at standard version: " + ss.str() );
		}

		// application indicator
		if(leader.is_ddr)
		{
			ss << std::setw( 1 ) << leader.app_ind;
		}
		else
		{
			ss << std::setw( 1 ) << " ";
		}
		if(10 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at app_ind: " + ss.str() );
		}

		// field control len
		if(leader.is_ddr)
		{
			ss << std::setw( 2 ) << leader.field_control_len;
		}
		else
		{
			ss << std::setw( 2 ) << "  ";
		}
		if(12 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at field_control_len: " + ss.str() );
		}

		// area offset
		ss << std::setw( 5 ) << leader.area_offset;
		if(17 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at area_offset: " + ss.str() );
		}

		// extended character set
		if(leader.is_ddr)
		{
			ss << std::setw( 3 ) << leader.ext_char_set;
		}
		else
		{
			ss << std::setw( 3 ) << "   ";
		}
		if(20 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at ext_char_set: " + ss.str() );
		}

		// field length size
		ss << std::setw( 1 ) << ( unsigned ) leader.field_len_sz;
		if(21 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at field_len_sz: " + ss.str() );
		}

		// field position size
		ss << std::setw( 1 ) << ( unsigned ) leader.field_pos_sz;
		if(22 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at field_pos_sz: " + ss.str() );
		}

		// reserved
		ss << std::setw( 1 ) << ( unsigned ) leader.reserved;
		if(23 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at reserved: " + ss.str() );
		}

		// field tag size
		ss << std::setw( 1 ) << ( unsigned ) leader.field_tag_sz;
		if(24 != ss.tellp())
		{
			throw std::runtime_error( "invalid leader size at field_tag_sz: " + ss.str() );
		}

		// std::cout << ss.tellp() << std::endl;
		return ss.str();

	}

}  // hydroffice namespace