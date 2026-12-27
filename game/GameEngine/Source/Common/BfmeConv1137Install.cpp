// cl: /O2 /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
//
// BfmeB1137::Install_Materials, retail 0x006E2AC0 (13,048 bytes): vtable
// 0x0111E23C slot 2 through ILT 0x0003B1CE, next to UnInstall_Materials
// (0x006E1EB0) in slot 3. The body is Open BFME 2's
// BfmeConv1137InstallMaterials.cpp with BFME 1's differences: the device keeps
// eight cached texture stages, the view matrix is read straight from the device,
// and mode 2 fades the cloud alpha itself, once per client frame.
//
// Mode 1 sets four texture stages for cloud shadows (drift and rotation across
// the map, a scrolling noise layer, and the growing hole of stage 3); mode 2
// projects one scrolling texture blended by the fade alpha.
#include "ascii_string.h"
#include "color.h"

typedef unsigned long DWORD;

struct D3DXMATRIX;
extern "C" D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *, const D3DXMATRIX *, const D3DXMATRIX *);
struct D3DXMATRIX
{
	float m[4][4];
	D3DXMATRIX() {}
	__forceinline D3DXMATRIX operator*(const D3DXMATRIX &other) const
	{
		D3DXMATRIX result;
		D3DXMatrixMultiply(&result, this, &other);
		return result;
	}
};
struct D3DXVECTOR3 { float x, y, z; };
struct D3DXVECTOR4 { float x, y, z, w; };
struct D3DXPLANE { float a, b, c, d; };
extern "C" D3DXMATRIX *__stdcall D3DXMatrixInverse(D3DXMATRIX *, float *, const D3DXMATRIX *);
extern "C" D3DXMATRIX *__stdcall D3DXMatrixTranslation(D3DXMATRIX *, float, float, float);
extern "C" D3DXMATRIX *__stdcall D3DXMatrixScaling(D3DXMATRIX *, float, float, float);
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationZ(D3DXMATRIX *, float);
extern "C" D3DXVECTOR4 *__stdcall D3DXVec3Transform(D3DXVECTOR4 *, const D3DXVECTOR3 *, const D3DXMATRIX *);
extern "C" D3DXPLANE *__stdcall D3DXPlaneFromPointNormal(D3DXPLANE *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);

static __forceinline D3DXMATRIX * D3DXMatrixIdentity(D3DXMATRIX *pOut)
{
	pOut->m[0][1] = pOut->m[0][2] = pOut->m[0][3] =
	pOut->m[1][0] = pOut->m[1][2] = pOut->m[1][3] =
	pOut->m[2][0] = pOut->m[2][1] = pOut->m[2][3] =
	pOut->m[3][0] = pOut->m[3][1] = pOut->m[3][2] = 0.0f;

	pOut->m[0][0] = pOut->m[1][1] = pOut->m[2][2] = pOut->m[3][3] = 1.0f;
	return pOut;
}

class WWMath
{
public:
	static __forceinline float Sqrt(float val)
	{
		float retval;
		__asm {
			fld [val]
			fsqrt
			fstp [retval]
		}
		return retval;
	}
};

struct IDirect3DDevice8;
struct IDirect3DDevice8Vtbl
{
	void *m_pad00[0xB0 / 4];
	int (__stdcall *SetTransform)(IDirect3DDevice8 *, DWORD, const D3DXMATRIX *);	// +0xB0
	int (__stdcall *GetTransform)(IDirect3DDevice8 *, DWORD, D3DXMATRIX *);			// +0xB4
	void *m_padB8[(0xE4 - 0xB8) / 4];
	int (__stdcall *SetRenderState)(IDirect3DDevice8 *, DWORD, DWORD);				// +0xE4
	void *m_padE8[(0x10C - 0xE8) / 4];
	int (__stdcall *SetTextureStageState)(IDirect3DDevice8 *, DWORD, DWORD, DWORD);	// +0x10C
	void *m_pad110;
	int (__stdcall *SetSamplerState)(IDirect3DDevice8 *, DWORD, DWORD, DWORD);		// +0x114
};
struct IDirect3DDevice8 { IDirect3DDevice8Vtbl *v; };

