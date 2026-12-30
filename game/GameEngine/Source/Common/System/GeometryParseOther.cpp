// cl: /DNDEBUG /MD /EHs-c- /O2 /Ob2 /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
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
// Keep the constructors and bounds calculation in their matched units.
// The constructors install the vftable and own the exception cleanup.

#include <vector>
#include <string.h>
#include "coord.h"
#include "ascii_string.h"
#include "../../../Include/Common/Enums/GeometryType.h"

extern "C" const char *const GeometryNames[];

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
	int m_type;
	Real m_height;
	Real m_majorRadius;
	Real m_minorRadius;
	Coord3D m_offset;
	AsciiString m_name;
	Bool m_enabled;
	char m_unmodelled21[3];
};

struct GeometryRecord
{
	int m_first;
	int m_second;
	int m_third;
	AsciiString m_name;
};

// Both vector destructors are emitted with exception cleanup by the
// constructor units. This parser is built without exception handling.
extern template _STL::vector<GeometryRecord>::~vector();
extern template _STL::vector<GeometryShape>::~vector();

class Xfer;

class __declspec(novtable) Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

// The constructor units own the vftable. Keep the local vector cleanup
// inline without emitting a second, incompatible GeometryInfo destructor.
class __declspec(novtable) GeometryInfo : public Snapshot
{
public:
	__declspec(dllimport) __forceinline ~GeometryInfo() {}

	GeometryInfo(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius);
	GeometryInfo(const GeometryInfo &that);

protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

public:
	virtual void DoXfer(Xfer &xfer);

	static void parseGeometryOther(INI *ini, void *instance, void *store, const void *userData);

private:
	void calcBoundingStuff();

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
	if (token)
	{
		// The sphere constructor creates one shape. Parsing never resizes the vector.
		GeometryShape &shape = geometry.m_shapes[0];
		do
		{
			const char *value = ini->getNextTokenOrNull(ini->getSepsColon());
			if (!value)
				break;

			if (!strcmp(token, "GeomType"))
				shape.m_type = ini->scanIndexList(value, GeometryNames);
			else if (!strcmp(token, "IsSmall"))
				geometry.m_isSmall = ini->scanBool(value);
			else if (!strcmp(token, "Height"))
				shape.m_height = ini->scanReal(value);
			else if (!strcmp(token, "MajorRadius"))
				shape.m_majorRadius = ini->scanReal(value);
			else if (!strcmp(token, "MinorRadius"))
				shape.m_minorRadius = ini->scanReal(value);
			else if (!strcmp(token, "OffsetX"))
				shape.m_offset.x = ini->scanReal(value);
			else if (!strcmp(token, "OffsetY"))
				shape.m_offset.y = ini->scanReal(value);
			else if (!strcmp(token, "OffsetZ"))
				shape.m_offset.z = ini->scanReal(value);

			// Reload the INI pointer once here. With out-of-line constructors
			// VC7.1 otherwise spills the shape pointer instead of keeping it in EBP.
			INI *const next = static_cast<INI *volatile &>(ini);
			token = next->getNextTokenOrNull(next->getSepsColon());
		} while (token);
	}

	geometry.calcBoundingStuff();
	((std::vector<GeometryInfo> *)store)->push_back(geometry);
}
