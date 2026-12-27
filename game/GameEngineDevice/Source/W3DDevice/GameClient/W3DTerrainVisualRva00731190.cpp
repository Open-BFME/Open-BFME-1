// ?loadRva00731190@W3DTerrainVisual@@UAE_NVAsciiString@@PAVChunkInputStream@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x00731190 (1186 bytes): W3DTerrainVisual reads its map. It is the
// Zero Hour W3DTerrainVisual::load with a stream that is already open: build
// the height map, add the map's lights, hand the lights and the height map to
// the terrain, add terrain and water to the scene, then stamp the scorches.
// BFME also reads the sky box settings from the same stream and yields once
// per map object. Open-BFME-2 has a later version in W3DTerrainVisualLoad.cpp.
// The thunk order contradicts the plain name load, so the address stays in it.
//
// Classes below are views: only the members this body touches are placed.
#include "ascii_string.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// Copying member by member keeps the location in memory, as retail does.
static inline void copyLocation(Coord3D &to, const Coord3D &from)
{
	to.x = from.x;
	to.y = from.y;
	to.z = from.z;
}

class Vector3
{
public:
	Vector3() {}
	Vector3(const Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; }
	Vector3(float x, float y, float z) { X = x; Y = y; Z = z; }
	Vector3 &operator=(const Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; return *this; }
	float X, Y, Z;
};

struct RGBColor
{
	Real red, green, blue;
	void setFromInt(Int c)
	{
		red = ((c >> 16) & 0xff) / 255.0f;
		green = ((c >> 8) & 0xff) / 255.0f;
		blue = (c & 0xff) / 255.0f;
	}
};

class ChunkInputStream
{
public:
	virtual Int read(void *data, Int size) = 0;
	virtual UnsignedInt tell(void) = 0;
	virtual Bool absoluteSeek(UnsignedInt position) = 0;
	virtual Bool eof(void) = 0;
};

class RefCountClass
{
public:
	virtual void Delete_This(void);
	void Release_Ref(void)
	{
		if (--NumRefs == 0)
			Delete_This();
	}
	int NumRefs;
};

class WorldHeightMap : public RefCountClass
{
public:
	WorldHeightMap(ChunkInputStream *stream, Bool logicalDataOnly);
	Int getDrawWidth(void) { return m_drawWidthX; }
	Int getDrawHeight(void) { return m_drawHeightY; }
private:
	char m_pad8[0x120e8 - 8];
	Int m_drawWidthX;
	Int m_drawHeightY;
};

#define SLOT(n) virtual void slot##n();
#define SLOTS10(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)

class RenderObjClass : public RefCountClass
{
public:
	SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
	SLOTS10(1) SLOT(20) SLOT(21)
	virtual void Set_Position(const Vector3 &v);
	char m_pad8[0xc4 - 8];
};

class LightClass : public RenderObjClass
{
public:
	enum LightType { POINT = 0, DIRECTIONAL, SPOT };
	LightClass(LightType type);
	void Set_Ambient(const Vector3 &color) { Ambient = color; }
	void Set_Diffuse(const Vector3 &color) { Diffuse = color; }
	void Set_Far_Attenuation_Range(double fStart, double fEnd) { FarAttenStart = fStart; FarAttenEnd = fEnd; }
private:
	char m_padC4[0xd8 - 0xc4];
	Vector3 Ambient;
	Vector3 Diffuse;
	Vector3 Specular;
	float NearAttenStart, NearAttenEnd;
	float FarAttenStart, FarAttenEnd;
	float m_tail[6];
};

enum Scorches { SCORCH_NONE = -1 };
template <class T> class RefMultiListIterator;