class StringClass
{
public:
	StringClass(int initial_len, bool hint_temporary) : m_Buffer(m_EmptyString)
	{
		Get_String(initial_len, hint_temporary);
		m_Buffer[0] = m_NullChar;
	}
	~StringClass() { Free_String(); }
private:
	char *m_Buffer;
	void Free_String();
	void Get_String(int new_len, bool is_temp);
	static char m_NullChar;
	static char *m_EmptyString;
};

class WW3D
{
	friend class BfmeB1137;
public:
	static bool Is_Snapshot_Activated() { return SnapshotActivated; }
private:
	static bool SnapshotActivated;
	static unsigned SyncTime;
};

class ShaderClass { protected: static bool ShaderDirty; };
struct ShaderClassState : public ShaderClass { using ShaderClass::ShaderDirty; };

class VertexMaterialClass
{
public:
	enum PresetType { PRELIT_DIFFUSE = 0 };
	static VertexMaterialClass *Get_Preset(PresetType type);
	virtual void Delete_This(void);
	void Add_Ref(void) { ++NumRefs; }
	void Release_Ref(void) { if (--NumRefs == 0) Delete_This(); }
private:
	int NumRefs;
};
extern "C" char __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A")[]; // 0x01340EC4
#define ScreenMaterial (*(VertexMaterialClass * *)(__identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A") + 4))

extern unsigned number_of_DX8_calls;

class DX8Wrapper
{
public:
	enum ChangedStates { MATERIAL_CHANGED = 1 << 14 };
	static void Apply_Render_State_Changes(void);
	static void Invalidate_Cached_Render_States(void);
	static void Get_DX8_Render_State_Value_Name(StringClass &name, unsigned long state, unsigned value);
	static void Get_DX8_Texture_Stage_State_Value_Name(StringClass &name, unsigned long state, unsigned value);

	static __forceinline void Set_Material(const VertexMaterialClass *material)
	{
		VertexMaterialClass *newMaterial = const_cast<VertexMaterialClass *>(material);
		if (newMaterial) newMaterial->Add_Ref();
		if (ScreenMaterial) ScreenMaterial->Release_Ref();
		ScreenMaterial = newMaterial;
		render_state_changed |= MATERIAL_CHANGED;
	}
	static __forceinline void Set_DX8_Render_State(unsigned long state, unsigned value)
	{
		if (RenderStates[state] == value) return;
		if (WW3D::Is_Snapshot_Activated()) {
			StringClass value_name(0, true);
			Get_DX8_Render_State_Value_Name(value_name, state, value);
		}
		RenderStates[state] = value;
		D3DDevice->v->SetRenderState(D3DDevice, state, value);
		number_of_DX8_calls++;
		render_state_changes++;
	}
	static __forceinline void Set_DX8_Texture_Stage_State(unsigned stage, unsigned long state, unsigned value)
	{
		if (stage >= 8) {
			D3DDevice->v->SetTextureStageState(D3DDevice, stage, state, value);
			number_of_DX8_calls++;
			return;
		}
		if (TextureStageStates[stage][state] == value) return;
		if (WW3D::Is_Snapshot_Activated()) {
			StringClass value_name(0, true);
			Get_DX8_Texture_Stage_State_Value_Name(value_name, state, value);
		}
		TextureStageStates[stage][state] = value;
		D3DDevice->v->SetTextureStageState(D3DDevice, stage, state, value);
		number_of_DX8_calls++;
		texture_stage_state_changes++;
	}
	static __forceinline void Set_DX8_Sampler_State(unsigned stage, DWORD type, unsigned value)
	{
		D3DDevice->v->SetSamplerState(D3DDevice, stage, type, value);
		number_of_DX8_calls++;
		texture_stage_state_changes++;
	}
	static __forceinline void _Get_DX8_Transform(DWORD state, D3DXMATRIX &matrix)
	{
		D3DDevice->v->GetTransform(D3DDevice, state, &matrix);
		number_of_DX8_calls++;
	}
	static __forceinline void SetMatrix(unsigned state, const D3DXMATRIX &matrix)
	{
		++matrix_changes;
		D3DDevice->v->SetTransform(D3DDevice, state, &matrix);
		++number_of_DX8_calls;
	}

protected:
	static IDirect3DDevice8 *D3DDevice;
	static unsigned RenderStates[];
	static unsigned TextureStageStates[][32];
	static unsigned render_state_changed;
	static unsigned render_state_changes;
	static unsigned texture_stage_state_changes;
	static unsigned matrix_changes;
};

