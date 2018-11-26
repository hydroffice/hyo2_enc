/// \file s57file_dumper.cpp
/// \brief HydrOffice S57 File dumper
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>

#include "s57/interface/s57file_dumper.h"
#include "s57/data/s57blob.h"

#include "iso8211/interface/ddr_parser.h"
#include "iso8211/interface/dr_parser.h"
#include "iso8211/interface/helper.h"

#include "iso8211/data/dr.h"
#include "iso8211/data/rr.h"
#include "iso8211/data/structs.h"


namespace hyo {

	void S57FileDumper::write()
	{
		this->_set_ddr();
		this->_dump_10();
		this->_dump_20();
		this->_dump_110();
		this->_dump_120();
		this->_dump_130();
		this->_dump_100();

		this->iso.set_output_ddf( this->ddf );
		this->iso.write();
	}

	void S57FileDumper::_set_ddr()
	{
		// create a Ddr by processing a default S57 Ddr blob
		DdrParser ddr_parser;
		std::string ddr_blob = blob_from_hex_string( s57_ddr_blob );  // ddr
		ddr_parser.set_blob( &ddr_blob, ddr_blob.size() );
		ddr_parser.set_ddr( &this->ddf.ddr );
		ddr_parser.parse();

		// std::cout << "\nddr:\n" << this->ddf.ddr.info() << std::endl;
	}

