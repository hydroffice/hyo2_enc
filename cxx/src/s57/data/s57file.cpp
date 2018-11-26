/// \file s57file.cpp
/// \brief HydrOffice S57 file
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include "s57/data/s57file.h"

#include <sstream>


namespace hyo {

	S57File::~S57File() {}

	void S57File::validate()
	{
		this->is_valid = true;
	}

	bool S57File::rec10s_has_ffpt( FFPT ffpt )
	{
		std::vector<S57Record10>::iterator it = this->rec10s.begin();
		std::vector<S57Record10>::iterator it_end = this->rec10s.end();
		for(it; it != it_end; it++)
		{
			if(( ffpt.agen == it->foid.agen ) && ( ffpt.fidn == it->foid.fidn ) && ( ffpt.fids == it->foid.fids ))
			{
				return true;
			}
		}
		return false;
	}

	S57Record10 S57File::get_rec10( FFPT ffpt )
	{
		std::vector<S57Record10>::iterator it = this->rec10s.begin();
		std::vector<S57Record10>::iterator it_end = this->rec10s.end();
		for(it; it != it_end; it++)
		{
			if(( ffpt.agen == it->foid.agen ) && ( ffpt.fidn == it->foid.fidn ) && ( ffpt.fids == it->foid.fids ))
			{
				return *it;
			}
		}
		throw std::runtime_error( "unable to find rec10 with FFPT FIDN " + ffpt.fidn );
	}

	bool S57File::rec11s_has_rcid( uint32_t rcid )
	{
		std::vector<S57Record11>::iterator it = this->rec11s.begin();
		std::vector<S57Record11>::iterator it_end = this->rec11s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return true;
			}
		}
		return false;
	}

	S57Record11 S57File::get_rec11( uint32_t rcid )
	{
		std::vector<S57Record11>::iterator it = this->rec11s.begin();
		std::vector<S57Record11>::iterator it_end = this->rec11s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return *it;
			}
		}
		throw std::runtime_error( "unable to find rec11 #" + rcid );
	}

	bool S57File::rec12s_has_rcid( uint32_t rcid )
	{
		std::vector<S57Record12>::iterator it = this->rec12s.begin();
		std::vector<S57Record12>::iterator it_end = this->rec12s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return true;
			}
		}
		return false;
	}

	S57Record12 S57File::get_rec12( uint32_t rcid )
	{
		std::vector<S57Record12>::iterator it = this->rec12s.begin();
		std::vector<S57Record12>::iterator it_end = this->rec12s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return *it;
			}
		}
		throw std::runtime_error( "unable to find rec12 #" + rcid );
	}

	bool S57File::rec13s_has_rcid( uint32_t rcid )
	{
		std::vector<S57Record13>::iterator it = this->rec13s.begin();
		std::vector<S57Record13>::iterator it_end = this->rec13s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return true;
			}
		}
		return false;
	}

	S57Record13 S57File::get_rec13( uint32_t rcid )
	{
		std::vector<S57Record13>::iterator it = this->rec13s.begin();
		std::vector<S57Record13>::iterator it_end = this->rec13s.end();
		for(it; it != it_end; it++)
		{
			if(it->vrid.rcid == rcid)
			{
				return *it;
			}
		}
		throw std::runtime_error( "unable to find rec13 #" + rcid );
	}

	bool S57File::rec14s_has_rcid( uint32_t rcid )
	{
		std::vector<S57Record14>::iterator it = this->rec14s.begin();
		std::vector<S57Record14>::iterator it_end = this->rec14s.end();
		for(it; it != it_end; it++)
		{
			//if(it->vrid.rcid == rcid)
			//{
			//	return true;
			//}
		}
		return false;
	}

	S57Record14 S57File::get_rec14( uint32_t rcid )
	{
		std::vector<S57Record14>::iterator it = this->rec14s.begin();
		std::vector<S57Record14>::iterator it_end = this->rec14s.end();
		for(it; it != it_end; it++)
		{
			//if(it->vrid.rcid == rcid)
			//{
			//	return *it;
			//}
		}
		throw std::runtime_error( "unable to find rec14 #" + rcid );
	}

	std::string S57File::info()
	{
		std::stringstream ss;

		ss << "<S57File>" << std::endl;
		ss << "  [valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << "  <#010 - " << S57Dicts::get_RCNM( 10 ) << " records: " << this->rec01s.size() << ">" << std::endl;
		ss << "  <#020 - " << S57Dicts::get_RCNM( 20 ) << " records: " << this->rec02s.size() << ">" << std::endl;
		ss << "  <#030 - " << S57Dicts::get_RCNM( 30 ) << " records: " << this->rec03s.size() << ">" << std::endl;
		ss << "  <#040 - " << S57Dicts::get_RCNM( 40 ) << " records: " << this->rec04s.size() << ">" << std::endl;
		ss << "  <#050 - " << S57Dicts::get_RCNM( 50 ) << " records: " << this->rec05s.size() << ">" << std::endl;
		ss << "  <#060 - " << S57Dicts::get_RCNM( 60 ) << " records: " << this->rec06s.size() << ">" << std::endl;
		ss << "  <#070 - " << S57Dicts::get_RCNM( 70 ) << " records: " << this->rec07s.size() << ">" << std::endl;
		ss << "  <#080 - " << S57Dicts::get_RCNM( 80 ) << " records: " << this->rec08s.size() << ">" << std::endl;
		ss << "  <#090 - " << S57Dicts::get_RCNM( 90 ) << " records: " << this->rec09s.size() << ">" << std::endl;
		ss << "  <#100 - " << S57Dicts::get_RCNM( 100 ) << " records: " << this->rec10s.size() << ">" << std::endl;
		ss << "  <#110 - " << S57Dicts::get_RCNM( 110 ) << " records: " << this->rec11s.size() << ">" << std::endl;
		ss << "  <#120 - " << S57Dicts::get_RCNM( 120 ) << " records: " << this->rec12s.size() << ">" << std::endl;
		ss << "  <#130 - " << S57Dicts::get_RCNM( 130 ) << " records: " << this->rec13s.size() << ">" << std::endl;
		ss << "  <#140 - " << S57Dicts::get_RCNM( 140 ) << " records: " << this->rec14s.size() << ">" << std::endl;

		return ss.str();
	}

}  // hydroffice namespace