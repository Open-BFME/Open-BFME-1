// cl: /DNDEBUG /MD /EHs-c- /O2 /Ob2 /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME: GeometryInfo::parseGeometryOther, retail 0x00880780, 468 bytes.
//
// Identity: the FieldParse rows at VA 0x010913E0 and 0x01091A30 pair the token
// "GeometryOther" with this callback for ThingTemplate offset 0xBC. It parses
// one extra shape from "Key:Value" tokens and appends it to a
// std::vector<GeometryInfo>. The statement structure comes from Open BFME 2,
// Code/GameEngine/Source/Common/System/GeometryParseOther.cpp; the INI
// separator offset (+0x41C) and the class layout are BFME 1's own.
//
// The other GeometryInfo bodies are given here as noinline members because
// retail compiled them in the same unit. Only when every callee that receives
// the local geometry is visible does MSVC 7.1 know that its address does not
// escape, so it loads the shape pointer once before the loop (EBP). Their
// matched owners are GeometryInfoConstructor.cpp, GeometryInfoCopyConstructor.cpp,
// GeometryInfoSet.cpp, GeometryInfoCalcBoundingStuff.cpp and
// GeometryInfoRva0087E650.cpp.

#include <vector>
#include <string.h>
#include "coord.h"
#include "ascii_string.h"
#include "../../../Include/Common/Enums/GeometryType.h"

extern "C" const char *const GeometryNames[];
extern const Real g_rva0107533C;	// 0.5f at retail 0x0107533C

class INI
{
public:
	const char *getNextTokenOrNull(const char *separators);
	static int scanIndexList(const char *token, const char *const *names);
	static bool scanBool(const char *token);
	static Real scanReal(const char *token);
	const char *getSepsColon() const { return m_sepsColon; }

private:
	char m_unreconstructed[0x41c];
	const char *m_sepsColon;
};

struct GeometryShape
{
	GeometryShape(int type, Real height, Real majorRadius, Real minorRadius)
		: m_type(type), m_height(height), m_majorRadius(majorRadius), m_enabled(true)
	{
		if (type == GEOMETRY_BOX)
			m_minorRadius = minorRadius;
		else
			m_minorRadius = majorRadius;
		m_offset.zero();
	}
	GeometryShape()
		: m_type(GEOMETRY_SPHERE), m_height(1.0f), m_majorRadius(1.0f), m_minorRadius(1.0f), m_enabled(true)
	{
		m_offset.zero();
	}

	int m_type;
	Real m_height;
	Real m_majorRadius;
	Real m_minorRadius;
	Coord3D m_offset;
	AsciiString m_name;
	Bool m_enabled;
	char m_unmodelled21[3];

	Real rva0087ED00() const;
	Real rva0087ED70() const;
};

struct GeometryRecord
{
	int m_first;
	int m_second;
	int m_third;
	AsciiString m_name;
};

struct Rva0087E650Bounds
{
	Coord3D lo, hi;
};

template <class T>
inline const T &bfmeMin(const T &a, const T &b)
{
	return (a < b) ? a : b;
}

template <class T>
inline const T &bfmeMax(const T &a, const T &b)
{
	return (a > b) ? a : b;
}

class Xfer;

class __declspec(novtable) Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

class GeometryInfo : public Snapshot
{
public:
	__declspec(noinline) GeometryInfo(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius)
	{
		m_scalar08 = 0;
		m_scalar0c = 0;
		set(type, isSmall, height, majorRadius, minorRadius);
		m_cached44 = 0;
		m_cached48 = 0;
		m_cached4c = height * g_rva0107533C;
		m_cached50 = 0;
		m_cached54 = 0;
		m_cached58 = 0;
		m_records.erase(m_records.begin(), m_records.end());
	}
	__declspec(noinline) GeometryInfo(const GeometryInfo &that)
		: m_isSmall(that.m_isSmall), m_scalar08(that.m_scalar08), m_scalar0c(that.m_scalar0c),
		  m_boundingCircleRadius(that.m_boundingCircleRadius), m_boundingSphereRadius(that.m_boundingSphereRadius),
		  m_boundsCenter(that.m_boundsCenter), m_extent24(that.m_extent24), m_extent28(that.m_extent28),
		  m_shapes(that.m_shapes), m_records(that.m_records),
		  m_cached44(that.m_cached44), m_cached48(that.m_cached48), m_cached4c(that.m_cached4c),
		  m_cached50(that.m_cached50), m_cached54(that.m_cached54), m_cached58(that.m_cached58)
	{
	}
protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

public:
	virtual void DoXfer(Xfer &xfer);

