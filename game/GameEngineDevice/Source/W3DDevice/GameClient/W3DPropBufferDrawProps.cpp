// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// W3DPropBuffer::drawProps, retail 0x00702920, 1057 bytes. Zero Hour's body
// (W3DPropBuffer.cpp) with two additions, both also in Open BFME 2,
// W3DPropBufferDrawProps.cpp: each frame it invalidates the shroud status of
// the next 30 props, and it dims the object lighting by the cloud effect's
// level. The Zero Hour headers used by W3DPropBuffer.cpp do not have BFME 1's
// layouts for the light, the light environment and the cloud effect, so the
// body is compiled here against views with BFME 1's own offsets and slots.
//
// The 30-prop loop is a plain loop; the compiler unrolls it six times. The
// lighting scale goes through Vector3::operator*=.
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Vector3
{
public:
	Real X, Y, Z;
	__forceinline Vector3(void) {}
	__forceinline Vector3(const Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; }
	__forceinline Vector3(Real x, Real y, Real z) { X = x; Y = y; Z = z; }
	__forceinline Vector3 &operator = (const Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; return *this; }
	__forceinline void Set(Real x, Real y, Real z) { X = x; Y = y; Z = z; }
	__forceinline void Set(const Vector3 &that) { X = that.X; Y = that.Y; Z = that.Z; }
	__forceinline Vector3 &operator *= (Real k) { X = X*k; Y = Y*k; Z = Z*k; return *this; }
};
__forceinline Vector3 operator * (const Vector3 &a, Real k) { return Vector3(a.X*k, a.Y*k, a.Z*k); }
class Vector4
{
public:
	Real X, Y, Z, W;
	__forceinline Vector4(void) {}
	__forceinline void Set(Real x, Real y, Real z, Real w) { X = x; Y = y; Z = z; W = w; }
};

class Matrix3D
{
public:
	__forceinline Matrix3D(void) {}
	__forceinline void Set(const Vector3 &x, const Vector3 &y, const Vector3 &z, const Vector3 &pos)
	{
		Row[0].Set(x.X, y.X, z.X, pos.X);
		Row[1].Set(x.Y, y.Y, z.Y, pos.Y);
		Row[2].Set(x.Z, y.Z, z.Z, pos.Z);
	}
	Vector4 Row[3];
};

class LightClass
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual void s16();
	virtual void s17();
	virtual void s18();
	virtual void s19();
	virtual void s20();
	virtual void Set_Transform(const Matrix3D &m);	// slot 21
	void Set_Ambient(const Vector3 &color) { Ambient = color; }
	void Set_Diffuse(const Vector3 &color) { Diffuse = color; }
	void Set_Specular(const Vector3 &color) { Specular = color; }
private:
	char m_pad04[0xD8 - 0x04];
	Vector3 Ambient;	// +0xD8
	Vector3 Diffuse;	// +0xE4
	Vector3 Specular;	// +0xF0
};

class LightEnvironmentClass
{
public:
	LightEnvironmentClass(void);
	~LightEnvironmentClass(void);
	void Reset(const Vector3 &center, const Vector3 &ambient);
	void Add_Light(const LightClass &light);
private:
	char m_storage[0x228];
};

class CameraClass;
class MaterialPassClass;
class RenderInfoClass
{
public:
	void Push_Material_Pass(MaterialPassClass *matpass);
	void Pop_Material_Pass(void);
	CameraClass &Camera;
	char m_pad04[0x1C - 0x04];
	LightEnvironmentClass *light_environment;	// +0x1C
};

class RenderObjClass
{
public:
	virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
	virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
	virtual void s10(); virtual void s11();
	virtual void Render(RenderInfoClass &rinfo);	// slot 12
};

struct RGBColor { Real red, green, blue; };
enum { TIME_OF_DAY_COUNT = 5, MAX_GLOBAL_LIGHTS = 3 };
class GlobalData
{
public:
	struct TerrainLighting { RGBColor ambient; RGBColor diffuse; Coord3D lightPos; };
	char m_pad000[0x18];
	Bool m_showProps;	// +0x18
	char m_pad019[0x218 - 0x19];
	Int m_timeOfDay;	// +0x218
	char m_pad21C[0x4AC - 0x21C];
	TerrainLighting m_terrainObjectsLighting[TIME_OF_DAY_COUNT][MAX_GLOBAL_LIGHTS];	// +0x4AC
};
extern GlobalData *TheWritableGlobalData;

class CloudEffectSystem
{
public:
	virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
	virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
	virtual Bool slot28();
	virtual void s11(); virtual void s12();
	virtual void slot34(Vector3 *out);
};
extern CloudEffectSystem *TheCloudEffectSystem;

enum ObjectShroudStatus
{
	OBJECTSHROUD_INVALID,
	OBJECTSHROUD_CLEAR,
	OBJECTSHROUD_PARTIAL_CLEAR,
	OBJECTSHROUD_FOGGED,
	OBJECTSHROUD_SHROUDED
};

