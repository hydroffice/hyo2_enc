/// \file geometries.h
/// \brief HydrOffice S57 geometries
/// \author: gmasetti@ccom.unh.edu

#ifndef _HYDROFFICE_S57_GEOMETRIES_H_
#define _HYDROFFICE_S57_GEOMETRIES_H_

#include <vector>
#include "boost/geometry.hpp"

namespace bg = boost::geometry;
namespace hyo {

	typedef bg::model::point<double, 2, bg::cs::spherical_equatorial<bg::degree>> geo2;
	typedef bg::model::point<double, 3, bg::cs::spherical_equatorial<bg::degree>> geo3;

	typedef bg::model::multi_point<geo2> multigeo2;
	typedef bg::model::multi_point<geo3> multigeo3;

	std::vector<geo3> make_vector_geo3( std::vector<double> x, std::vector<double> y, std::vector<double> z );
	std::vector<geo2> make_vector_geo2( std::vector<double> x, std::vector<double> y );

	geo2 geo2s_centroid( std::vector<geo2> geo2s );
	geo3 geo3s_centroid( std::vector<geo3> geo3s );
	std::vector<geo2> geo_xys( std::vector<geo2> geo2s, std::vector<geo3> geo3s );

	// ********* for the python bindings  ********** //

	double get_geo2_x( geo2& pnt );
	double get_geo2_y( geo2& pnt );
	void set_geo2_x( geo2& pnt, double value );
	void set_geo2_y( geo2& pnt, double value );

	double get_geo3_x( geo3& pnt );
	double get_geo3_y( geo3& pnt );
	double get_geo3_z( geo3& pnt );
	void set_geo3_x( geo3& pnt, double value );
	void set_geo3_y( geo3& pnt, double value );
	void set_geo3_z( geo3& pnt, double value );

	bool geo2_equal(const geo2& a, const geo2& b);
}

#endif