/// \file s57file_creator.cpp
/// \brief HydrOffice S57 File creator
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <string>
#include <ctime>

#include "s57/interface/s57file_creator.h"


namespace hyo {

	void S57FileCreator::init()
	{
		this->create_rec01();
		this->create_rec02();
	}

	void S57FileCreator::create_rec01()
	{
		S57Record01 rec;

		time_t rawtime;
		struct tm* timeinfo;
		char buffer[40];
		time(&rawtime);
		timeinfo = localtime(&rawtime);
		strftime(buffer, 40, "%Y%m%d", timeinfo);

		// DSID
		rec.dsid.rcnm = 10;
		rec.dsid.expp = 1;
		rec.dsid.intu = 1;
		rec.dsid.dsnm = "4U1TMP00.000";
		rec.dsid.edtn = "10";
		rec.dsid.updn = "0";
		rec.dsid.uadt = std::string(buffer);
		rec.dsid.isdt = std::string(buffer);
		rec.dsid.sted = 3.1;
		rec.dsid.prsp = 1;
		rec.dsid.psdn = "";
		rec.dsid.pred = "2.0";
		rec.dsid.prof = 1;
		rec.dsid.agen = 20318;
		rec.dsid.comt = "HydrOffice ENC";

		// DSSI
		rec.dssi.dstr = 2;
		rec.dssi.aall = 1;
		rec.dssi.nall = 1;

		rec.dssi.nomr = 0;
		rec.dssi.nocr = 0;
		rec.dssi.nogr = 0;
		rec.dssi.nolr = 0;
		rec.dssi.noin = 0;
		rec.dssi.nocn = 0;
		rec.dssi.noed = 0;
		rec.dssi.nofa = 0;

		this->s57file.rec01s.push_back( rec );
	}

	void S57FileCreator::create_rec02()
	{
		S57Record02 rec;

		// DSPM
		rec.dspm.rcnm = 20;
		rec.dspm.hdat = 2;
		rec.dspm.vdat = 16;
		rec.dspm.sdat = 12;
		rec.dspm.cscl = 1200000;
		rec.dspm.duni = 1;
		rec.dspm.huni = 1;
		rec.dspm.puni = 1;
		rec.dspm.coun = 1;
		rec.dspm.comf = 10000000;
		rec.dspm.somf = 1000;
		rec.dspm.comt = "HydrOffice ENC";

		this->s57file.rec02s.push_back( rec );
	}

	void S57FileCreator::add_soundings( std::vector<geo3>& geo3s )
	{
		// first we add the isolated node
		S57Record11 vec;
		// - VRID
		vec.vrid.rcnm = 110;
		vec.vrid.rcid = static_cast<uint32_t>(this->s57file.rec11s.size());
		vec.vrid.rver = 1;
		vec.vrid.ruin = 1;
		// - ATTV
		vec.attv.attl.clear();
		vec.attv.atvl.clear();
		// - SG2D
		vec.sg2d.geo2s.clear();
		// - SG3D
		vec.sg3d.geo3s = geo3s;

		// std::cout << "geo3s: " << vec.sg3d.geo3s.size() << std::endl;

		this->s57file.rec11s.push_back(vec);

		// then we create the feature that uses it
		S57Record10 ftr;
		// - FRID
		ftr.frid.rcnm = 100;
		ftr.frid.rcid = static_cast<uint32_t>(this->s57file.rec10s.size());
		ftr.frid.prim = 1;
		ftr.frid.grup = 2;
		ftr.frid.objl = 129;
		ftr.frid.rver = 1;
		ftr.frid.ruin = 1;
		// - FOID
		ftr.foid.agen = 20318;
		ftr.foid.fidn = static_cast<uint32_t>(this->s57file.rec10s.size()*10000 + this->s57file.rec11s.size());  // TODO: investigate a good solution for FIDN
		ftr.foid.fids = 1;
		// - ATTF
		ftr.attf.attl.clear();
		ftr.attf.atvl.clear();
		// - NATF
		ftr.natf.attl.clear();
		ftr.natf.atvl.clear();
		// - FFPTs
		ftr.ffpt.clear();
		// - FSPTs
		ftr.fspt.clear();
		FSPT fspt;
		fspt.rcnm = 110;
		fspt.rcid = static_cast<uint32_t>( this->s57file.rec11s.size() - 1 );
		fspt.ornt = 255;
		fspt.usag = 255;
		fspt.mask = 255;
		ftr.fspt.push_back( fspt );

		this->s57file.rec10s.push_back( ftr );
	}

