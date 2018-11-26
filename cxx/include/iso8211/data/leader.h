/// \file leader.h
/// \brief HydrOffice ISO 8211 leader
/// \author: gmasetti@ccom.unh.edu
///
/// The leader is always 24 bytes long and provides information useful to describe the remainder of the record.
/// Information included in the leader are:
/// - the length of the record
/// - the length of the field control in the data area
/// - the length of the entries in the directory
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_LEADER_H_
#define _HYDROFFICE_ISO8211_LEADER_H_

#include <string>
#include "iso8211/data/isodicts.h"


namespace hyo {


	class Leader
	{
	public:
		Leader( bool is_ddr = false );
		int entry_sz() const { return ( this->field_len_sz + this->field_pos_sz + this->field_tag_sz ); }
		long long directory_sz() const { return (this->area_offset > 0) ? (this->area_offset - 24) : -1; }
		int entries_nr();
		long long area_sz() const { return ( this->rec_len - 24 - this->directory_sz() ); }
		void validate();
		std::string info( int spaces = 0 );

		bool is_ddr;  // used to switch among DDR and normal DR
		bool is_valid;  // used to define when a leader is validated

		// members
		long long rec_len;  // record length [0-4]
		uint8_t level;  // interchange level (DDR only) [5]
		uint8_t leader_id;  // leader idenfication [6]
		uint8_t code_ext;  // inline code extension (DDR only) [7]
		uint8_t version;  // standard version (DDR only) [8]
		uint8_t app_ind;  // application indicator (DDR only) [9]
		int field_control_len;  // field control length (DDR only) [10-11]
		long long area_offset;  // base address [12-16]
		std::string ext_char_set;  // # extended character set (DDR only) [17-19]
		uint8_t field_len_sz;  // field length size [20]
		uint8_t field_pos_sz;  // field position size[21]
		uint8_t reserved;  // reserved [22]
		uint8_t field_tag_sz;  // filed tag size[23]

	};

}

#endif