// cl: /O2 /G6 /DNDEBUG /MD /EHs-c- /Igame/Libraries/Source/WWVegas/WWLib
// GeometryInfo::parseAdditionalGeometry, retail 0x00880020.
//
// ThingTemplate's "AdditionalGeometry" field parser. It appends one 0x24-byte
// shape of the parsed type, with every dimension at 1.0, to the vector that
// parseGeometryType and GeometryInfo::set resize.
//
// The shape's constructor is the one GeometryInfo::set uses: it picks the minor
// radius by type. Both choices are 1.0 here, so no branch is left, but it is
// what makes retail save ESI and EDI after the two INI calls.

#include <new>
#include "ascii_string.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/GeometryType.h"

class INI
{
public:
	static int scanIndexList(const char *token, const char *const *values);
	const char *getNextToken(const char *seps = 0);
};

extern "C" const char *const GeometryNames[];

struct GeometryShapeOffset
{
	GeometryShapeOffset() : m_x(0.0f), m_y(0.0f), m_z(0.0f) {}

	Real m_x;
	Real m_y;
	Real m_z;
};

struct GeometryShapeDimensions
{
	GeometryShapeDimensions(int type, Real height, Real majorRadius, Real minorRadius)
	{
		m_type = type;
		m_height = height;
		m_majorRadius = majorRadius;
		if (type == GEOMETRY_BOX)
			m_minorRadius = minorRadius;
		else
			m_minorRadius = majorRadius;
	}

	int m_type;
	Real m_height;
	Real m_majorRadius;
	Real m_minorRadius;
};

struct GeometryShapeRecord : public GeometryShapeDimensions
{
	GeometryShapeRecord(int type, Real height, Real majorRadius, Real minorRadius)
		: GeometryShapeDimensions(type, height, majorRadius, minorRadius),
		  m_name(),
		  m_enabled(true)
	{
	}

	GeometryShapeOffset m_offset;
	AsciiString m_name;
	Bool m_enabled;
};

struct BfmeFalseBE
{
};

// The vector code's own view of the 0x24-byte shape.
struct BfmeElemBE
{
	char m_data[ 0x24 ];
	void copyFrom(const BfmeElemBE &src);
};

typedef char GeometryShapeRecordSizeCheck[ sizeof(GeometryShapeRecord) == sizeof(BfmeElemBE) ? 1 : -1 ];

class BfmeVecBE
{
public:
	void overflow(BfmeElemBE *pos, const BfmeElemBE &value,
		const BfmeFalseBE &, unsigned fill, bool atEnd);
	void append(const BfmeElemBE &value, const BfmeFalseBE &tag)
	{
		if (_M_finish != _M_end_of_storage)
		{
			if (_M_finish)
				_M_finish->copyFrom(value);
			++_M_finish;
		}
		else
			overflow(_M_finish, value, tag, 1, true);
	}

	BfmeElemBE *_M_start;
	BfmeElemBE *_M_finish;
	BfmeElemBE *_M_end_of_storage;
};

class GeometryInfo
{
public:
	static void parseAdditionalGeometry(INI *ini, void *instance, void *store, const void *userData);

private:
	void calcBoundingStuff();

	char m_pad[ 0x2c ];
	BfmeVecBE m_shapes;
};

// ?parseAdditionalGeometry@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z
void GeometryInfo::parseAdditionalGeometry(INI *ini, void *, void *store, const void *)
{
	GeometryShapeRecord shape(INI::scanIndexList(ini->getNextToken(), GeometryNames), 1.0f, 1.0f, 1.0f);
	GeometryInfo *geometry = static_cast<GeometryInfo *>(store);
	// Retail passes the finished ini argument's slot as the empty insertion tag.
	BfmeFalseBE &tag = *new (&ini) BfmeFalseBE;
	geometry->m_shapes.append(*reinterpret_cast<const BfmeElemBE *>(&shape), tag);
	geometry->calcBoundingStuff();
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?copyFrom@BfmeElemBE@@QAEXABU1@@Z=??0GeometryShape@@QAE@ABU0@@Z")