	void S57FileCreator::add_blue_note( geo2& pnt, const std::string& note, const std::string& info )
	{
		// first we add the isolated node
		S57Record11 vec;
		// - VRID
		vec.vrid.rcnm = 110;
		vec.vrid.rcid = static_cast<uint32_t>(this->s57file.rec11s.size());
		vec.vrid.rver = 1;
		vec.vrid.ruin = 1;
		// - ATTV
		vec.attv.attl.clear();
		vec.attv.atvl.clear();
		// - SG2D
		vec.sg2d.geo2s.clear();
		vec.sg2d.geo2s.push_back( pnt );
		// - SG3D
		vec.sg3d.geo3s.clear();

		// std::cout << "geo2s: " << vec.sg2d.geo2s.size() << std::endl;

		this->s57file.rec11s.push_back( vec );

		// then we create the feature that uses it
		S57Record10 ftr;
		// - FRID
		ftr.frid.rcnm = 100;
		ftr.frid.rcid = static_cast<uint32_t>(this->s57file.rec10s.size());
		ftr.frid.prim = 1;
		ftr.frid.grup = 2;
		ftr.frid.objl = 502;
		ftr.frid.rver = 1;
		ftr.frid.ruin = 1;
		// - FOID
		ftr.foid.agen = 20318;
		ftr.foid.fidn = static_cast<uint32_t>( this->s57file.rec10s.size() * 10000 + this->s57file.rec11s.size() );  // TODO: investigate a good solution for FIDN
		ftr.foid.fids = 1;
		// - ATTF
		ftr.attf.attl.clear();
		ftr.attf.atvl.clear();
		if(!info.empty())
		{
			ftr.attf.attl.push_back( 102 );
			ftr.attf.atvl.push_back( info );
		}
		ftr.attf.attl.push_back( 300 );
		ftr.attf.atvl.push_back( note );
		// - NATF
		ftr.natf.attl.clear();
		ftr.natf.atvl.clear();
		// - FFPTs
		ftr.ffpt.clear();
		// - FSPTs
		ftr.fspt.clear();
		FSPT fspt;
		fspt.rcnm = 110;
		fspt.rcid = static_cast<uint32_t>( this->s57file.rec11s.size() - 1);
		fspt.ornt = 255;
		fspt.usag = 255;
		fspt.mask = 255;
		ftr.fspt.push_back( fspt );

		this->s57file.rec10s.push_back( ftr );
	}

	void S57FileCreator::add_tin_edge(geo2& pnt_a, geo2& pnt_b)
	{
		// first, we add the connected nodes
		
		// # A
		S57Record12 vec_a;
		// - VRID
		vec_a.vrid.rcnm = 120;
		vec_a.vrid.rcid = static_cast<uint32_t>(this->s57file.rec12s.size());
		vec_a.vrid.rver = 1;
		vec_a.vrid.ruin = 1;
		// - ATTV
		vec_a.attv.attl.clear();
		vec_a.attv.atvl.clear();
		// - SG2D
		vec_a.sg2d.geo2s.clear();
		vec_a.sg2d.geo2s.push_back(pnt_a);
		// - SG3D
		vec_a.sg3d.geo3s.clear();

		// std::cout << "geo2s: " << vec.sg2d.geo2s.size() << std::endl;

		this->s57file.rec12s.push_back(vec_a);

		// # B
		S57Record12 vec_b;
		// - VRID
		vec_b.vrid.rcnm = 120;
		vec_b.vrid.rcid = static_cast<uint32_t>(this->s57file.rec12s.size());
		vec_b.vrid.rver = 1;
		vec_b.vrid.ruin = 1;
		// - ATTV
		vec_b.attv.attl.clear();
		vec_b.attv.atvl.clear();
		// - SG2D
		vec_b.sg2d.geo2s.clear();
		vec_b.sg2d.geo2s.push_back(pnt_b);
		// - SG3D
		vec_b.sg3d.geo3s.clear();

		// std::cout << "geo2s: " << vec.sg2d.geo2s.size() << std::endl;

		this->s57file.rec12s.push_back(vec_b);

		// Create the edge
		S57Record13 edge;
		// - VRID
		edge.vrid.rcnm = 130;
		edge.vrid.rcid = static_cast<uint32_t>(this->s57file.rec13s.size());
		edge.vrid.rver = 1;
		edge.vrid.ruin = 1;
		// - ATTV
		edge.attv.attl.clear();
		edge.attv.atvl.clear();
		// - VRPT
		VRPT vrpt_a;
		vrpt_a.rcnm = 120;
		vrpt_a.rcid = static_cast<uint32_t>(this->s57file.rec12s.size() - 2);
		vrpt_a.ornt = 255;
		vrpt_a.usag = 255;
		vrpt_a.topi = 1;
		vrpt_a.mask = 255;
		edge.vrpt.push_back(vrpt_a);
		VRPT vrpt_b;
		vrpt_b.rcnm = 120;
		vrpt_b.rcid = static_cast<uint32_t>(this->s57file.rec12s.size() - 1);
		vrpt_b.ornt = 255;
		vrpt_b.usag = 255;
		vrpt_b.topi = 2;
		vrpt_b.mask = 255;
		edge.vrpt.push_back(vrpt_b);
		// - SG2D
		edge.sg2d.geo2s.clear();
		// - SG3D
		edge.sg3d.geo3s.clear();

		this->s57file.rec13s.push_back(edge);

		// then we create the feature that uses it
		S57Record10 ftr;
		// - FRID
		ftr.frid.rcnm = 100;
		ftr.frid.rcid = static_cast<uint32_t>(this->s57file.rec10s.size());
		ftr.frid.prim = 2;
		ftr.frid.grup = 2;
		ftr.frid.objl = 43;
		ftr.frid.rver = 1;
		ftr.frid.ruin = 1;
		// - FOID
		ftr.foid.agen = 20318;
		ftr.foid.fidn = static_cast<uint32_t>(this->s57file.rec10s.size() * 10000 + this->s57file.rec13s.size());  // TODO: investigate a good solution for FIDN
		ftr.foid.fids = 1;
		// - ATTF
		ftr.attf.attl.clear();
		ftr.attf.attl.push_back(174);
		ftr.attf.atvl.clear();
		ftr.attf.atvl.push_back("0");
		// - NATF
		ftr.natf.attl.clear();
		ftr.natf.atvl.clear();
		// - FFPTs
		ftr.ffpt.clear();
		// - FSPTs
		ftr.fspt.clear();
		FSPT fspt;
		fspt.rcnm = 130;
		fspt.rcid = static_cast<uint32_t>(this->s57file.rec13s.size() - 1);
		fspt.ornt = 1;
		fspt.usag = 255;
		fspt.mask = 2;
		ftr.fspt.push_back(fspt);

		this->s57file.rec10s.push_back(ftr);

	}
}  // hyo namespace