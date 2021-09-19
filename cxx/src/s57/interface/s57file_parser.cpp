/// \file s57file_parser.cpp
/// \brief HydrOffice S57 File parser
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>

#include "s57/interface/s57file_parser.h"
#include "iso8211/interface/helper.h"

namespace hyo {

	void S57FileParser::read()
	{
		// first parse the blob as ISO8211
    //std::cout << "reading iso ..." << std::endl;
		this->iso.read();
		const Ddf& ddf = this->iso.parser.ddf;
    //std::cout << "reading iso: DONE" << std::endl;

		for(int i = 0; i < int(ddf.drs.size()); i++)
		{
			// check the record name (RCNM): S57 3.1 2.2.1 table 2.2
			pUdaSFUInt8 p_uint8( std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ddf.drs[i].uda.entries[1].subfields[0] ) );
			switch(p_uint8->value)
			{
			case 10:
				_parse_10( i );
				break;

			case 20:
				_parse_20( i );
				break;

			case 30:
				_parse_30( i );
				break;

			case 40:
				_parse_40( i );
				break;

			case 50:
				_parse_50( i );
				break;

			case 60:
				_parse_60( i );
				break;

			case 70:
				_parse_70( i );
				break;

			case 80:
				_parse_80( i );
				break;

			case 90:
				_parse_90( i );
				break;

			case 100:
				_parse_100( i );
				break;

			case 110:
				_parse_110( i );
				break;

			case 120:
				_parse_120( i );
				break;

			case 130:
				_parse_130( i );
				break;

			case 140:
				_parse_140( i );
				break;

			default:
				std::cout << "Warning: unknown S57 record: " << (unsigned)p_uint8->value << std::endl;
				break;
			}

		}
		this->s57file.validate();

	}

	void S57FileParser::_parse_10( int i )
	{
		S57Record01 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "DSID")
			{
				rec.dsid.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.dsid.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.dsid.expp = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value;
				rec.dsid.intu = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
				rec.dsid.dsnm = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[4] )->value;
				rec.dsid.edtn = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[5] )->value;
				rec.dsid.updn = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[6] )->value;
				rec.dsid.uadt = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[7] )->value;
				rec.dsid.isdt = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[8] )->value;
				rec.dsid.sted = std::tr1::dynamic_pointer_cast<UdaSFDouble>( ent.subfields[9] )->value;
				rec.dsid.prsp = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[10] )->value;
				rec.dsid.psdn = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[11] )->value;
				rec.dsid.pred = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[12] )->value;
				rec.dsid.prof = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[13] )->value;
				rec.dsid.agen = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[14] )->value;
				rec.dsid.comt = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[15] )->value;
			}
			else if(ent.tag == "DSSI")
			{
				rec.dssi.dstr = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.dssi.aall = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[1] )->value;
				rec.dssi.nall = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value;
				rec.dssi.nomr = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[3] )->value;
				rec.dssi.nocr = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[4] )->value;
				rec.dssi.nogr = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[5] )->value;
				rec.dssi.nolr = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[6] )->value;
				rec.dssi.noin = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[7] )->value;
				rec.dssi.nocn = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[8] )->value;
				rec.dssi.noed = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[9] )->value;
				rec.dssi.nofa = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[10] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 1 );
		this->s57file.rec01s.push_back( rec );
	}

	void S57FileParser::_parse_20( int i )
	{
		S57Record02 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "DSPM")
			{
				rec.dspm.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.dspm.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.dspm.hdat = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value;
				rec.dspm.vdat = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
				rec.dspm.sdat = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[4] )->value;
				rec.dspm.cscl = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[5] )->value;
				rec.dspm.duni = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[6] )->value;
				rec.dspm.huni = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[7] )->value;
				rec.dspm.puni = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[8] )->value;
				rec.dspm.coun = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[9] )->value;
				rec.dspm.comf = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[10] )->value;
				this->comf = static_cast<double>( rec.dspm.comf );
				rec.dspm.somf = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[11] )->value;
				this->somf = static_cast<double>( rec.dspm.somf );
				rec.dspm.comt = std::tr1::dynamic_pointer_cast<UdaSFString>( ent.subfields[12] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 2 );
		this->s57file.rec02s.push_back( rec );
	}

	void S57FileParser::_parse_30( int i )
	{
		S57Record03 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 3 );
		this->s57file.rec03s.push_back( rec );
	}

	void S57FileParser::_parse_40( int i )
	{
		S57Record04 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 4 );
		this->s57file.rec04s.push_back( rec );
	}

	void S57FileParser::_parse_50( int i )
	{
		S57Record05 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 5 );
		this->s57file.rec05s.push_back( rec );
	}

	void S57FileParser::_parse_60( int i )
	{
		S57Record06 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 6 );
		this->s57file.rec06s.push_back( rec );
	}

	void S57FileParser::_parse_70( int i )
	{
		S57Record07 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 7 );
		this->s57file.rec07s.push_back( rec );
	}

	void S57FileParser::_parse_80( int i )
	{
		S57Record08 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 8 );
		this->s57file.rec08s.push_back( rec );
	}

	void S57FileParser::_parse_90( int i )
	{
		S57Record09 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 9 );
		this->s57file.rec09s.push_back( rec );
	}

	void S57FileParser::_parse_100( int i )
	{
		S57Record10 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "FRID")
			{
				rec.frid.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.frid.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.frid.prim = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[2] )->value;
				rec.frid.grup = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
				rec.frid.objl = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[4] )->value;
				rec.frid.rver = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[5] )->value;
				rec.frid.ruin = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[6] )->value;
			}
			else if(ent.tag == "FOID")
			{
				rec.foid.agen = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
				rec.foid.fidn = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.foid.fids = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value;
			}
			else if(ent.tag == "ATTF")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.attf.attl.push_back( std::tr1::dynamic_pointer_cast < UdaSFUInt16 > ( ent.subfields[0 + ii * 2] )->value );
					rec.attf.atvl.push_back( std::tr1::dynamic_pointer_cast < UdaSFString > ( ent.subfields[1 + ii * 2] )->value );
				}
			}
			else if(ent.tag == "NATF")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.natf.attl.push_back( std::tr1::dynamic_pointer_cast < UdaSFUInt16 > ( ent.subfields[0 + ii * 2] )->value );
					rec.natf.atvl.push_back( std::tr1::dynamic_pointer_cast < UdaSFString > ( ent.subfields[1 + ii * 2] )->value );
				}
			}
			else if(ent.tag == "FFPT")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.ffpt.push_back( FFPT() );
					std::string name_bytes = std::tr1::dynamic_pointer_cast <UdaSFBytes> ( ent.subfields[0 + ii * 3] )->value;
					rec.ffpt.back().agen = cast_bytes_to_uint16( name_bytes.substr( 0, 2 ), true );
					rec.ffpt.back().fidn = cast_bytes_to_uint32( name_bytes.substr( 2, 4 ), true );
					rec.ffpt.back().fids = cast_bytes_to_uint16( name_bytes.substr( 6 ), true );
					rec.ffpt.back().rind = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[1 + ii * 3] )->value;
					rec.ffpt.back().comt = std::tr1::dynamic_pointer_cast <UdaSFString> ( ent.subfields[2 + ii * 3] )->value;
				}
			}
			else if(ent.tag == "FSPT")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.fspt.push_back( FSPT() );
					std::string name_bytes = std::tr1::dynamic_pointer_cast <UdaSFBytes> ( ent.subfields[0 + ii * 4] )->value;
					rec.fspt.back().rcnm = cast_bytes_to_uint8( name_bytes.substr( 0, 1 ), true );
					rec.fspt.back().rcid = cast_bytes_to_uint32( name_bytes.substr( 1 ), true );
					rec.fspt.back().ornt = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[1 + ii * 4] )->value;
					rec.fspt.back().usag = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[2 + ii * 4] )->value;
					rec.fspt.back().mask = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[3 + ii * 4] )->value;
				}
			}
			else
			{
				std::cout << "Warning: not implemented field " << ent.tag << " at record #" << i << std::endl;
			}
		}
		rec.validate();

		// look for related features
		for(int i = 0; i < int(rec.ffpt.size()); i++)
		{
			if(this->s57file.rec10s_has_ffpt( rec.ffpt[i] ))
			{
				rec.ffpt[i].is_present = true;
			}
		}

		// look for geometries
		for(int i = 0; i < int(rec.fspt.size()); i++)
		{
			switch(rec.fspt[i].rcnm)
			{
			case 110:  // Isolated Node
				if(this->s57file.rec11s_has_rcid( rec.fspt[i].rcid ))
				{
					rec.fspt[i].rec11s.push_back( this->s57file.get_rec11( rec.fspt[i].rcid ) );
				}
				break;

			case 120:  // Connected Node
				if(this->s57file.rec12s_has_rcid( rec.fspt[i].rcid ))
				{
					rec.fspt[i].rec12s.push_back( this->s57file.get_rec12( rec.fspt[i].rcid ) );
				}
				break;

			case 130:  // Edge
				if(this->s57file.rec13s_has_rcid( rec.fspt[i].rcid ))
				{
					S57Record13 rec13 = this->s57file.get_rec13( rec.fspt[i].rcid );

					// the following code retrieves the first and the last node of the edge
					if(rec13.vrpt.size() != 2)
					{
						std::cout << "Warning: unexpcted number of VRPT entries for an edge: " << rec13.vrpt.size() << std::endl;
					}
					for(int ii = 0; ii < int( rec13.vrpt.size() ); ii++)
					{
						S57Record12 rec12 = this->s57file.get_rec12( rec13.vrpt[ii].rcid );
						if(rec13.vrpt[ii].topi == 1)
						{
							// std::cout << "beginning node: " << rec12.sg2d.geo2s[0].get<0>() << ", " << rec12.sg2d.geo2s[0].get<1>() << std::endl;
							rec13.sg2d.geo2s.insert( rec13.sg2d.geo2s.begin(), rec12.sg2d.geo2s[0] );
						}
						else if(rec13.vrpt[ii].topi == 2)
						{
							// std::cout << "end node: " << rec12.sg2d.geo2s[0].get<0>() << ", " << rec12.sg2d.geo2s[0].get<1>() << std::endl;
							rec13.sg2d.geo2s.push_back( rec12.sg2d.geo2s[0] );
						}
						else
						{
							std::cout << "Warning: unexpcted node an edge with TOPI: " << rec13.vrpt[ii].topi << std::endl;
						}
					}

					rec.fspt[i].rec13s.push_back( rec13 );
				}
				break;

			case 140:  // Face
				if(this->s57file.rec14s_has_rcid( rec.fspt[i].rcid ))
				{
					rec.fspt[i].rec14s.push_back( this->s57file.get_rec14( rec.fspt[i].rcid ) );
				}
				break;

			default:
				throw std::runtime_error( "unknown record name" + (unsigned)rec.fspt[i].rcnm );
			}
		}

		this->s57file.order.push_back( 10 );
		this->s57file.rec10s.push_back( rec );
	}

	void S57FileParser::_parse_110( int i )
	{
		S57Record11 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "VRID")
			{
				rec.vrid.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.vrid.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.vrid.rver = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value;
				rec.vrid.ruin = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
			}
			else if(ent.tag == "ATTV")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.attv.attl.push_back( std::tr1::dynamic_pointer_cast < UdaSFUInt16 > ( ent.subfields[0 + ii * 2] )->value );
					rec.attv.atvl.push_back( std::tr1::dynamic_pointer_cast < UdaSFString > ( ent.subfields[1 + ii * 2] )->value );
				}
			}
			else if(ent.tag == "SG2D")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.sg2d.geo2s.push_back( geo2() );
					rec.sg2d.geo2s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 2] )->value / this->comf );
					rec.sg2d.geo2s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 2] )->value / this->comf );
				}
			}
			else if(ent.tag == "SG3D")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.sg3d.geo3s.push_back( geo3() );
					rec.sg3d.geo3s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<2>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[2 + ii * 3] )->value / this->somf );
				}
			}
			else
			{
				std::cout << "Warning: not implemented field " << ent.tag << " at record #" << i << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 11 );
		this->s57file.rec11s.push_back( rec );
	}

	void S57FileParser::_parse_120( int i )
	{
		S57Record12 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "VRID")
			{
				rec.vrid.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.vrid.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.vrid.rver = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value;
				rec.vrid.ruin = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
			}
			else if(ent.tag == "ATTV")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.attv.attl.push_back( std::tr1::dynamic_pointer_cast < UdaSFUInt16 > ( ent.subfields[0 + ii * 2] )->value );
					rec.attv.atvl.push_back( std::tr1::dynamic_pointer_cast < UdaSFString > ( ent.subfields[1 + ii * 2] )->value );
				}
			}
			else if(ent.tag == "SG2D")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.sg2d.geo2s.push_back( geo2() );
					rec.sg2d.geo2s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 2] )->value / this->comf );
					rec.sg2d.geo2s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 2] )->value / this->comf );
				}
			}
			else if(ent.tag == "SG3D")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.sg3d.geo3s.push_back( geo3() );
					rec.sg3d.geo3s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<2>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[2 + ii * 3] )->value / this->somf );
				}
			}
			else
			{
				std::cout << "Warning: not implemented field " << ent.tag << " at record #" << i << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 12 );
		this->s57file.rec12s.push_back( rec );
	}

	void S57FileParser::_parse_130( int i )
	{
		S57Record13 rec;
		// std::cout << "\nrec13: " << rec.name << std::endl;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		// std::cout << "dr.uda:\n" << uda.info() << std::endl;

		// std::cout << std::endl;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			
			// std::cout << "tag: " << ent.tag << std::endl;

			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else if(ent.tag == "VRID")
			{
				rec.vrid.rcnm = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[0] )->value;
				rec.vrid.rcid = std::tr1::dynamic_pointer_cast<UdaSFUInt32>( ent.subfields[1] )->value;
				rec.vrid.rver = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[2] )->value;
				rec.vrid.ruin = std::tr1::dynamic_pointer_cast<UdaSFUInt8>( ent.subfields[3] )->value;
			}
			else if(ent.tag == "ATTV")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.attv.attl.push_back( std::tr1::dynamic_pointer_cast < UdaSFUInt16 > ( ent.subfields[0 + ii * 2] )->value );
					rec.attv.atvl.push_back( std::tr1::dynamic_pointer_cast < UdaSFString > ( ent.subfields[1 + ii * 2] )->value );
				}
			}
			else if(ent.tag == "VRPT")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.vrpt.push_back( VRPT() );
					std::string name_bytes = std::tr1::dynamic_pointer_cast <UdaSFBytes> ( ent.subfields[0 + ii * 5] )->value;
					std::string rcnm = name_bytes.substr(0, 1);
					rec.vrpt.back().rcnm = cast_bytes_to_uint8( rcnm, true );
					std::string rcid = name_bytes.substr(1);
					rec.vrpt.back().rcid = cast_bytes_to_uint32( rcid, true );
					rec.vrpt.back().ornt = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[1 + ii * 5] )->value;
					rec.vrpt.back().usag = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[2 + ii * 5] )->value;
					rec.vrpt.back().topi = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[3 + ii * 5] )->value;
					rec.vrpt.back().mask = std::tr1::dynamic_pointer_cast <UdaSFUInt8> ( ent.subfields[4 + ii * 5] )->value;
				}
			}
			else if(ent.tag == "SG2D")
			{
				// std::cout << "SG2D" << std::endl;
				
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					// std::cout << "POINT" << std::endl;

					rec.sg2d.geo2s.push_back( geo2() );
					rec.sg2d.geo2s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 2] )->value / this->comf );
					rec.sg2d.geo2s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 2] )->value / this->comf );
				}
			}
			else if(ent.tag == "SG3D")
			{
				for(int ii = 0; ii < ent.repetitions; ii++)
				{
					rec.sg3d.geo3s.push_back( geo3() );
					rec.sg3d.geo3s.back().set<0>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[1 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<1>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[0 + ii * 3] )->value / this->comf );
					rec.sg3d.geo3s.back().set<2>( std::tr1::dynamic_pointer_cast < UdaSFInt32 > ( ent.subfields[2 + ii * 3] )->value / this->somf );
				}
			}
			else
			{
				std::cout << "Warning: not implemented field " << ent.tag << " at record #" << i << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 13 );
		this->s57file.rec13s.push_back( rec );
	}

	void S57FileParser::_parse_140( int i )
	{
		S57Record14 rec;

		Uda& uda = this->iso.parser.ddf.drs[i].uda;
		for(int j = 0; j < int(uda.entries.size()); j++)
		{
			UdaEntry& ent = uda.entries[j];
			if(ent.tag == "0001")
			{
				rec._0001.id = std::tr1::dynamic_pointer_cast<UdaSFUInt16>( ent.subfields[0] )->value;
			}
			else
			{
				std::cout << "Warning: not implemented record field: " << ent.tag << std::endl;
			}
		}

		rec.validate();
		this->s57file.order.push_back( 14 );
		this->s57file.rec14s.push_back( rec );
	}


}  // hydroffice namespace