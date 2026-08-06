/// \file record10.cpp
/// \brief HydrOffice S57 record 01
/// \author: gmasetti@ccom.unh.edu
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/record10.h"
#include "s57/data/s57dicts.h"


namespace hyo {

	S57Record10::S57Record10()
	{
		this->name = "Feature";
	}

	uint16_t S57Record10::code()
	{
		return this->frid.objl;
	}

	std::string S57Record10::acronym()
	{
		return S57Dicts::get_OBJL( this->frid.objl);
	}

	std::string S57Record10::label()
	{
		return S57Dicts::get_OBJLname( this->frid.objl);
	}

	void S57Record10::validate()
	{
		this->is_valid = false;

		this->_0001.validate();
		if(!this->_0001.is_valid)
		{
			return;
		}

		this->frid.validate();
		if(!this->frid.is_valid)
		{
			return;
		}

		this->foid.validate();
		if(!this->foid.is_valid)
		{
			return;
		}

		this->attf.validate();
		if(!this->attf.is_valid)
		{
			return;
		}

		this->natf.validate();
		if(!this->natf.is_valid)
		{
			return;
		}

		for(int i = 0; i < int(this->ffpt.size()); i++)
		{
			this->ffpt[i].validate();
			if(!this->ffpt[i].is_valid)
			{
				return;
			}
		}

		for(int i = 0; i < int(this->fspt.size()); i++)
		{
			this->fspt[i].validate();
			if(!this->fspt[i].is_valid)
			{
				return;
			}
		}

		this->is_valid = true;
	}

	std::vector<uint16_t> S57Record10::attributes_codes()
	{
		std::vector<uint16_t> output;

		for(int i = 0; i < int(this->attf.attl.size()); i++)
		{
			output.push_back( this->attf.attl[i] );
		}
		for(int i = 0; i < int(this->natf.attl.size()); i++)
		{
			output.push_back( this->natf.attl[i] );
		}

		return output;
	}

	std::vector<std::string> S57Record10::attributes_acronyms()
	{
		std::vector<std::string> output;

		for(int i = 0; i < int(this->attf.attl.size()); i++)
		{
			output.push_back( S57Dicts::get_ATTL( this->attf.attl[i] ) );
		}
		for(int i = 0; i < int(this->natf.attl.size()); i++)
		{
			output.push_back( S57Dicts::get_ATTL( this->natf.attl[i] ) );
		}

		return output;
	}

	std::vector<std::string> S57Record10::attributes_names()
	{
		std::vector<std::string> output;

		for(int i = 0; i < int(this->attf.attl.size()); i++)
		{
			output.push_back( S57Dicts::get_ATTLname( this->attf.attl[i] ) );
		}
		for(int i = 0; i < int(this->natf.attl.size()); i++)
		{
			output.push_back( S57Dicts::get_ATTLname( this->natf.attl[i] ) );
		}

		return output;
	}

	std::vector<std::string> S57Record10::attributes_values()
	{
		std::vector<std::string> output;

		for(int i = 0; i < int(this->attf.attl.size()); i++)
		{
			output.push_back( this->attf.atvl[i] );
		}
		for(int i = 0; i < int(this->natf.attl.size()); i++)
		{
			output.push_back( this->natf.atvl[i] );
		}

		return output;
	}

	const geo2* S57Record10::find_node_geo2(int rcnm, int rcid) const
	{
		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			for (int j = 0; j < int(this->fspt[i].rec12s.size()); ++j)
			{
				const auto& node = this->fspt[i].rec12s[j];

				if ((node.vrid.rcnm == rcnm) && (node.vrid.rcid == rcid) && !node.sg2d.geo2s.empty())
				{
					throw std::runtime_error("Connected node found: RCNM=" +	std::to_string(rcnm) + ", RCID=" + std::to_string(rcid));
					return &node.sg2d.geo2s[0];
				}
			}
		}