class Player
{
public:
	Int getPlayerIndex(void) const { return m_playerIndex; }
private:
	char m_pad00[0x24];
	Int m_playerIndex;	// +0x24
};
class PlayerList
{
public:
	Player *getLocalPlayer(void) { return m_local; }
private:
	char m_pad00[0x0C];
	Player *m_local;	// +0x0C
};
extern PlayerList *ThePlayerList;

class PartitionManager
{
public:
	ObjectShroudStatus getPropShroudStatusForPlayer(Int playerIndex, const Coord3D *loc) const;
};
// The shroud subsystem at 0x012ED5BC owns this pointer. The matched
// 0x008F7440 forwarder retains its PartitionManager receiver spelling.
class ShroudManager;
extern ShroudManager *TheShroudManager;

class W3DShroud;
class BaseHeightMapRenderObjClass
{
public:
	W3DShroud *getShroud(void) { return m_shroud; }
private:
	char m_pad[0x30B8];
	W3DShroud *m_shroud;	// +0x30B8
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

struct TProp
{
	RenderObjClass *m_robj;	// +0x00
	Int id;
	Coord3D location;	// +0x08
	Int propType;
	ObjectShroudStatus ss;	// +0x18
	Bool visible;	// +0x1C
	char m_pad1D[0x30 - 0x1D];
};

#define MAX_PROPS 4000

class W3DPropBuffer
{
public:
	void drawProps(RenderInfoClass &rinfo);
protected:
	void cull(CameraClass *camera);

	char m_pad00[0x04];
	TProp m_props[MAX_PROPS];	// +0x04
	Int m_numProps;	// +0x2EE04
	Bool m_anythingChanged;
	Bool m_initialized;
	Bool m_doCull;	// +0x2EE0A
	char m_pad2EE0B[0x2F710 - 0x2EE0B];
	MaterialPassClass *m_propShroudMaterialPass;	// +0x2F710
	Int m_shroudResetIndex;	// +0x2F714
	LightClass *m_light;	// +0x2F718
};

void W3DPropBuffer::drawProps(RenderInfoClass &rinfo)
{
	if (!TheWritableGlobalData->m_showProps)
		return;

	Int i;
	for (i = 0; i < 30; i++) {
		if (m_shroudResetIndex >= m_numProps)
			m_shroudResetIndex = 0;
		m_props[m_shroudResetIndex].ss = OBJECTSHROUD_INVALID;
		m_shroudResetIndex++;
	}

	if (m_doCull) {
		cull(&rinfo.Camera);
		m_doCull = false;
	}

	const GlobalData::TerrainLighting *objectLighting =
		TheWritableGlobalData->m_terrainObjectsLighting[TheWritableGlobalData->m_timeOfDay];
	Real scale = 1.0f;
	if (TheCloudEffectSystem && TheCloudEffectSystem->slot28()) {
		Vector3 level;
		TheCloudEffectSystem->slot34(&level);
		scale = 1.0f - level.X;
	}

	LightEnvironmentClass lightEnv;
	Vector3 center(0, 0, 0);
	Vector3 ambient(objectLighting[0].ambient.red, objectLighting[0].ambient.green, objectLighting[0].ambient.blue);
	ambient *= scale;
	lightEnv.Reset(center, ambient);
	Matrix3D mtx;
	for (i = 0; i < MAX_GLOBAL_LIGHTS; ++i)
	{
		m_light->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		Vector3 diffuse(objectLighting[i].diffuse.red, objectLighting[i].diffuse.green, objectLighting[i].diffuse.blue);
		diffuse *= scale;
		m_light->Set_Diffuse(diffuse);
		m_light->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		mtx.Set(Vector3(1.0f, 0.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f), Vector3(objectLighting[i].lightPos.x, objectLighting[i].lightPos.y, objectLighting[i].lightPos.z), Vector3(0.0f, 0.0f, 0.0f));
		m_light->Set_Transform(mtx);
		lightEnv.Add_Light(*m_light);
	}

	rinfo.light_environment = &lightEnv;

	for (i = 0; i < m_numProps; i++) {
		if (!m_props[i].visible) {
			continue;
		}
		if (m_props[i].m_robj == 0) {
			continue;
		}
		if (!ThePlayerList || !TheShroudManager) {
			m_props[i].ss = OBJECTSHROUD_CLEAR;
		}
		if (m_props[i].ss == OBJECTSHROUD_INVALID) {
			Int localPlayerIndex = ThePlayerList ? ThePlayerList->getLocalPlayer()->getPlayerIndex() : 0;
			m_props[i].ss = reinterpret_cast<const PartitionManager *>(TheShroudManager)->getPropShroudStatusForPlayer(localPlayerIndex, &m_props[i].location);
		}
		if (m_props[i].ss >= OBJECTSHROUD_SHROUDED) {
			continue;
		}
		if (m_props[i].ss <= OBJECTSHROUD_INVALID) {
			continue;
		}
		if (TheTerrainRenderObject->getShroud() && m_props[i].ss != OBJECTSHROUD_CLEAR) {
			rinfo.Push_Material_Pass(m_propShroudMaterialPass);
			m_props[i].m_robj->Render(rinfo);
			rinfo.Pop_Material_Pass();
		} else {
			m_props[i].m_robj->Render(rinfo);
		}
	}
	rinfo.light_environment = 0;
}
