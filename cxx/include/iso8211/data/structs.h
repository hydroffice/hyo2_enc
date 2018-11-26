/// \file structs.h
/// \brief HydrOffice ISO 8211 structs
/// \author: gmasetti@ccom.unh.edu
///
/// Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.
///

#ifndef _HYDROFFICE_ISO8211_DATA_STRUCTS_H_
#define _HYDROFFICE_ISO8211_DATA_STRUCTS_H_

#include <string>
#include <vector>
#include <memory>

#ifdef _MSC_VER
#if _MSC_VER >= 1600
#include <cstdint>
#else
typedef __int8              int8_t;
typedef __int16             int16_t;
typedef __int32             int32_t;
typedef __int64             int64_t;
typedef unsigned __int8     uint8_t;
typedef unsigned __int16    uint16_t;
typedef unsigned __int32    uint32_t;
typedef unsigned __int64    uint64_t;
#endif
#elif __GNUC__ >= 3
#include <cstdint>
#endif


namespace hyo {

	struct DirEntry
	{
		std::string tag;
		long long pos;
		long long length;

		DirEntry();
	};

	// --- DDA FIELD CONTROL  ---

	struct DdaEntryFC
	{
		std::string trunc_esc_seq;
		int data_structure;
		int data_type;
		std::string aux_controls;
		std::string printable_ft;
		std::string printable_ut;

		DdaEntryFC();
		std::string encoding();
	};

	// --- DDA LABELS  ---

	class DdaEntryLabelsDesc
	{
	public:
		DdaEntryLabelsDesc() {}
		virtual ~DdaEntryLabelsDesc() = 0;
	};

	typedef std::tr1::shared_ptr<DdaEntryLabelsDesc> pDdaEntryLabelsDesc;

	class DdaEntryLabelsNumericDesc : public DdaEntryLabelsDesc
	{
	public:
		int dimensions;
		std::vector<int> extents;

		DdaEntryLabelsNumericDesc();
		~DdaEntryLabelsNumericDesc() {}
	};

	typedef std::tr1::shared_ptr<DdaEntryLabelsNumericDesc> pDdaEntryLabelsNumericDesc;

	class DdaEntryLabelsVectorDesc : public DdaEntryLabelsDesc
	{
	public:
		std::vector<std::string> subfields;

		DdaEntryLabelsVectorDesc();
		~DdaEntryLabelsVectorDesc() {}
	};

	typedef std::tr1::shared_ptr<DdaEntryLabelsVectorDesc> pDdaEntryLabelsVectorDesc;

	class DdaEntryLabelsTableDesc : public DdaEntryLabelsDesc
	{
	public:
		std::vector<std::string> headers;

		DdaEntryLabelsTableDesc();
		~DdaEntryLabelsTableDesc() {}
	};

	typedef std::tr1::shared_ptr<DdaEntryLabelsTableDesc> pDdaEntryLabelsTableDesc;

	class DdaEntryLabelsCartesianDesc : public DdaEntryLabelsDesc
	{
	public:
		std::vector<std::vector<std::string>> vectors;

		DdaEntryLabelsCartesianDesc();
		~DdaEntryLabelsCartesianDesc() {}
	};

	typedef std::tr1::shared_ptr<DdaEntryLabelsCartesianDesc> pDdaEntryLabelsCartesianDesc;

	class DdaEntryLabels
	{
	public:
		std::vector<pDdaEntryLabelsDesc> concatenated;
		std::vector<std::string> flat;

		DdaEntryLabels();
		~DdaEntryLabels() {}
	};

	// --- DDA FORMAT  ---

	struct DdaEntryFormatElement
	{
		int type;
		int bin_type;
		std::string delimiter;
		int size;

		DdaEntryFormatElement() : type( -1 ), bin_type( -1 ), size(-1) {}
		friend bool operator==( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 );
		friend bool operator!=( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 );
	};

	bool operator==( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 );
	bool operator!=( const DdaEntryFormatElement& e1, const DdaEntryFormatElement& e2 );

	struct DdaEntryFormat
	{
		std::vector<DdaEntryFormatElement> elements;
		DdaEntryFormat();
	};

	// --- DDA ENTRY  ---

