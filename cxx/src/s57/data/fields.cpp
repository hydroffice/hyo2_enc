/// \file fields.cpp
/// \brief HydrOffice S57 fields
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///
 
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

#include "s57/data/fields.h"
#include "s57/data/s57dicts.h"
#include "s57/data/helper.h"


namespace hyo {


	// 0001

	void _0001::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(this->id < 0)
		{
			std::cout << "Warning: invalid 0..1 id: " << this->id << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string _0001::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<0001>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<id: " << this->id << ">" << std::endl;

		return ss.str();
	}


	// DSID

	void DSID::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_RCNM(this->rcnm))
		{
			std::cout << "Warning: invalid RNCM: " << this->rcnm << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_EXPP( this->expp ))
		{
			std::cout << "Warning: invalid EXPP: " << this->expp << std::endl;
			return;
		}

		if( (this->sted < 1.0) || (this->sted >= 4.0) )
		{
			std::cout << "Warning: invalid STED: " << this->sted << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_PRSP( this->prsp ))
		{
			if(this->prsp == 31)  // some Caris file as 31: maybe for 3.1?
			{
				return;
			}

			std::cout << "Warning: invalid PRSP: " << unsigned(this->prsp) << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_PROF( this->prof ))
		{
			std::cout << "Warning: invalid PROF: " << unsigned(this->prof) << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_AGEN( this->agen ))
		{
			std::cout << "Warning: invalid AGEN: " << this->agen << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string DSID::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' )  << "<DSID>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<RCNM - Record Name: " << ( unsigned ) this->rcnm << "(" << S57Dicts::get_RCNM(this->rcnm) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RCID - Record Identifier Number: " << this->rcid << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<EXPP - Exchange Purpose: " << ( unsigned ) this->expp << "(" << S57Dicts::get_EXPP(this->expp) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<INTU - Intendend Usage: " << ( unsigned ) this->intu << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<DSNM - Dataset Name: " << this->dsnm << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<EDTN - Edition Number: " << this->edtn << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<UPDN - Update Number: " << this->updn << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<UADT - Update Applicate Date: " << this->uadt << "(" << format_date_string(this->uadt) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<ISDT - Issue Date: " << this->isdt << "(" << format_date_string( this->isdt ) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<STED - Edition Number of S-57: " << this->sted << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PRSP - Product Specification: " << unsigned(this->prsp) << "(" << S57Dicts::get_PRSP(this->prsp) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PSDN - Product Specification Description: " << this->psdn << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PRED - Product Specification Edition Number: " << this->pred << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PROF - Application Profile Identification: " << unsigned(this->prof) << "(" << S57Dicts::get_PROF(this->prof) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<AGEN - Producing Agency: " << this->agen << "(" << S57Dicts::get_AGEN(this->agen) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<COMT - Comment: " << this->comt << ">" << std::endl;

		return ss.str();
	}


	// DSSI

	void DSSI::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!(S57Dicts::is_valid_DSTR(this->dstr)))
		{
			std::cout << "Warning: invalid DSTR: " << this->dstr << std::endl;
		}

		this->is_valid = true;
	}

	std::string DSSI::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<DSSI>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;
		
		ss << std::string( spaces + 2, ' ' ) << "<DSTR - Data Structure: " << ( unsigned ) this->dstr << "(" << S57Dicts::get_DSTR(this->dstr) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<AALL - ATTF Lexical Level: " << ( unsigned ) this->aall << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NALL - NATF Lexical Level: " << ( unsigned ) this->nall << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOMR - Number of Meta Records: " << this->nomr << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOCR - Number of Cartographic Records: " << this->nocr << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOGR - Number of Geo Records: " << this->nogr << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOLR - Number of Collection Records: " << this->nolr << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOIN - Number of Isolated Records: " << this->noin << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOCN - Number of Connected Records: " << this->nocn << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOED - Number of Edge Records: " << this->noed << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<NOFA - Number of Face Records: " << this->nofa << ">" << std::endl;

		return ss.str();
	}


	// DSPM

	void DSPM::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_RCNM( this->rcnm ))
		{
			std::stringstream ss;
			ss << "Warning: invalid RNCM: " << ( unsigned ) this->rcnm;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_COUN( this->coun ))
		{
			std::stringstream ss;
			ss << "Warning: invalid COUN: " << ( unsigned ) this->coun;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string DSPM::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<DSPM>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<RCNM - Record Name: " << ( unsigned ) this->rcnm << "(" << S57Dicts::get_RCNM(this->rcnm) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RCID - Record Identification Number: " << this->rcid << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<HDAT - Horizontal Geodetic Datum: " << ( unsigned ) this->hdat << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<VDAT - Vertical Datum: " << ( unsigned ) this->vdat << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<SDAT - Sounding Datum: " << ( unsigned ) this->sdat << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<CSCL - Compilation Scale of Datum: " << this->cscl << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<DUNI - Units of Depth Measurement: " << ( unsigned ) this->duni << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<HUNI - Units of Height Measurement: " << ( unsigned ) this->huni << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PUNI - Units of Positional Accuracy: " << ( unsigned ) this->puni << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<COUN - Coordinate Units: " << ( unsigned ) this->coun << "(" << S57Dicts::get_COUN(this->coun) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<COMF - Coordinate Multiplication Factor: " << this->comf << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<SOMF - 3-D (sounding) Multiplication Factor: " << this->somf << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<COMT - Comment: " << this->comt << ">" << std::endl;

		return ss.str();
	}


	// FRID

	void FRID::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_PRIM(this->prim))
		{
			std::stringstream ss;
			ss << "Warning: invalid PRIM: " << ( unsigned ) this->prim;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_OBJL( this->objl ))
		{
			std::stringstream ss;
			ss << "Warning: invalid OBJL: " << ( unsigned ) this->objl;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_RUIN( this->ruin ))
		{
			std::stringstream ss;
			ss << "Warning: invalid RUIN: " << ( unsigned ) this->ruin;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string FRID::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<FRID>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<RCNM - Record Name: " << ( unsigned ) this->rcnm << "(" << S57Dicts::get_RCNM( this->rcnm ) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RCID - Record Identification Number: " << this->rcid << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<PRIM - Object Geometric Primitive: " << ( unsigned ) this->prim << "(" << S57Dicts::get_PRIM(this->prim) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<GRUP - Group: " << ( unsigned ) this->grup << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<OBJL - Object Label/Code: " << this->objl << "(" << S57Dicts::get_OBJL(this->objl) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RVER - Record Version: " << this->rver << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RUIN - Record Update Instruction: " << ( unsigned ) this->ruin << "(" << S57Dicts::get_RUIN(this->ruin) << ")>" << std::endl;

		return ss.str();
	}


	// FOID

	void FOID::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_AGEN( this->agen ))
		{
			std::cout << "Warning: invalid AGEN: " << this->agen << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string FOID::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<FOID>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<AGEN - Producing Agency: " << this->agen << "(" << S57Dicts::get_AGEN(this->agen) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<FIDN - Feature Identification Number: " << this->fidn << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<FIDS - Feature Identification Subdivision: " << this->fids << ">" << std::endl;

		return ss.str();
	}


	// ATTF

	void ATTF::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		for(int i = 0; i < int(this->attl.size()); i++)
		{
			if(!S57Dicts::is_valid_ATTL( this->attl[i] ))
			{
				std::stringstream ss;
				ss << "Warning: invalid ATTL: " << this->attl[i];
				std::cout << ss.str() << std::endl;
				return;
			}
		}

		this->is_valid = true;
	}

	std::string ATTF::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<ATTF>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<ATTL(Attribute Label Code)/ATVL(Attribute Value): " << this->attl.size() << "/" << this->atvl.size() << " elements>" << std::endl;
		for(int i = 0; i < int(this->attl.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << "<" << this->attl[i] << "(" << S57Dicts::get_ATTL(this->attl[i]) << "): " << this->atvl[i] << ">" << std::endl;
		}


		return ss.str();
	}


	// NATF

	void NATF::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		for(int i = 0; i < int(this->attl.size()); i++)
		{
			if(!S57Dicts::is_valid_ATTL( this->attl[i] ))
			{
				std::stringstream ss;
				ss << "Warning: invalid ATTL: " << this->attl[i];
				std::cout << ss.str() << std::endl;
				return;
			}
		}

		this->is_valid = true;
	}

	std::string NATF::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<NATF>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<ATTL(Attribute Label Code)/ATVL(Attribute Value): " << this->attl.size() << "/" << this->atvl.size() << " elements>" << std::endl;
		for(int i = 0; i < int(this->attl.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << "<" << this->attl[i] << "(" << S57Dicts::get_ATTL(this->attl[i]) << "): " << this->atvl[i] << ">" << std::endl;
		}


		return ss.str();
	}


	// FFPT

	void FFPT::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_RIND( this->rind ))
		{
			std::stringstream ss;
			ss << "Warning: invalid RIND: " << this->rind;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string FFPT::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<FFPT>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[present: " << std::boolalpha << this->is_present << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<LNAM - Long Name: " << this->agen << "(" << S57Dicts::get_AGEN(this->agen) << ")/" << this->fidn << "/" << this->fids << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RIND - Relationship Indicator: " << unsigned(this->rind) << "(" << S57Dicts::get_RIND(this->rind) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<COMT - Comment: " << this->comt << ">" << std::endl;

		return ss.str();
	}


	// VRID

	void VRID::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_RUIN( this->ruin ))
		{
			std::stringstream ss;
			ss << "Warning: invalid RUIN: " << ( unsigned ) this->ruin;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string VRID::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<VRID>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<RCNM - Record Name: " << ( unsigned ) this->rcnm << "(" << S57Dicts::get_RCNM( this->rcnm ) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RCID - Record Identification Number: " << this->rcid << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RVER - Record Version: " << this->rver << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<RUIN - Record Update Instruction: " << ( unsigned ) this->ruin << "(" << S57Dicts::get_RUIN(this->ruin) << ")>" << std::endl;

		return ss.str();
	}


	// ATTV

	void ATTV::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		for(int i = 0; i < int(this->attl.size()); i++)
		{
			if(!S57Dicts::is_valid_ATTL( this->attl[i] ))
			{
				std::stringstream ss;
				ss << "Warning: invalid ATTL: " << this->attl[i];
				std::cout << ss.str() << std::endl;
				return;
			}
		}

		this->is_valid = true;
	}

	std::string ATTV::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<ATTV>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<ATTL(Attribute Label Code)/ATVL(Attribute Value): " << this->attl.size() << "/" << this->atvl.size() << " elements>" << std::endl;
		for(int i = 0; i < int(this->attl.size()); i++)
		{
			ss << std::string( spaces + 4, ' ' ) << "<" << this->attl[i] << "(" << S57Dicts::get_ATTL(this->attl[i]) << "): " << this->atvl[i] << ">" << std::endl;
		}

		return ss.str();
	}


	// VRPT

	void VRPT::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		if(!S57Dicts::is_valid_ORNT( this->ornt ))
		{
			std::stringstream ss;
			ss << "Warning: invalid ORNT: " << this->ornt;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_USAG( this->usag ))
		{
			std::stringstream ss;
			ss << "Warning: invalid USAG: " << this->usag;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_TOPI( this->topi ))
		{
			std::stringstream ss;
			ss << "Warning: invalid TOPI: " << this->topi;
			std::cout << ss.str() << std::endl;
			return;
		}

		if(!S57Dicts::is_valid_MASK( this->mask ))
		{
			std::stringstream ss;
			ss << "Warning: invalid MASK: " << this->mask;
			std::cout << ss.str() << std::endl;
			return;
		}

		this->is_valid = true;
	}

	std::string VRPT::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<VRPT>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<NAME: " << ( unsigned ) this->rcnm << "(" << S57Dicts::get_RCNM( this->rcnm ) << ")/" << this->rcid << ">" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<ORNT - Orientation: " << ( unsigned ) this->ornt << "(" << S57Dicts::get_ORNT(this->ornt) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<USAG - Usage Indicator: " << ( unsigned ) this->usag << "(" << S57Dicts::get_USAG(this->usag) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<TOPI - Topology Indicator: " << ( unsigned ) this->topi << "(" << S57Dicts::get_TOPI(this->topi) << ")>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "<MASK - Masking Indicator: " << ( unsigned ) this->mask << "(" << S57Dicts::get_MASK(this->mask) << ")>" << std::endl;

		return ss.str();
	}


	// SG2D

	void SG2D::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		//if(this->id < 0)
		//{
		//	std::cout << "Warning: invalid 0..1 id: " << this->id << std::endl;
		//}

		this->is_valid = true;
	}

	std::string SG2D::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<SG2D>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<elements: " << this->geo2s.size() << ">" << std::endl;
		for(int i = 0; i < int(this->geo2s.size()); i++)
		{
			if(i < 10)
			{
				ss << std::string( spaces + 4, ' ' ) << bg::wkt(this->geo2s[i]) << std::endl;
			}
			else
			{
				ss << std::string( spaces + 4, ' ' ) << " ... ..." << std::endl;
				break;
			}
		}

		return ss.str();
	}


	// SG3D

	void SG3D::validate()
	{
		// set invalid and return before end in case of issue
		this->is_valid = false;

		//if(this->id < 0)
		//{
		//	std::cout << "Warning: invalid 0..1 id: " << this->id << std::endl;
		//}

		this->is_valid = true;
	}

	std::string SG3D::info( int spaces )
	{
		std::stringstream ss;
		ss << std::noskipws;

		ss << std::string( spaces, ' ' ) << "<SG3D>" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[name: " << this->name << "]" << std::endl;
		ss << std::string( spaces + 2, ' ' ) << "[valid: " << std::boolalpha << this->is_valid << "]" << std::endl;

		ss << std::string( spaces + 2, ' ' ) << "<elements: " << this->geo3s.size() << ">" << std::endl;
		for(int i = 0; i < int(this->geo3s.size()); i++)
		{
			if(i < 10)
			{
				ss << std::string( spaces + 4, ' ' ) << bg::wkt( this->geo3s[i] ) << std::endl;
			}
			else
			{
				ss << std::string( spaces + 4, ' ' ) << " ... ..." << std::endl;
				break;
			}
		}

		return ss.str();
	}

}  // hydroffice namespace