class TextureBaseClass
{
public:
	void Release_Ref();
};
void BoxSetTexture(unsigned int stage, TextureBaseClass *&texture);

// The texture lookup 0x0090E910 returns its counted pointer by value.
class BFMEWaterTrackTextureHandle
{
public:
	~BFMEWaterTrackTextureHandle()
	{
		if (value)
			value->Release_Ref();
	}
	TextureBaseClass *value;
};
BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char *name, int, int);

class TextureFilterClass
{
public:
	enum FilterType { FILTER_TYPE_NONE };
	int m_minFilter;
	int m_magFilter;
	int m_mipFilter;
	int m_uAddressMode;
	int m_vAddressMode;
	void Set_Mip_Mapping(FilterType mip);
	void Set_U_Addr_Mode(int mode) { m_uAddressMode = mode; }
	void Set_V_Addr_Mode(int mode) { m_vAddressMode = mode; }
};
class ShroudFilter : public TextureFilterClass {};
class ShroudTexture { public: ShroudFilter *getFilter(); };

class TextureHolder
{
public:
	void bind(const BFMEWaterTrackTextureHandle &other);
	ShroudFilter *getFilter() { return ((ShroudTexture *)this)->getFilter(); }
	TextureBaseClass *ptr;
};

struct WorldHeightMap
{
	char before_08[8];
	int width;
	int height;
};
class BaseHeightMapRenderObjClass
{
public:
	char before_2ff4[0x2FF4];
	WorldHeightMap *map;
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

struct Rva006E1C80Pair { float x, y; };
class Rva006E1C80Owner { public: void copyTo(Rva006E1C80Pair *out) const throw(); };
class Rva0040B2E0 { public: float scale() const; };

// The four texture name getters of the cloud settings; their owner is only
// known by address.
class Rva006E2220 { public: AsciiString copyString(); };
class Rva006E2250 { public: AsciiString copyString(); };
class Rva006E2280 { public: AsciiString copyString(); };
class Rva006E22B0 { public: AsciiString copyString(); };

class CloudEffectSystem
{
public:
	float getHoleTexelSize() const { return m_holeTexelSize; }
	float getHoleGrowth() const { return m_holeGrowth; }
	char before_18[0x18];
	float m_rotation;	// +0x18
	char before_24[8];
	float m_holeTexelSize;	// +0x24
	float m_holeGrowth;	// +0x28
	char before_b0[0xB0 - 0x2C];
	int m_fadeState;	// +0xB0
	int m_alpha;		// +0xB4
};
extern CloudEffectSystem *TheCloudEffectSystem;

class Rva006E1BD0 { public: static int s_value; };
struct RetailGlobalWeatherSystem { char before_0c[0xC]; int m_textureChoice; };
extern RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
class GameLogic { public: char before_3c[0x3C]; int m_frame; };
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")
#define SLOTS4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
class GameClient
{
public:
	SLOTS4(a) SLOTS4(b) SLOTS4(c) SLOTS4(d) SLOTS4(e) SLOTS4(f) virtual void g0(); virtual void g1();
	virtual int getFrame();	// +0x68
};
extern GameClient *TheGameClient;

class BfmeB1137
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void Install_Materials(void) const;
	virtual void UnInstall_Materials(void) const;