	void S57FileDumper::_dump_10()
	{
		for(int i = 0; i < int(this->s57file.rec01s.size()); ++i)
		{
			S57Record01& rec = this->s57file.rec01s[i];
			// std::cout << "rec01: " << rec.name << std::endl;

			// create a Dr by processing a default S57 Dr blob
			DrParser dr_parser;
			Dr dr;
			Rr rr;
			std::string dr_blob = blob_from_hex_string( s57_rec01_blob );  // dr rec01
			dr_parser.set_blob( &dr_blob, 0, dr_blob.size() );
			dr_parser.set_ddr( &this->ddf.ddr );
			dr_parser.set_dr( &dr );
			dr_parser.set_rr( &rr );
			dr_parser.parse( 0 );

			// std::cout << "dr:\n" << dr.info() << std::endl;

			// update values
			for(int j = 0; j < int(dr.uda.entries.size()); ++j)
			{
				UdaEntry& ent = dr.uda.entries[j];
				if(ent.tag == "0001")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
					this->_counter++;
				}
				else if(ent.tag == "DSID")
				{
					// std::cout << "field: " << ent.tag << std::endl;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.dsid.rcnm;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = i + 1;  // the number of current record
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value = rec.dsid.expp;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.dsid.intu;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[4] )->value = rec.dsid.dsnm;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[5] )->value = rec.dsid.edtn;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[6] )->value = rec.dsid.updn;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[7] )->value = rec.dsid.uadt;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[8] )->value = rec.dsid.isdt;
					std::tr1::dynamic_pointer_cast<UdaSFDouble>( ent.subfields[9] )->value = rec.dsid.sted;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[10] )->value = rec.dsid.prsp;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[11] )->value = rec.dsid.psdn;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[12] )->value = rec.dsid.pred;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[13] )->value = rec.dsid.prof;
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[14] )->value = rec.dsid.agen;
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[15] )->value = rec.dsid.comt;
				}
				else if(ent.tag == "DSSI")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.dssi.dstr;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[1] )->value = rec.dssi.aall;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value = rec.dssi.nall;
					// count the different types of features (meta, carto, geo, collection)
					uint32_t nomr = 0;
					uint32_t nocr = 0;
					uint32_t nogr = 0;
					uint32_t nolr = 0;
					for(int ii = 0; ii < int(this->s57file.rec10s.size()); ++ii)
					{
						S57Record10& rec = this->s57file.rec10s[ii];
						if((rec.frid.objl >= 300) && ( rec.frid.objl < 400 ))  // meta
						{
							nomr++;
						}
						else if(( rec.frid.objl >= 400 ) && ( rec.frid.objl < 500 ))  // collection
						{
							nolr++;
						}
						else if(( rec.frid.objl >= 500 ) && ( rec.frid.objl < 600 ))  // carto
						{
							nocr++;
						}
						else  // assumed geo
						{
							nogr++;
						}
					}
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[3] )->value = nomr;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[4] )->value = nocr;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[5] )->value = nogr;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[6] )->value = nolr;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[7] )->value = static_cast<uint32_t>( this->s57file.rec11s.size() );
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[8] )->value = static_cast<uint32_t>( this->s57file.rec12s.size() );
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[9] )->value = static_cast<uint32_t>( this->s57file.rec13s.size() );
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[10] )->value = static_cast<uint32_t>( this->s57file.rec14s.size() );
				}
				else
				{
					std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
				}
			}

			this->ddf.drs.push_back( dr );
		}
	}

	void S57FileDumper::_dump_20()
	{
		for(int i = 0; i < int(this->s57file.rec02s.size()); ++i)
		{
			S57Record02& rec = this->s57file.rec02s[i];
			// std::cout << "rec02: " << rec.name << std::endl;

			// create a Dr by processing a default S57 Dr blob
			DrParser dr_parser;
			Dr dr;
			Rr rr;
			std::string dr_blob = blob_from_hex_string( s57_rec02_blob );  // dr rec02
			dr_parser.set_blob( &dr_blob, 0, dr_blob.size() );
			dr_parser.set_ddr( &this->ddf.ddr );
			dr_parser.set_dr( &dr );
			dr_parser.set_rr( &rr );
			dr_parser.parse( 0 );

			// std::cout << "dr:\n" << dr.info() << std::endl;

			// update values
			for(int j = 0; j < int(dr.uda.entries.size()); ++j)
			{
				UdaEntry& ent = dr.uda.entries[j];
				if(ent.tag == "0001")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
					this->_counter++;
				}
				else if(ent.tag == "DSPM")
				{
					// std::cout << "field: " << ent.tag << std::endl;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.dspm.rcnm;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = i + 1;  // the number of current record
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value = rec.dspm.hdat;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.dspm.vdat;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[4] )->value = rec.dspm.sdat;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[5] )->value = rec.dspm.cscl;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[6] )->value = rec.dspm.duni;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[7] )->value = rec.dspm.huni;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[8] )->value = rec.dspm.puni;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[9] )->value = rec.dspm.coun;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[10] )->value = rec.dspm.comf;
					this->comf = static_cast<double>( rec.dspm.comf );
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[11] )->value = rec.dspm.somf;
					this->somf = static_cast<double>( rec.dspm.somf );
					std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[12] )->value = rec.dspm.comt;
				}
				else
				{
					std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
				}
			}

			this->ddf.drs.push_back( dr );
		}
	}

	void S57FileDumper::_dump_100() 
	{
		for(int i = 0; i < int(this->s57file.rec10s.size()); ++i)
		{
			S57Record10& rec = this->s57file.rec10s[i];
			// std::cout << "rec10: " << rec.name << std::endl;

			// create a Dr by processing a default S57 Dr blob
			DrParser dr_parser;
			Dr dr;
			Rr rr;
			std::string dr_blob = blob_from_hex_string( s57_rec10_blob );  // dr rec11
			dr_parser.set_blob( &dr_blob, 0, dr_blob.size() );
			dr_parser.set_ddr( &this->ddf.ddr );
			dr_parser.set_dr( &dr );
			dr_parser.set_rr( &rr );
			dr_parser.parse( 0 );

			// std::cout << "dr:\n" << dr.info() << std::endl;

			// update values
			for(int j = 0; j < int(dr.uda.entries.size()); ++j)
			{
				UdaEntry& ent = dr.uda.entries[j];
				// std::cout << "tag: " << ent.tag << std::endl;

				if(ent.tag == "0001")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
					this->_counter++;
				}
				else if(ent.tag == "FRID")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.frid.rcnm;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = rec.frid.rcid;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value = rec.frid.prim;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.frid.grup;
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[4] )->value = rec.frid.objl;
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[5] )->value = rec.frid.rver;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[6] )->value = rec.frid.ruin;
				}
				else if(ent.tag == "FOID")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = rec.foid.agen;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = rec.foid.fidn;
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value = rec.foid.fids;
				}
				else if(ent.tag == "ATTF")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.attf.attl.size() );
					for(int ii = 0; ii < static_cast<int>( rec.attf.attl.size() ); ii++)
					{
						pUdaSFUInt16 p_attl( new UdaSFUInt16 );
						p_attl->value = rec.attf.attl[ii];
						ent.subfields.push_back( p_attl );

						pUdaSFString p_atvl( new UdaSFString );
						p_atvl->value = rec.attf.atvl[ii];
						ent.subfields.push_back( p_atvl );
					}
				}
				else if(ent.tag == "NATF")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.natf.attl.size() );
					for(int ii = 0; ii < static_cast<int>( rec.natf.attl.size() ); ii++)
					{
						pUdaSFUInt16 p_attl( new UdaSFUInt16 );
						p_attl->value = rec.natf.attl[ii];
						ent.subfields.push_back( p_attl );

						pUdaSFString p_atvl( new UdaSFString );
						p_atvl->value = rec.natf.atvl[ii];
						ent.subfields.push_back( p_atvl );
					}
				}
				else if(ent.tag == "FFPT")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.ffpt.size() );
					for(int ii = 0; ii < static_cast<int>( rec.ffpt.size() ); ii++)
					{
						pUdaSFBytes p_name( new UdaSFBytes );
						p_name->value = cast_uint16_to_bytes( rec.ffpt[ii].agen, true ) + cast_uint32_to_bytes( rec.ffpt[ii].fidn, true ) + cast_uint16_to_bytes( rec.ffpt[ii].fids, true );
						ent.subfields.push_back( p_name );

						pUdaSFUInt8 p_rind( new UdaSFUInt8 );
						p_rind->value = rec.ffpt[ii].rind;
						ent.subfields.push_back( p_rind );

						pUdaSFString p_comt( new UdaSFString );
						p_comt->value = rec.ffpt[ii].comt;
						ent.subfields.push_back( p_comt );
					}
				}
				else if(ent.tag == "FSPT")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.fspt.size() );
					// std::cout << "fspt size: " << rec.fspt.size() << std::endl;

					for(int ii = 0; ii < static_cast<int>( rec.fspt.size() ); ii++)
					{
						pUdaSFBytes p_name( new UdaSFBytes );
						p_name->value = cast_uint8_to_bytes(rec.fspt[ii].rcnm, true) + cast_uint32_to_bytes( rec.fspt[ii].rcid, true );
						ent.subfields.push_back( p_name );

						pUdaSFUInt8 p_ornt( new UdaSFUInt8 );
						p_ornt->value = rec.fspt[ii].ornt;
						ent.subfields.push_back( p_ornt );

						pUdaSFUInt8 p_usag( new UdaSFUInt8 );
						p_usag->value = rec.fspt[ii].usag;
						ent.subfields.push_back( p_usag );

						pUdaSFUInt8 p_mask( new UdaSFUInt8 );
						p_mask->value = rec.fspt[ii].mask;
						ent.subfields.push_back( p_mask );

					}
				}
				else
				{
					std::cout << "Warning: not implemented field " << ent.tag << " at record #" << i << std::endl;
				}
			}

			this->ddf.drs.push_back( dr );
		}
	}

	void S57FileDumper::_dump_110()
	{
		for(int i = 0; i < int(this->s57file.rec11s.size()); ++i)
		{
			S57Record11& rec = this->s57file.rec11s[i];
			// std::cout << "rec11: " << rec.name << std::endl;

			// create a Dr by processing a default S57 Dr blob
			DrParser dr_parser;
			Dr dr;
			Rr rr;
			std::string dr_blob;
			if(rec.sg3d.geo3s.size())  // check if soundings
			{
				dr_blob = blob_from_hex_string( s57_rec11_soundings_blob );  // dr rec11 soundings
			}
			else
			{
				dr_blob = blob_from_hex_string( s57_rec11_blob );  // dr rec11
			}
			dr_parser.set_blob( &dr_blob, 0, dr_blob.size() );
			dr_parser.set_ddr( &this->ddf.ddr );
			dr_parser.set_dr( &dr );
			dr_parser.set_rr( &rr );
			dr_parser.parse( 0 );

			// std::cout << "dr:\n" << dr.info() << std::endl;

			// update values
			for(int j = 0; j < int(dr.uda.entries.size()); ++j)
			{
				UdaEntry& ent = dr.uda.entries[j];
				//std::cout << "tag: " << ent.tag << std::endl;

				if(ent.tag == "0001")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
					this->_counter++;
				}
				else if(ent.tag == "VRID")
				{
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.vrid.rcnm;
					std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = rec.vrid.rcid;
					std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value = rec.vrid.rver;
					std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.vrid.ruin;
				}
				else if(ent.tag == "ATTV")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>(rec.attv.attl.size());
					for(int ii = 0; ii < static_cast<int>( rec.attv.attl.size() ); ii++)
					{
						pUdaSFUInt16 p_attl( new UdaSFUInt16 );
						p_attl->value = rec.attv.attl[ii];
						ent.subfields.push_back( p_attl );

						pUdaSFString p_atvl( new UdaSFString );
						p_atvl->value = rec.attv.atvl[ii];
						ent.subfields.push_back( p_atvl );
					}
				}
				else if(ent.tag == "SG2D")
				{
					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.sg2d.geo2s.size() );
					for(int ii = 0; ii < static_cast<int>( rec.sg2d.geo2s.size() ); ii++)
					{
						pUdaSFInt32 p_x( new UdaSFInt32 );
						p_x->value = static_cast<int32_t>(rec.sg2d.geo2s[ii].get<1>() * this->comf);
						ent.subfields.push_back( p_x );

						pUdaSFInt32 p_y( new UdaSFInt32 );
						p_y->value = static_cast<int32_t>( rec.sg2d.geo2s[ii].get<0>() * this->comf );
						ent.subfields.push_back( p_y );
					}
				}
				else if(ent.tag == "SG3D")
				{
					// std::cout << "sg3d: " << rec.sg3d.geo3s.size() << std::endl;

					ent.subfields.clear();
					ent.repetitions = static_cast<int>( rec.sg3d.geo3s.size() );
					for(int ii = 0; ii < static_cast<int>( rec.sg3d.geo3s.size() ); ii++)
					{
						pUdaSFInt32 p_x( new UdaSFInt32 );
						p_x->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<1>() * this->comf );
						ent.subfields.push_back( p_x );

						pUdaSFInt32 p_y( new UdaSFInt32 );
						p_y->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<0>() * this->comf );
						ent.subfields.push_back( p_y );

						pUdaSFInt32 p_z( new UdaSFInt32 );
						p_z->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<2>() * this->somf );
						ent.subfields.push_back( p_z );
					}
				}
				else
				{
					std::cout << "Warning: rec11 > not implemented field " << ent.tag << " at record #" << i << std::endl;
				}
			}

			this->ddf.drs.push_back( dr );
		}
	}

	void S57FileDumper::_dump_120()
	{
		for(int i = 0; i < int(this->s57file.rec12s.size()); ++i)
		{
			S57Record12& rec = this->s57file.rec12s[i];
			// std::cout << "rec12: " << rec.name << std::endl;

            // create a Dr by processing a default S57 Dr blob
            DrParser dr_parser;
            Dr dr;
            Rr rr;
            std::string dr_blob;
            if(rec.sg3d.geo3s.size())  // check if soundings
            {
                dr_blob = blob_from_hex_string( s57_rec11_soundings_blob );  // dr rec11 soundings
                std::cout << "warning: rec11 soundings on rec12: " << rec.name << std::endl;
            }
            else
            {
                dr_blob = blob_from_hex_string( s57_rec12_blob );  // dr rec12
            }
            dr_parser.set_blob( &dr_blob, 0, dr_blob.size() );
            dr_parser.set_ddr( &this->ddf.ddr );
            dr_parser.set_dr( &dr );
            dr_parser.set_rr( &rr );
            dr_parser.parse( 0 );

            // std::cout << "dr:\n" << dr.info() << std::endl;

            // update values
            for(int j = 0; j < int(dr.uda.entries.size()); ++j)
            {
                UdaEntry& ent = dr.uda.entries[j];
                //std::cout << "tag: " << ent.tag << std::endl;

                if(ent.tag == "0001")
                {
                    std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
                    this->_counter++;
                }
                else if(ent.tag == "VRID")
                {
                    std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.vrid.rcnm;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = rec.vrid.rcid;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value = rec.vrid.rver;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.vrid.ruin;
                }
                else if(ent.tag == "ATTV")
                {
                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.attv.attl.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.attv.attl.size() ); ii++)
                    {
                        pUdaSFUInt16 p_attl( new UdaSFUInt16 );
                        p_attl->value = rec.attv.attl[ii];
                        ent.subfields.push_back( p_attl );

                        pUdaSFString p_atvl( new UdaSFString );
                        p_atvl->value = rec.attv.atvl[ii];
                        ent.subfields.push_back( p_atvl );
                    }
                }
                else if(ent.tag == "SG2D")
                {
                    // std::cout << "sg2d: " << rec.sg2d.geo2s.size() << std::endl;

                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.sg2d.geo2s.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.sg2d.geo2s.size() ); ii++)
                    {
                        pUdaSFInt32 p_x( new UdaSFInt32 );
                        p_x->value = static_cast<int32_t>( rec.sg2d.geo2s[ii].get<1>() * this->comf );
                        ent.subfields.push_back( p_x );

                        pUdaSFInt32 p_y( new UdaSFInt32 );
                        p_y->value = static_cast<int32_t>( rec.sg2d.geo2s[ii].get<0>() * this->comf );
                        ent.subfields.push_back( p_y );
                    }
                }
                else if(ent.tag == "SG3D")
                {
                    // std::cout << "sg3d: " << rec.sg3d.geo3s.size() << std::endl;

                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.sg3d.geo3s.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.sg3d.geo3s.size() ); ii++)
                    {
                        pUdaSFInt32 p_x( new UdaSFInt32 );
                        p_x->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<1>() * this->comf );
                        ent.subfields.push_back( p_x );

                        pUdaSFInt32 p_y( new UdaSFInt32 );
                        p_y->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<0>() * this->comf );
                        ent.subfields.push_back( p_y );

                        pUdaSFInt32 p_z( new UdaSFInt32 );
                        p_z->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<2>() * this->somf );
                        ent.subfields.push_back( p_z );
                    }
                }
                else
                {
                    std::cout << "Warning: rec12 > not implemented field " << ent.tag << " at record #" << i << std::endl;
                }
            }

            this->ddf.drs.push_back( dr );
		}
	}

	void S57FileDumper::_dump_130()
	{
		for(int i = 0; i < int(this->s57file.rec13s.size()); ++i)
		{
			S57Record13& rec = this->s57file.rec13s[i];
			// std::cout << "\nrec13: " << rec.name << std::endl;

            // create a Dr by processing a default S57 Dr blob
            DrParser dr_parser;
            Dr dr;
            Rr rr;
            std::string dr_blob;
            if(rec.sg3d.geo3s.size())  // check if soundings
            {
                dr_blob = blob_from_hex_string( s57_rec11_soundings_blob );  // dr rec11 soundings
                std::cout << "warning: rec11 soundings on rec13: " << rec.name << std::endl;
            }
            else
            {
				if (rec.sg2d.geo2s.size())  // check if has nodes
				{
					dr_blob = blob_from_hex_string( s57_rec13_blob );  // dr rec13
				}
				else
				{
					dr_blob = blob_from_hex_string(s57_rec13_blob_no_sg2d);  // dr rec13
				}
            }

			dr_parser.set_blob(&dr_blob, 0, dr_blob.size());

            dr_parser.set_ddr( &this->ddf.ddr );
            dr_parser.set_dr( &dr );
            dr_parser.set_rr( &rr );
            dr_parser.parse( 0 );

            // std::cout << "dr.uda:\n" << dr.uda.info() << std::endl;

            // update values
            for(int j = 0; j < int(dr.uda.entries.size()); ++j)
            {
                UdaEntry& ent = dr.uda.entries[j];
				// std::cout << "tag: " << ent.tag << std::endl;

                if(ent.tag == "0001")
                {
                    std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value = this->_counter;
                    this->_counter++;
                }
                else if(ent.tag == "VRID")
                {
                    std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value = rec.vrid.rcnm;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value = rec.vrid.rcid;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value = rec.vrid.rver;
                    std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value = rec.vrid.ruin;
                }
                else if(ent.tag == "VRPT")
                {
                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.vrpt.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.vrpt.size() ); ii++)
                    {

                        pUdaSFBytes p_name( new UdaSFBytes );
                        p_name->value = cast_uint8_to_bytes( rec.vrpt[ii].rcnm, true ) + cast_uint32_to_bytes( rec.vrpt[ii].rcid, true );
                        ent.subfields.push_back( p_name );

                        pUdaSFUInt8 p_ornt( new UdaSFUInt8 );
                        p_ornt->value = rec.vrpt[ii].ornt;
                        ent.subfields.push_back( p_ornt );

                        pUdaSFUInt8 p_usag( new UdaSFUInt8 );
                        p_usag->value = rec.vrpt[ii].usag;
                        ent.subfields.push_back( p_usag );

                        pUdaSFUInt8 p_topi( new UdaSFUInt8 );
                        p_topi->value = rec.vrpt[ii].topi;
                        ent.subfields.push_back( p_topi );

                        pUdaSFUInt8 p_mask( new UdaSFUInt8 );
                        p_mask->value = rec.vrpt[ii].mask;
                        ent.subfields.push_back( p_mask );

                    }
                }
                else if(ent.tag == "ATTV")
                {
                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.attv.attl.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.attv.attl.size() ); ii++)
                    {
                        pUdaSFUInt16 p_attl( new UdaSFUInt16 );
                        p_attl->value = rec.attv.attl[ii];
                        ent.subfields.push_back( p_attl );

                        pUdaSFString p_atvl( new UdaSFString );
                        p_atvl->value = rec.attv.atvl[ii];
                        ent.subfields.push_back( p_atvl );
                    }
                }
                else if(ent.tag == "SG2D")
                {
                    // std::cout << "sg2d: " << rec.sg2d.geo2s.size() << std::endl;

                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.sg2d.geo2s.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.sg2d.geo2s.size() ); ii++)
                    {
                        pUdaSFInt32 p_x( new UdaSFInt32 );
                        p_x->value = static_cast<int32_t>( rec.sg2d.geo2s[ii].get<1>() * this->comf );
                        ent.subfields.push_back( p_x );

                        pUdaSFInt32 p_y( new UdaSFInt32 );
                        p_y->value = static_cast<int32_t>( rec.sg2d.geo2s[ii].get<0>() * this->comf );
                        ent.subfields.push_back( p_y );
                    }
                }
                else if(ent.tag == "SG3D")
                {
                    // std::cout << "sg3d: " << rec.sg3d.geo3s.size() << std::endl;

                    ent.subfields.clear();
                    ent.repetitions = static_cast<int>( rec.sg3d.geo3s.size() );
                    for(int ii = 0; ii < static_cast<int>( rec.sg3d.geo3s.size() ); ii++)
                    {
                        pUdaSFInt32 p_x( new UdaSFInt32 );
                        p_x->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<1>() * this->comf );
                        ent.subfields.push_back( p_x );

                        pUdaSFInt32 p_y( new UdaSFInt32 );
                        p_y->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<0>() * this->comf );
                        ent.subfields.push_back( p_y );

                        pUdaSFInt32 p_z( new UdaSFInt32 );
                        p_z->value = static_cast<int32_t>( rec.sg3d.geo3s[ii].get<2>() * this->somf );
                        ent.subfields.push_back( p_z );
                    }
                }
                else
                {
                    std::cout << "Warning: rec13 > not implemented field " << ent.tag << " at record #" << i << std::endl;
                }
            }

            this->ddf.drs.push_back( dr );
		}
	}

}  // hydroffice namespace