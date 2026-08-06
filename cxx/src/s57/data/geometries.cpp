/// \file geometries.cpp
/// \brief HydrOffice S57 geometries
/// \author: gmasetti@ccom.unh.edu
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/geometries.h"


namespace hyo 
{
	std::vector<geo3> make_vector_geo3( std::vector<double> x, std::vector<double> y, std::vector<double> z )
	{
		std::vector<geo3> output;

		// check
		if((x.size() != y.size()) && ( y.size() != z.size() ))
		{
			std::stringstream ss;
			ss << "Input vector sizes mismatch: " << x.size() << ", " << y.size() << ", " << z.size();
			throw std::runtime_error( ss.str() );
		}

		// populate
		for(int i = 0; i < int(x.size()); ++i)
		{
			geo3 tmp(x[i], y[i], z[i]);
			output.push_back( tmp );
		}

		return output;
	}

	std::vector<geo2> make_vector_geo2( std::vector<double> x, std::vector<double> y )
	{
		std::vector<geo2> output;

		// check
		if(x.size() != y.size())
		{
			std::stringstream ss;
			ss << "Input vector sizes mismatch: " << x.size() << "!=" << y.size();
			throw std::runtime_error( ss.str() );
		}
		
		// populate
		for(int i = 0; i < int(x.size()); ++i)
		{
			geo2 tmp( x[i], y[i] );
			output.push_back( tmp );
		}

		return output;
	}

	geo2 geo2s_centroid( std::vector<geo2> geo2s )
	{
		geo2 pnt;
		multigeo2 multi;
		double x = 0.0;
		double y = 0.0;

		for(int i = 0; i < int(geo2s.size()); ++i)
		{
			x += geo2s[i].get<0>();
			y += geo2s[i].get<1>();
		}
		if(geo2s.size() > 0)
		{
			x /= geo2s.size();
			y /= geo2s.size();
		}

		pnt.set<0>( x );
		pnt.set<1>( y );

		return pnt;
	}

	geo3 geo3s_centroid( std::vector<geo3> geo3s )
	{
		geo3 pnt;
		multigeo3 multi;
		double x = 0.0;
		double y = 0.0;
		double z = 0.0;

		for(int i = 0; i < int(geo3s.size()); ++i)
		{
			x += geo3s[i].get<0>();
			y += geo3s[i].get<1>();
			z += geo3s[i].get<2>();
		}
		if(geo3s.size() > 0)
		{
			x /= geo3s.size();
			y /= geo3s.size();
			z /= geo3s.size();
		}
		
		pnt.set<0>( x );
		pnt.set<1>( y );
		pnt.set<2>( z );

		return pnt;
	}

	std::vector<geo2> geo_xys(std::vector<geo2> geo2s, std::vector<geo3> geo3s)
	{
		std::vector<geo2> output;

		for (int i = 0; i < int(geo2s.size()); ++i)
		{
			output.push_back(geo2s[i]);
		}
		for (int i = 0; i < int(geo3s.size()); ++i)
		{
			geo2 tmp(geo3s[i].get<0>(), geo3s[i].get<1>());
			output.push_back(tmp);
		}

		return output;
	}

	double get_geo2_x( geo2& pnt ) { return pnt.get<0>(); }
	double get_geo2_y( geo2& pnt ) { return pnt.get<1>(); }
	void set_geo2_x( geo2& pnt, double value ) { pnt.set<0>( value ); }
	void set_geo2_y( geo2& pnt, double value ) { pnt.set<1>( value ); }

	double get_geo3_x( geo3& pnt ) { return pnt.get<0>(); }
	double get_geo3_y( geo3& pnt ) { return pnt.get<1>(); }
	double get_geo3_z( geo3& pnt ) { return pnt.get<2>(); }
	void set_geo3_x( geo3& pnt, double value ) { pnt.set<0>( value ); }
	void set_geo3_y( geo3& pnt, double value ) { pnt.set<1>( value ); }
	void set_geo3_z( geo3& pnt, double value ) { pnt.set<2>( value ); }

	bool geo2_equal(const geo2& a, const geo2& b)
	{
		return (bg::get<0>(a) == bg::get<0>(b)) && (bg::get<1>(a) == bg::get<1>(b));
	}

}  // hydroffice namespace