	char before_38[0x34];
	mutable float m_driftFraction;
	mutable float m_holeGrowth;
	mutable float m_holeTexelSize;
	mutable int m_lastSyncTime;
	char before_4c[4];
	mutable float m_scrollU;
	mutable float m_scrollV;
	char before_58[4];
	mutable TextureHolder m_cloudTexture;
	mutable TextureHolder m_alternateTexture;
	mutable TextureHolder m_noiseTexture;
	mutable TextureHolder m_holeTexture;
	mutable bool m_installed;
	bool m_cloudStagesEnabled;
	bool m_holeStageEnabled;
	mutable D3DXVECTOR3 m_planePoint;
	mutable D3DXVECTOR3 m_planeNormal;
	mutable D3DXPLANE m_cloudPlane;
	mutable D3DXMATRIX m_worldToCloud;
	mutable float m_halfWorldWidth;
	mutable float m_halfWorldHeight;
	char before_e0[4];
	mutable float m_holeHalfExtent;
	mutable int m_lastFrame;
};

void BfmeB1137::Install_Materials(void) const
{
	if (!Rva006E1BD0::s_value || !TheGlobalWeatherSystem)
		return;

	DX8Wrapper::Invalidate_Cached_Render_States();
	ShaderClassState::ShaderDirty = true;
	VertexMaterialClass *presetMaterial = VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
	DX8Wrapper::Set_Material(presetMaterial);
	if (presetMaterial)
		presetMaterial->Release_Ref();
	DX8Wrapper::Apply_Render_State_Changes();

	if (Rva006E1BD0::s_value == 1)
	{
		if (!m_cloudTexture.ptr)
		{
			m_cloudTexture.bind(BFMEGetWaterTrackTexture((char *)((Rva006E2220 *)TheCloudEffectSystem)->copyString().str(), 0, 0));
			m_cloudTexture.getFilter()->Set_U_Addr_Mode(0);
			m_cloudTexture.getFilter()->Set_V_Addr_Mode(0);
			m_cloudTexture.getFilter()->Set_Mip_Mapping((TextureFilterClass::FilterType)0);
		}
		if (!m_noiseTexture.ptr)
		{
			m_noiseTexture.bind(BFMEGetWaterTrackTexture((char *)((Rva006E2280 *)TheCloudEffectSystem)->copyString().str(), 0, 0));
			m_noiseTexture.getFilter()->Set_U_Addr_Mode(1);
			m_noiseTexture.getFilter()->Set_V_Addr_Mode(1);
			m_noiseTexture.getFilter()->Set_Mip_Mapping((TextureFilterClass::FilterType)0);
		}
		if (!m_holeTexture.ptr)
		{
			m_holeTexture.bind(BFMEGetWaterTrackTexture((char *)((Rva006E22B0 *)TheCloudEffectSystem)->copyString().str(), 0, 0));
			m_holeTexture.getFilter()->Set_U_Addr_Mode(1);
			m_holeTexture.getFilter()->Set_V_Addr_Mode(1);
			m_holeTexture.getFilter()->Set_Mip_Mapping((TextureFilterClass::FilterType)0);
		}
		BoxSetTexture(0, m_cloudTexture.ptr);
		BoxSetTexture(1, m_cloudTexture.ptr);
		BoxSetTexture(2, m_noiseTexture.ptr);
		BoxSetTexture(3, m_holeTexture.ptr);

		DX8Wrapper::Set_DX8_Render_State(15, 0);
		if (!m_cloudStagesEnabled)
		{
			DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 1);
			return;
		}
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 4, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 5, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 6, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 3);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 3, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 4, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 5, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 6, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 1, 0x13);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 3, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 4, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 5, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 6, 1);
		if (!m_holeStageEnabled)
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 1, 1);
		else
		{
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 1, 0x13);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 2, 2);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 3, 1);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 4, 2);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 5, 2);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 6, 1);
		}
		DX8Wrapper::Set_DX8_Render_State(23, 4);
		DX8Wrapper::Set_DX8_Render_State(14, 0);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 11, 0x20000);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 24, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 11, 0x20000);
		DX8Wrapper::Set_DX8_Texture_Stage_State(2, 24, 2);
		if (!m_holeStageEnabled)
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 24, 0);
		else
		{
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 11, 0x20000);
			DX8Wrapper::Set_DX8_Texture_Stage_State(3, 24, 2);
		}

		D3DXMATRIX inv;
		float det;
		D3DXMATRIX view;
		DX8Wrapper::_Get_DX8_Transform(2, view);
		D3DXMatrixInverse(&inv, &det, &view);

		D3DXMATRIX driftTransform;
		D3DXMatrixIdentity(&driftTransform);
		WorldHeightMap *map = TheTerrainRenderObject->map;
		int width = map->width;
		int height = map->height;
		bool alreadyUpdatedThisFrame = false;
		int currentFrame = TheBfmeGameLogic->m_frame;
		if (m_lastFrame == currentFrame)
			alreadyUpdatedThisFrame = true;
		m_lastFrame = currentFrame;
		if (!alreadyUpdatedThisFrame)
			m_driftFraction += ((Rva0040B2E0 *)TheCloudEffectSystem)->scale();
		if (m_driftFraction > 1.0f)
			m_driftFraction = 1.0f;
		float mapDiagonal = WWMath::Sqrt((float)(height * height + width * width));
		float drift = mapDiagonal * m_driftFraction * 10.0f;
		driftTransform.m[3][0] -= drift;

		float worldWidth = (float)width * 10.0f;
		float worldHeight = (float)height * 10.0f;
		float halfWorldWidth;
		float halfWorldHeight;
		D3DXMATRIX rotationTransform;
		D3DXMATRIX centerTranslation;
		D3DXMATRIX shiftTransform;
		D3DXMATRIX negativeCenterTranslation;
		D3DXMATRIX centeredRotation;
		D3DXMATRIX scaledWorldTransform;
		D3DXMATRIX worldTransform;
		D3DXMATRIX scroll;
		D3DXMATRIX scale;
		D3DXMatrixScaling(&scale, 1.0f / worldWidth, 1.0f / worldHeight, 1.0f);
		float rotation = TheCloudEffectSystem->m_rotation;
		D3DXMatrixRotationZ(&rotationTransform, rotation);
		halfWorldHeight = worldHeight * 0.5f;
		halfWorldWidth = worldWidth * 0.5f;
		D3DXMatrixTranslation(&centerTranslation, halfWorldWidth, halfWorldHeight, 0.0f);
		D3DXMatrixTranslation(&shiftTransform, mapDiagonal * 5.0f, 0.0f, 0.0f);
		D3DXMatrixIdentity(&negativeCenterTranslation);
		negativeCenterTranslation.m[3][0] = worldWidth * -0.5f;
		negativeCenterTranslation.m[3][1] = worldHeight * -0.5f;

		centeredRotation = negativeCenterTranslation * rotationTransform * centerTranslation;
		worldTransform = centeredRotation * shiftTransform * driftTransform;
		scaledWorldTransform = worldTransform * scale;
		view = inv * scaledWorldTransform;
		DX8Wrapper::SetMatrix(0x12, view);

		float centerX = (float)width * 0.5f;
		centerX *= 10.0f;
		float centerY = (float)height * 0.5f;
		centerY *= 10.0f;
		m_worldToCloud = worldTransform;
		D3DXMatrixInverse(&worldTransform, &det, &worldTransform);
		D3DXVECTOR3 centerPoint;
		centerPoint.x = centerX;
		centerPoint.y = centerY;
		centerPoint.z = 0.0f;
		D3DXVECTOR4 transformedCenter;
		D3DXVec3Transform(&transformedCenter, &centerPoint, &worldTransform);
		m_planePoint.x = transformedCenter.x;
		m_planePoint.y = transformedCenter.y;
		m_planePoint.z = transformedCenter.z;
		m_planeNormal.x = worldTransform.m[0][0];
		m_planeNormal.y = worldTransform.m[0][1];
		m_planeNormal.z = worldTransform.m[0][2];
		D3DXPlaneFromPointNormal(&m_cloudPlane, &m_planePoint, &m_planeNormal);

		int last = m_lastSyncTime;
		m_lastSyncTime = WW3D::SyncTime;
		int elapsed = m_lastSyncTime - last;
		if (alreadyUpdatedThisFrame)
			elapsed = 0;
		{
		Rva006E1C80Pair wind;
		((Rva006E1C80Owner *)TheCloudEffectSystem)->copyTo(&wind);
		float elapsedSyncTicksFloat = (float)elapsed;
		m_scrollU += wind.x * elapsedSyncTicksFloat * 0.002f;
		m_scrollV += wind.y * elapsedSyncTicksFloat * 0.002f;
		}
		while (m_scrollU > 1.0f)
			m_scrollU -= 1.0f;
		while (m_scrollV > 1.0f)
			m_scrollV -= 1.0f;
		while (m_scrollU < -1.0f)
			m_scrollU += 1.0f;
		while (m_scrollV < -1.0f)
			m_scrollV += 1.0f;

		D3DXMatrixTranslation(&scroll, m_scrollU, m_scrollV, 0.0f);
		D3DXMatrixScaling(&scale, 0.0031746032f, 0.0031746032f, 1.0f);
		view = inv * scale * scroll;
		DX8Wrapper::SetMatrix(0x10, view);

		if (m_holeStageEnabled)
		{
			m_halfWorldWidth = halfWorldWidth;
			m_halfWorldHeight = halfWorldHeight;
			D3DXMATRIX originTranslation;
			D3DXMatrixTranslation(&originTranslation, 0.0f - m_halfWorldWidth, 0.0f - m_halfWorldHeight, 0.0f);
			D3DXMATRIX textureCenterTranslation;
			D3DXMatrixTranslation(&textureCenterTranslation, 0.5f, 0.5f, 0.0f);
			float cloudRadius = TheCloudEffectSystem->getHoleTexelSize() + m_holeGrowth * 0.1f + 0.15000000596046448 * m_holeGrowth * m_holeGrowth;
			m_holeTexelSize = cloudRadius;
			if (!m_installed)
			{
				if (cloudRadius > 100.0f)
					m_holeTexelSize = 100.0f;
				else if (!alreadyUpdatedThisFrame)
				{
					float growthIncrement = TheCloudEffectSystem->getHoleGrowth();
					const float &growthAccumulator = m_holeGrowth;
					m_holeGrowth = growthAccumulator + growthIncrement;
				}
			}
			float worldTexelWidth = m_holeTexelSize;
			float worldTexelHeight = m_holeTexelSize;
			float widthScale = 1.0f / (worldTexelWidth * 128.0f);
			float heightScale = 1.0f / (worldTexelHeight * 128.0f);
			D3DXMatrixScaling(&scale, widthScale, heightScale, 1);
			view = inv * originTranslation * scale * textureCenterTranslation;
			DX8Wrapper::SetMatrix(0x13, view);
			m_holeHalfExtent = m_holeTexelSize * 64.0f;
		}
		DX8Wrapper::Set_DX8_Render_State(27, 1);
		DX8Wrapper::Set_DX8_Render_State(19, 1);
		DX8Wrapper::Set_DX8_Render_State(20, 3);
		m_installed = true;
	}
	else if (Rva006E1BD0::s_value == 2)
	{
		int currentFrame = TheGameClient->getFrame();
		bool alreadyUpdatedThisFrame = false;
		if (m_lastFrame == currentFrame)
			alreadyUpdatedThisFrame = true;
		m_lastFrame = currentFrame;
		CloudEffectSystem *cloud = TheCloudEffectSystem;
		if (cloud->m_fadeState == 1)
		{
			if (!alreadyUpdatedThisFrame)
				--cloud->m_alpha;
			if (cloud->m_alpha <= 0)
			{
				cloud->m_alpha = 0;
				cloud->m_fadeState = 2;
			}
		}
		else if (cloud->m_fadeState == 3)
		{
			if (!alreadyUpdatedThisFrame)
				++cloud->m_alpha;
			if (cloud->m_alpha >= 255)
			{
				cloud->m_alpha = 255;
				cloud->m_fadeState = 0;
			}
		}
		if (!m_cloudTexture.ptr)
		{
			m_cloudTexture.bind(BFMEGetWaterTrackTexture((char *)((Rva006E2220 *)TheCloudEffectSystem)->copyString().str(), 0, 0));
			m_cloudTexture.getFilter()->Set_U_Addr_Mode(0);
			m_cloudTexture.getFilter()->Set_V_Addr_Mode(0);
			m_cloudTexture.getFilter()->Set_Mip_Mapping((TextureFilterClass::FilterType)0);
		}
		if (!m_alternateTexture.ptr)
		{
			m_alternateTexture.bind(BFMEGetWaterTrackTexture((char *)((Rva006E2250 *)TheCloudEffectSystem)->copyString().str(), 0, 0));
			m_alternateTexture.getFilter()->Set_U_Addr_Mode(0);
			m_alternateTexture.getFilter()->Set_V_Addr_Mode(0);
			m_alternateTexture.getFilter()->Set_Mip_Mapping((TextureFilterClass::FilterType)0);
		}
		if (TheGlobalWeatherSystem->m_textureChoice == 1)
			BoxSetTexture(0, m_alternateTexture.ptr);
		else
			BoxSetTexture(0, m_cloudTexture.ptr);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 7);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 3);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 4, 7);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 5, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 6, 3);
		DX8Wrapper::Set_DX8_Sampler_State(0, 6, 2);
		DX8Wrapper::Set_DX8_Sampler_State(0, 5, 2);
		DX8Wrapper::Set_DX8_Sampler_State(0, 7, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 11, 0x20000);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 24, 2);

		D3DXMATRIX inv;
		D3DXMATRIX view;
		DX8Wrapper::_Get_DX8_Transform(2, view);
		float det;
		D3DXMatrixInverse(&inv, &det, &view);

		int last = m_lastSyncTime;
		m_lastSyncTime = WW3D::SyncTime;
		int elapsed = m_lastSyncTime - last;
		if (alreadyUpdatedThisFrame)
			elapsed = 0;
		{
		Rva006E1C80Pair wind;
		((Rva006E1C80Owner *)TheCloudEffectSystem)->copyTo(&wind);
		m_scrollU += elapsed * wind.x * 0.001f;
		m_scrollV += elapsed * wind.y * 0.001f;
		}
		while (m_scrollU > 1.0f)
			m_scrollU -= 1.0f;
		while (m_scrollV > 1.0f)
			m_scrollV -= 1.0f;
		while (m_scrollU < -1.0f)
			m_scrollU += 1.0f;
		while (m_scrollV < -1.0f)
			m_scrollV += 1.0f;

		D3DXMATRIX scroll;
		D3DXMatrixTranslation(&scroll, m_scrollU, m_scrollV, 0.0f);
		D3DXMATRIX scale;
		D3DXMatrixScaling(&scale, 0.00078125f, 0.00078125f, 1.0f);
		view = inv * scale * scroll;
		DX8Wrapper::SetMatrix(0x10, view);

		DX8Wrapper::Set_DX8_Render_State(23, 4);
		DX8Wrapper::Set_DX8_Render_State(14, 0);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 4, 1);
				DX8Wrapper::Set_DX8_Render_State(15, 1);
		DX8Wrapper::Set_DX8_Render_State(24, cloud->m_alpha);
		DX8Wrapper::Set_DX8_Render_State(25, 7);
		DX8Wrapper::Set_DX8_Render_State(26, 1);
		{
		RGBColor renderColor;
		renderColor.red = renderColor.green = renderColor.blue = (float)cloud->m_alpha * (1.0f / 255.0f);
		unsigned packedRenderColor = renderColor.getAsInt();
		DX8Wrapper::Set_DX8_Render_State(60, packedRenderColor | 0xFF000000);
		}
		DX8Wrapper::Set_DX8_Render_State(27, 1);
		DX8Wrapper::Set_DX8_Render_State(19, 1);
		DX8Wrapper::Set_DX8_Render_State(20, 3);
		m_installed = true;
	}
}