	__declspec(noinline) void set(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius)
	{
		GeometryShape shape(type, height, majorRadius, minorRadius);
		m_isSmall = isSmall;
		if (m_shapes.size() != 1)
			m_shapes.resize(1);
		m_shapes[0] = shape;
		calcBoundingStuff();
	}

	static void parseGeometryOther(INI *ini, void *instance, void *store, const void *userData);

private:
	__declspec(noinline) void rva0087E650(Rva0087E650Bounds *bounds)
	{
		bounds->lo.zero();
		bounds->hi.zero();

		for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
		{
			if (!it->m_enabled)
				continue;

			switch (it->m_type)
			{
			case GEOMETRY_SPHERE:
				bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
				bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_majorRadius);
				bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z - it->m_majorRadius);
				bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
				bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_majorRadius);
				bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_majorRadius);
				break;
			case GEOMETRY_CYLINDER:
				bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
				bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_majorRadius);
				bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z);
				bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
				bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_majorRadius);
				bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_height);
				break;
			case GEOMETRY_BOX:
				bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
				bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_minorRadius);
				bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z);
				bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
				bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_minorRadius);
				bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_height);
				break;
			}
		}
	}
	__declspec(noinline) void calcBoundingStuff()
	{
		m_boundingCircleRadius = 0.0f;
		m_boundingSphereRadius = 0.0f;
		for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
		{
			if (!it->m_enabled)
				continue;
			m_boundingCircleRadius = bfmeMax(m_boundingCircleRadius, it->rva0087ED00());
			m_boundingSphereRadius = bfmeMax(m_boundingSphereRadius, it->rva0087ED70());
		}
		Rva0087E650Bounds bounds;
		rva0087E650(&bounds);
		m_boundsCenter.zero();
		m_boundsCenter.x = (bounds.hi.x + bounds.lo.x) * g_rva0107533C;
		m_boundsCenter.y = (bounds.hi.y + bounds.lo.y) * g_rva0107533C;
		m_boundsCenter.z = (bounds.hi.z + bounds.lo.z) * g_rva0107533C;
		m_extent24 = bfmeMax(bounds.hi.x, -bounds.lo.x);
		m_extent28 = bfmeMax(bounds.hi.y, -bounds.hi.y);
	}

	Bool m_isSmall;
	int m_scalar08;
	int m_scalar0c;
	Real m_boundingCircleRadius;
	Real m_boundingSphereRadius;
	Coord3D m_boundsCenter;
	Real m_extent24;
	Real m_extent28;
	std::vector<GeometryShape> m_shapes;
	std::vector<GeometryRecord> m_records;
	int m_cached44;
	int m_cached48;
	Real m_cached4c;
	int m_cached50;
	int m_cached54;
	int m_cached58;
};

// ?parseGeometryOther@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z
void GeometryInfo::parseGeometryOther(INI *ini, void * /*instance*/, void *store, const void * /*userData*/)
{
	GeometryInfo geometry(GEOMETRY_SPHERE, false, 10.0f, 10.0f, 10.0f);

	const char *token = ini->getNextTokenOrNull(ini->getSepsColon());
	while (token)
	{
		const char *value = ini->getNextTokenOrNull(ini->getSepsColon());
		if (!value)
			break;

		if (!strcmp(token, "GeomType"))
			geometry.m_shapes[0].m_type = ini->scanIndexList(value, GeometryNames);
		else if (!strcmp(token, "IsSmall"))
			geometry.m_isSmall = ini->scanBool(value);
		else if (!strcmp(token, "Height"))
			geometry.m_shapes[0].m_height = ini->scanReal(value);
		else if (!strcmp(token, "MajorRadius"))
			geometry.m_shapes[0].m_majorRadius = ini->scanReal(value);
		else if (!strcmp(token, "MinorRadius"))
			geometry.m_shapes[0].m_minorRadius = ini->scanReal(value);
		else if (!strcmp(token, "OffsetX"))
			geometry.m_shapes[0].m_offset.x = ini->scanReal(value);
		else if (!strcmp(token, "OffsetY"))
			geometry.m_shapes[0].m_offset.y = ini->scanReal(value);
		else if (!strcmp(token, "OffsetZ"))
			geometry.m_shapes[0].m_offset.z = ini->scanReal(value);

		token = ini->getNextTokenOrNull(ini->getSepsColon());
	}

	geometry.calcBoundingStuff();
	((std::vector<GeometryInfo> *)store)->push_back(geometry);
}