class BaseHeightMapRenderObjClass : public RefCountClass
{
public:
	SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
	SLOTS10(1) SLOTS10(2) SLOTS10(3) SLOTS10(4) SLOTS10(5) SLOTS10(6) SLOTS10(7) SLOTS10(8) SLOTS10(9) SLOTS10(10) SLOTS10(11) SLOTS10(12)
	SLOT(130) SLOT(131)
	virtual Int initHeightData(Int width, Int height, WorldHeightMap *map, RefMultiListIterator<RenderObjClass> *lights);
	SLOT(133) SLOT(134) SLOT(135) SLOT(136) SLOT(137) SLOT(138) SLOT(139) SLOT(140) SLOT(141) SLOT(142) SLOT(143) SLOT(144) SLOT(145)
	virtual Real getHeightMapHeight(Real x, Real y, Coord3D *normal);
	void addScorch(Vector3 location, Real radius, Scorches type);
};

class RTS3DScene
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void Add_Render_Object(RenderObjClass *obj);
	RefMultiListIterator<RenderObjClass> *createLightsIterator(void);
	void destroyLightsIterator(RefMultiListIterator<RenderObjClass> *it);
};

class W3DDisplay
{
public:
	static RTS3DScene *m_3DScene;
};

enum NameKeyType { NAMEKEY_INVALID = 0 };
class StaticNameKey
{
public:
	NameKeyType key() const;
	operator NameKeyType() const { return key(); }
private:
	mutable NameKeyType m_key;
	const char *m_name;
};
extern const StaticNameKey TheKey_lightHeightAboveTerrain, TheKey_lightAmbientColor, TheKey_lightDiffuseColor,
	TheKey_lightInnerRadius, TheKey_lightOuterRadius, TheKey_objectRadius, TheKey_scorchType;

class Dict
{
public:
	Real getReal(NameKeyType key, Bool *exists = 0) const;
	Int getInt(NameKeyType key, Bool *exists = 0) const;
private:
	void *m_data;
};

class BfmeRetBWF;
class BfmeThingBWF
{
public:
	BfmeRetBWF *bfmeGoBWF(void);
};

class MapObject
{
public:
	enum { FLAG_LIGHT = 1, FLAG_SCORCH = 3 };
	const Coord3D *getLocation(void) { return reinterpret_cast<const Coord3D *>(((BfmeThingBWF *)this)->bfmeGoBWF()); }
	Dict *getProperties(void) { return &m_properties; }
	MapObject *getNext(void) { return m_next; }
	Bool isLight(void) { return (m_runtimeFlags >> 1) & 1; }
	Bool isScorch(void) { return (m_runtimeFlags >> 3) & 1; }
private:
	void *m_vtbl;
	MapObject *m_next;
	char m_pad8[0x24 - 8];
	Dict m_properties;
	char m_pad28[0x44 - 0x28];
	UnsignedInt m_runtimeFlags;
};
struct MapObjectList { MapObject *m_head; };
extern "C" MapObjectList *__identifier("?BfmeTheMapObjectListHolder@@3PAVBfmeMapObjectListHolder@@A");
#define BfmeTheMapObjectListHolder __identifier("?BfmeTheMapObjectListHolder@@3PAVBfmeMapObjectListHolder@@A")

class DataChunkInput
{
public:
	DataChunkInput(ChunkInputStream *stream);
	~DataChunkInput(void);
private:
	char m_layout[0x28];
};
class Gen_001026d0
{
public:
	char m();
};

class WaterSkyBoxSettingsOwner
{
public:
	void loadSkyBoxSettings007A6120(DataChunkInput &file);
};
class Gen_0079f180
{
public:
	void m();
};
// The scene gets the render object base, 4 bytes into the water object.
class WaterRenderObjBase
{
public:
	virtual void crc();
};
class WaterRenderObjClass : public WaterRenderObjBase, public RenderObjClass
{
public:
	void enableWaterGrid(Bool enable);
	void load(void);
};

class AsciiStringXK : public AsciiString
{
public:
	AsciiStringXK(const AsciiString &s) : AsciiString(s) {}
};
class Gen_00602DB0
{
public:
	Bool bfmeStoreXK(AsciiStringXK label, Int unused);
};
extern "C" bool __identifier("?g012F08A0@@3URva0038C1E0@@A");
#define Rva012F08A0 __identifier("?g012F08A0@@3URva0038C1E0@@A")

