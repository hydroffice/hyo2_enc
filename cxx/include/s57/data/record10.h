/// \file record10.h
/// \brief HydrOffice S57 record 10
/// \author: gmasetti@ccom.unh.edu

#ifndef _HYDROFFICE_S57_RECORD_10_H_
#define _HYDROFFICE_S57_RECORD_10_H_

#include <vector>
#include <string>
#include "s57/data/record.h"
#include "s57/data/fspt.h"

namespace hyo {

	class S57Record10 : public S57Record
	{
	public:
		S57Record10();
		void validate();

		uint16_t code();
		std::string acronym();
		std::string label();
		std::vector<uint16_t> attributes_codes();
		std::vector<std::string> attributes_acronyms();
		std::vector<std::string> attributes_names();
		std::vector<std::string> attributes_values();
		const geo2* find_node_geo2(int rcnm, int rcid) const;
		std::vector<geo2> point_geo2s();
		std::vector<geo3> point_geo3s();
		std::vector<geo2> edge_geo2s(int fspt_index, int rec13_index);
		std::vector<geo2> line_geo2s();
		std::vector<geo2> area_geo2s();
		std::vector<geo2> geometry_geo2s();
		std::vector<geo3> geometry_geo3s();
		uint8_t prim();
		std::vector<geo2> xys();
		geo3 centroid_geo3s();
		geo2 centroid_geo2s();

		// debugging
		std::string info( int spaces = 0 );

		FRID frid;
		FOID foid;
		ATTF attf;
		NATF natf;
		std::vector<FFPT> ffpt;
		std::vector<FSPT> fspt;
	};

}

#endif