	struct DdaEntry
	{
		std::string tag;
		std::string name;

		std::string external_file_title;  // used by 0..0 special field
		std::vector<std::pair<std::string, std::string>> tag_pairs;  // used by 0..0 special field

		DdaEntryFC fc;
		DdaEntryLabels labels;
		DdaEntryFormat format;

		DdaEntry();
	};

	// --- UDA ENTRY  ---

	struct UdaSubfield
	{
		UdaSubfield(){}
		virtual ~UdaSubfield() = 0;
	};

	typedef std::tr1::shared_ptr<UdaSubfield> pUdaSubfield;

	struct UdaSFFloat : public UdaSubfield
	{
		float value;

		UdaSFFloat() : value(0.0) {}
		virtual ~UdaSFFloat() {}
	};

	typedef std::tr1::shared_ptr<UdaSFFloat> pUdaSFFloat;

	struct UdaSFDouble : public UdaSubfield
	{
		double value;

		UdaSFDouble() : value( 0.0 ) {}
		virtual ~UdaSFDouble() {}
	};

	typedef std::tr1::shared_ptr<UdaSFDouble> pUdaSFDouble;

	struct UdaSFInt64 : public UdaSubfield
	{
		int64_t value;

		UdaSFInt64() : value( 0 ) {}
		virtual ~UdaSFInt64() {}
	};

	typedef std::tr1::shared_ptr<UdaSFInt64> pUdaSFInt64;

	struct UdaSFInt32 : public UdaSubfield
	{
		int32_t value;

		UdaSFInt32() : value( 0 ) {}
		virtual ~UdaSFInt32() {}
	};

	typedef std::tr1::shared_ptr<UdaSFInt32> pUdaSFInt32;

	struct UdaSFInt16 : public UdaSubfield
	{
		int16_t value;

		UdaSFInt16() : value( 0 ) {}
		virtual ~UdaSFInt16() {}
	};

	typedef std::tr1::shared_ptr<UdaSFInt16> pUdaSFInt16;

	struct UdaSFInt8 : public UdaSubfield
	{
		int8_t value;

		UdaSFInt8() : value( 0 ) {}
		virtual ~UdaSFInt8() {}
	};

	typedef std::tr1::shared_ptr<UdaSFInt8> pUdaSFInt8;

	struct UdaSFUInt64 : public UdaSubfield
	{
		uint64_t value;

		UdaSFUInt64() : value( 0 ) {}
		virtual ~UdaSFUInt64() {}
	};

	typedef std::tr1::shared_ptr<UdaSFUInt64> pUdaSFUInt64;

	struct UdaSFUInt32 : public UdaSubfield
	{
		uint32_t value;

		UdaSFUInt32() : value( 0 ) {}
		virtual ~UdaSFUInt32() {}
	};

	typedef std::tr1::shared_ptr<UdaSFUInt32 > pUdaSFUInt32;

	struct UdaSFUInt16 : public UdaSubfield
	{
		uint16_t value;

		UdaSFUInt16() : value( 0 ) {}
		virtual ~UdaSFUInt16() {}
	};

	typedef std::tr1::shared_ptr<UdaSFUInt16> pUdaSFUInt16;

	struct UdaSFUInt8 : public UdaSubfield
	{
		uint8_t value;

		UdaSFUInt8() : value( 0 ) {}
		virtual ~UdaSFUInt8() {}
	};

	typedef std::tr1::shared_ptr<UdaSFUInt8> pUdaSFUInt8;

	struct UdaSFBytes : public UdaSubfield
	{
		std::string value;

		UdaSFBytes() {}
		virtual ~UdaSFBytes() {}
	};

	typedef std::tr1::shared_ptr<UdaSFBytes> pUdaSFBytes;

	struct UdaSFString : public UdaSubfield
	{
		std::string value;

		UdaSFString() {}
		virtual ~UdaSFString() {}
	};

	typedef std::tr1::shared_ptr<UdaSFString> pUdaSFString;

	struct UdaEntry
	{
		std::string tag;
		std::string name;
		std::string encoding;

		int repetitions;
		std::vector<std::string> labels;
		std::vector<pUdaSubfield> subfields;

		UdaEntry();
	};

}

#endif