class W3DTerrainVisual
{
public:
	virtual Bool loadRva00731190(AsciiString filename, ChunkInputStream *stream);
private:
	char m_pad4[0x10 - 4];
	BaseHeightMapRenderObjClass *m_terrainRenderObject;
	WaterRenderObjClass *m_waterRenderObject;
	WorldHeightMap *m_logicHeightMap;
};

Bool W3DTerrainVisual::loadRva00731190(AsciiString filename, ChunkInputStream *stream)
{
	if (!((Gen_00602DB0 *)this)->bfmeStoreXK(filename, (Int)stream))
		return false;
	if (m_terrainRenderObject == 0)
		return false;

	if (m_logicHeightMap)
	{
		m_logicHeightMap->Release_Ref();
		m_logicHeightMap = 0;
	}
	stream->absoluteSeek(0);
	m_logicHeightMap = new WorldHeightMap(stream, false);

	MapObject *mapObj = BfmeTheMapObjectListHolder->m_head;
	while (mapObj)
	{
		Dict *d = mapObj->getProperties();
		if (mapObj->isLight())
		{
			Coord3D loc;
			copyLocation(loc, *mapObj->getLocation());
			if (loc.z < 0)
			{
				loc.z = m_terrainRenderObject->getHeightMapHeight(loc.x, loc.y, 0);
				loc.z += d->getReal(TheKey_lightHeightAboveTerrain);
			}
			LightClass *light = new LightClass(LightClass::POINT);
			RGBColor c;
			c.setFromInt(d->getInt(TheKey_lightAmbientColor));
			light->Set_Ambient(Vector3(c.red, c.green, c.blue));
			c.setFromInt(d->getInt(TheKey_lightDiffuseColor));
			light->Set_Diffuse(Vector3(c.red, c.green, c.blue));
			light->Set_Position(Vector3(loc.x, loc.y, loc.z));
			light->Set_Far_Attenuation_Range(d->getReal(TheKey_lightInnerRadius), d->getReal(TheKey_lightOuterRadius));
			W3DDisplay::m_3DScene->Add_Render_Object(light);
			light->Release_Ref();
		}
		Sleep(0);
		mapObj = mapObj->getNext();
	}

	RefMultiListIterator<RenderObjClass> *it = W3DDisplay::m_3DScene->createLightsIterator();
	m_terrainRenderObject->initHeightData(m_logicHeightMap->getDrawWidth(), m_logicHeightMap->getDrawHeight(), m_logicHeightMap, it);
	if (it)
		W3DDisplay::m_3DScene->destroyLightsIterator(it);

	timeGetTime();
	timeGetTime();
	W3DDisplay::m_3DScene->Add_Render_Object((RenderObjClass *)m_terrainRenderObject);

	stream->absoluteSeek(0);
	DataChunkInput file(stream);
	if (((Gen_001026d0 *)&file)->m())
		((WaterSkyBoxSettingsOwner *)m_waterRenderObject)->loadSkyBoxSettings007A6120(file);

	if (m_waterRenderObject && !Rva012F08A0)
	{
		W3DDisplay::m_3DScene->Add_Render_Object(m_waterRenderObject);
		m_waterRenderObject->enableWaterGrid(false);
		((Gen_0079f180 *)m_waterRenderObject)->m();
	}

	mapObj = BfmeTheMapObjectListHolder->m_head;
	while (mapObj)
	{
		Dict *d = mapObj->getProperties();
		if (mapObj->isScorch())
		{
			const Coord3D *pos = mapObj->getLocation();
			Vector3 loc(pos->x, pos->y, pos->z);
			Real radius = d->getReal(TheKey_objectRadius);
			Scorches type = (Scorches)d->getInt(TheKey_scorchType);
			m_terrainRenderObject->addScorch(loc, radius, type);
		}
		mapObj = mapObj->getNext();
	}

	if (m_waterRenderObject)
		m_waterRenderObject->load();
	return true;
}