		return nullptr;
	}

	std::vector<geo2> S57Record10::point_geo2s()
	{
		std::vector<geo2> output;

		if (this->prim() != 1)  // 1: point
		{
			return output;
		}

		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			for (int j = 0; j < int(this->fspt[i].rec11s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec11s[j].sg2d.geo2s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec11s[j].sg2d.geo2s[ii]);
				}
			}
			for (int j = 0; j < int(this->fspt[i].rec12s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec12s[j].sg2d.geo2s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec12s[j].sg2d.geo2s[ii]);
				}
			}
		}

		return output;
	}

	std::vector<geo3> S57Record10::point_geo3s()
	{
		std::vector<geo3> output;

		if (this->prim() != 1)  // 1: point
		{
			return output;
		}

		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			for (int j = 0; j < int(this->fspt[i].rec11s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec11s[j].sg3d.geo3s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec11s[j].sg3d.geo3s[ii]);
				}
			}
		}

		return output;
	}

	std::vector<geo2> S57Record10::edge_geo2s(int fspt_index, int rec13_index)
	{
		std::vector<geo2> output;

		const auto& fspt = this->fspt[fspt_index];
		const auto& edge = fspt.rec13s[rec13_index];

		if (fspt.ornt == 1)  // 1: forward
		{
			// Beginning connected node: TOPI = 1
			for (int k = 0; k < int(edge.vrpt.size()); ++k)
			{
				if ((edge.vrpt[k].topi != 1) || (edge.vrpt[k].rcnm != 120))
				{
					continue;
				}

				const geo2* node_geo2 =	this->find_node_geo2(edge.vrpt[k].rcnm, edge.vrpt[k].rcid);

				if (node_geo2 != nullptr)
				{
					output.push_back(*node_geo2);
				}
			}

			// Intermediate coordinates
			for (int ii = 0; ii < int(edge.sg2d.geo2s.size()); ++ii)
			{
				output.push_back(edge.sg2d.geo2s[ii]);
			}

			// End connected node: TOPI = 2
			for (int k = 0; k < int(edge.vrpt.size()); ++k)
			{
				if ((edge.vrpt[k].topi != 2) || (edge.vrpt[k].rcnm != 120))
				{
					continue;
				}

				const geo2* node_geo2 = this->find_node_geo2(edge.vrpt[k].rcnm, edge.vrpt[k].rcid);

				if (node_geo2 != nullptr)
				{
					output.push_back(*node_geo2);
				}
			}
		}
		else if (fspt.ornt == 2)  // 2: reverse
		{
			// End node becomes first
			for (int k = 0; k < int(edge.vrpt.size()); ++k)
			{
				if ((edge.vrpt[k].topi != 2) || (edge.vrpt[k].rcnm != 120))
				{
					continue;
				}

				const geo2* node_geo2 = this->find_node_geo2(edge.vrpt[k].rcnm, edge.vrpt[k].rcid);

				if (node_geo2 != nullptr)
				{
					output.push_back(*node_geo2);
				}
			}

			// Intermediate coordinates reversed
			for (int ii = int(edge.sg2d.geo2s.size()) - 1; ii >= 0; --ii)
			{
				output.push_back(edge.sg2d.geo2s[ii]);
			}

			// Beginning node becomes last
			for (int k = 0; k < int(edge.vrpt.size()); ++k)
			{
				if ((edge.vrpt[k].topi != 1) || (edge.vrpt[k].rcnm != 120))
				{
					continue;
				}

				const geo2* node_geo2 = this->find_node_geo2(edge.vrpt[k].rcnm, edge.vrpt[k].rcid);

				if (node_geo2 != nullptr)
				{
					output.push_back(*node_geo2);
				}
			}
		}

		return output;
	}

	std::vector<geo2> S57Record10::line_geo2s()
	{
		std::vector<geo2> output;

		if (this->prim() != 2)  // 2: line
		{
			return output;
		}

		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			for (int j = 0; j < int(this->fspt[i].rec13s.size()); ++j)
			{
				const std::vector<geo2> edge_geo2s = this->edge_geo2s(i, j);

				if (edge_geo2s.empty())
				{
					continue;
				}

				int start_index = 0;

				// Do not duplicate the connected node between consecutive edges
				if (!output.empty() && geo2_equal(output.back(), edge_geo2s.front()))
				{
					start_index = 1;
				}

				for (int ii = start_index; ii < int(edge_geo2s.size()); ++ii)
				{
					output.push_back(edge_geo2s[ii]);
				}
			}
		}

		return output;
	}

	std::vector<geo2> S57Record10::area_geo2s()
	{
		std::vector<geo2> output;

		if (this->prim() != 3)  // 3: area
		{
			return output;
		}

		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			if ((this->fspt[i].usag != 1) &&
				(this->fspt[i].usag != 3))
			{
				continue;
			}

			for (int j = 0; j < int(this->fspt[i].rec13s.size()); ++j)
			{
				const std::vector<geo2> edge_geo2s = this->edge_geo2s(i, j);

				if (edge_geo2s.empty())
				{
					continue;
				}

				int start_index = 0;

				if (!output.empty() && geo2_equal(output.back(), edge_geo2s.front()))
				{
					start_index = 1;
				}

				for (int ii = start_index; ii < int(edge_geo2s.size()); ++ii)
				{
					output.push_back(edge_geo2s[ii]);
				}
			}
		}

		return output;
	}

	std::vector<geo2> S57Record10::geometry_geo2s()
	{
		std::vector<geo2> output;

		for (int i = 0; i < int(this->fspt.size()); ++i)
		{
			for (int j = 0; j < int(this->fspt[i].rec11s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec11s[j].sg2d.geo2s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec11s[j].sg2d.geo2s[ii]);
				}
			}
			for (int j = 0; j < int(this->fspt[i].rec12s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec12s[j].sg2d.geo2s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec12s[j].sg2d.geo2s[ii]);
				}
			}
			for (int j = 0; j < int(this->fspt[i].rec13s.size()); ++j)
			{
				for (int ii = 0; ii < int(this->fspt[i].rec13s[j].sg2d.geo2s.size()); ++ii)
				{
					output.push_back(this->fspt[i].rec13s[j].sg2d.geo2s[ii]);
				}
			}
		}

		return output;
	}

	std::vector<geo3> S57Record10::geometry_geo3s()
	{
		std::vector<geo3> output;

		for(int i = 0; i < int(this->fspt.size()); ++i)
		{
			for(int j = 0; j < int(this->fspt[i].rec11s.size()); ++j)
			{
				for(int ii = 0; ii < int(this->fspt[i].rec11s[j].sg3d.geo3s.size()); ++ii)
				{
					output.push_back( this->fspt[i].rec11s[j].sg3d.geo3s[ii] );
				}
			}
			for(int j = 0; j < int(this->fspt[i].rec12s.size()); ++j)
			{
				for(int ii = 0; ii < int(this->fspt[i].rec12s[j].sg3d.geo3s.size()); ++ii)
				{
					output.push_back( this->fspt[i].rec12s[j].sg3d.geo3s[ii] );
				}
			}
			for(int j = 0; j < int(this->fspt[i].rec13s.size()); ++j)
			{
				for(int ii = 0; ii < int(this->fspt[i].rec13s[j].sg3d.geo3s.size()); ++ii)
				{
					output.push_back( this->fspt[i].rec13s[j].sg3d.geo3s[ii] );
				}
			}
		}

		return output;
	}

	uint8_t S57Record10::prim()
	{
		return this->frid.prim;
	}

	std::vector<geo2> S57Record10::xys()
	{
		return geo_xys(this->geometry_geo2s(), this->geometry_geo3s());
	}

	// return the centroid of the feature's geo3s
	geo3 S57Record10::centroid_geo3s()
	{
		std::vector<geo3> geo3s = this->geometry_geo3s();
		if(geo3s.size() == 0)
		{
			throw std::runtime_error( "the feature has not geo3 points" );
		}
		return geo3s_centroid(geo3s);
	}

	// return the centroid of the feature's geo2s
	geo2 S57Record10::centroid_geo2s()
	{
		std::vector<geo2> geo2s = this->geometry_geo2s();
		if(geo2s.size() == 0)
		{
			throw std::runtime_error( "the feature has not geo2 points" );
		}
		return geo2s_centroid( geo2s );
	}

	std::string S57Record10::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "[REC #100]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;

		ss << std::endl;
		ss << this->_0001.info( spaces + 2);
		ss << std::endl;
		ss << this->frid.info( spaces + 2 );
		ss << std::endl;
		ss << this->foid.info( spaces + 2 );
		ss << std::endl;
		ss << this->attf.info( spaces + 2);
		ss << std::endl;
		ss << this->natf.info( spaces + 2 );

		ss << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<FFPTs [" << this->ffpt.size() << " elements]>" << std::endl;
		for(int i = 0; i < int(this->ffpt.size()); ++i)
		{
			ss << std::string( spaces + 4, ' ' ) << "[" << std::setfill( '0' ) << std::setw( 3 ) << i << "]" << std::endl;
			ss << this->ffpt[i].info( spaces + 4 );
		}

		ss << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<FSPTs [" << this->fspt.size() << " elements]>" << std::endl;
		for(int i = 0; i < int(this->fspt.size()); ++i)
		{
			ss << std::string( spaces + 4, ' ' ) << "[" << std::setfill( '0' ) << std::setw( 3 ) << i << "]" << std::endl;
			ss << this->fspt[i].info( spaces + 4 );
		}

		return ss.str();
	}

}  // hydroffice namespace