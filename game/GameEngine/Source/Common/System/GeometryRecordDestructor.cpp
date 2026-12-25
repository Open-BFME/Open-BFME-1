// cl: /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME: GeometryRecord destructor, retail 0x000FD020.
//
// GeometryRecord is the 0x10-byte element of GeometryInfo's record vector.
// Its AsciiString member begins at +0x0C, so normal C++ destruction adjusts
// the receiver to that member and tail-calls the shared string release path.

#include "ascii_string.h"

struct GeometryRecord
{
	int m_first;
	int m_second;
	int m_third;
	AsciiString m_name;
	~GeometryRecord();
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in GeometryParseOther.cpp.
inline __declspec(noinline) GeometryRecord::~GeometryRecord()
{
}

// ?forceGeometryRecordDtorGeometryRecord@@YAXPAUGeometryRecord@@@Z absent-from-retail
void forceGeometryRecordDtorGeometryRecord(GeometryRecord *object)
{
	object->GeometryRecord::~GeometryRecord();
}
