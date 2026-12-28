// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Benchmark /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWAudio /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main 
// Retail RVA 0x007CE290. Two-stage road shader: base texture and shroud in
// pass 0, one noise texture in pass 1. The scaffolding follows the matched
// pixel-shader version in RoadShaderPixelShader_init.cpp.
// Identity: the vtable at 0x011288D0 has this function in slot 0 and
// RoadShader2Stage::reset (0x007CCDE0) in slot 1.

// stlport
#define __PLACEMENT_VEC_NEW_INLINE
#define Matrix4x4 Matrix4
// Get_String and Free_String stay private; the anonymous-namespace helpers call their pins directly.
#include "wwstring.h"
#include "dx8wrapper.h"
// The names below are protected in DX8Wrapper. A derived view reads them and keeps their link names.
struct DX8WrapperState : public DX8Wrapper
{
	using DX8Wrapper::RenderStates;
	using DX8Wrapper::TextureStageStates;
	using DX8Wrapper::matrix_changes;
	using DX8Wrapper::render_state_changes;
	using DX8Wrapper::texture_stage_state_changes;
};
extern "C" TCHAR *__identifier("?m_EmptyString@StringClass@@0PADA");
#define StringClassEmptyString __identifier("?m_EmptyString@StringClass@@0PADA")
#include "d3dx8math.h"
extern "C" void __identifier("?Release_Ref@TextureBaseClass@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Free_String@StringClass@@AAEXXZ")() throw(...);
extern "C" void __identifier("?Get_String@StringClass@@AAEXH_N@Z")() throw(...);

static __forceinline void releaseTextureRef(void *tex)
{
	union { void (*symbol)(); void (TextureBaseClass::*member)(); } call;
	call.symbol = &__identifier("?Release_Ref@TextureBaseClass@@QAEXXZ");
	(((TextureBaseClass *)tex)->*call.member)();
}

static __forceinline void callStringClassGetString(void *self, int initial_len, bool hint_temporary)
{
	union { void (*symbol)(); void (StringClass::*member)(int, bool); } call;
	call.symbol = &__identifier("?Get_String@StringClass@@AAEXH_N@Z");
	(((StringClass *)self)->*call.member)(initial_len, hint_temporary);
}

static __forceinline void callStringClassFreeString(void *self)
{
	union { void (*symbol)(); void (StringClass::*member)(); } call;
	call.symbol = &__identifier("?Free_String@StringClass@@AAEXXZ");
	(((StringClass *)self)->*call.member)();
}

extern "C" TCHAR __identifier("?m_NullChar@StringClass@@0DA");
#define g_bfmeCh1035 __identifier("?m_NullChar@StringClass@@0DA")

class BfmeHandleCX
{
	void *m_bfmeThing;

public:
	~BfmeHandleCX()
	{
		if (m_bfmeThing)
			releaseTextureRef(m_bfmeThing);
	}
	operator TextureBaseClass *&()
	{
		return *(TextureBaseClass **)&m_bfmeThing;
	}
	operator TextureBaseClass &()
	{
		return *(TextureBaseClass *)&m_bfmeThing;
	}
};

BfmeHandleCX __cdecl bfmeGet(int index);

namespace {
class BFMEValueName
{
	TCHAR *m_Buffer;

public:
	__forceinline BFMEValueName(int initial_len, bool hint_temporary)
		: m_Buffer(StringClassEmptyString)
	{
		callStringClassGetString(this, initial_len, hint_temporary);
		m_Buffer[0] = *(volatile TCHAR *)&g_bfmeCh1035;
	}

	~BFMEValueName()
	{
		callStringClassFreeString(this);
	}
};
}

typedef HRESULT (__stdcall *BFMESetTextureFn)(IDirect3DDevice8 *, DWORD, IDirect3DBaseTexture8 *);
typedef HRESULT (__stdcall *BFMESetTSSFn)(IDirect3DDevice8 *, DWORD, DWORD, DWORD);
typedef HRESULT (__stdcall *BFMESetRSFn)(IDirect3DDevice8 *, DWORD, DWORD);
enum { BFME_SET_TSS_SLOT = 67, BFME_SET_RS_SLOT = 57 };

#define BFME_SET_TSS(stage_, state_, value_)                                                 \
	if ((unsigned)(stage_) >= MAX_TEXTURE_STAGES) {                                          \
		IDirect3DDevice8 *tss_raw_ = DX8Wrapper::_Get_D3D_Device8();                         \
		(*(BFMESetTSSFn **)tss_raw_)[BFME_SET_TSS_SLOT](tss_raw_,                            \
			(stage_), (state_), (value_));                                                   \
		number_of_DX8_calls++;                                                               \
	} else if (DX8WrapperState::TextureStageStates[stage_][state_] != (unsigned)(value_)) {       \
		if (WW3D::Is_Snapshot_Activated()) {                                                 \
			BFMEValueName value_name(0, true);                                               \
			DX8Wrapper::Get_DX8_Texture_Stage_State_Value_Name(*(StringClass *)&value_name, \
				(D3DTEXTURESTAGESTATETYPE)(state_), (value_));                               \
			SNAPSHOT_SAY(("DX8 - SetTextureStageState(stage: %d, state: %s, value: %s)\n", \
				(stage_), DX8Wrapper::Get_DX8_Texture_Stage_State_Name(                    \
					(D3DTEXTURESTAGESTATETYPE)(state_)), value_name));                         \
		}                                                                                    \
		DX8WrapperState::TextureStageStates[stage_][state_] = (value_);                           \
		IDirect3DDevice8 *tss_device_ = DX8Wrapper::_Get_D3D_Device8();                      \
		(*(BFMESetTSSFn **)tss_device_)[BFME_SET_TSS_SLOT](tss_device_,                      \
			(stage_), (state_), (value_));                                                   \
		number_of_DX8_calls++;                                                               \
		DX8WrapperState::texture_stage_state_changes++;                                           \
	}

#define BFME_SET_RS(state_, value_)                                                          \
	if (DX8WrapperState::RenderStates[state_] != (unsigned)(value_)) {                            \
		if (WW3D::Is_Snapshot_Activated()) {                                                 \
			BFMEValueName value_name(0, true);                                               \
			DX8Wrapper::Get_DX8_Render_State_Value_Name(*(StringClass *)&value_name,                          \
				(D3DRENDERSTATETYPE)(state_), (value_));                                     \
		}                                                                                    \
		DX8WrapperState::RenderStates[state_] = (value_);                                         \
		IDirect3DDevice8 *rs_device_ = DX8Wrapper::_Get_D3D_Device8();                       \
		(*(BFMESetRSFn **)rs_device_)[BFME_SET_RS_SLOT](rs_device_, (state_), (value_));     \
		number_of_DX8_calls++;                                                               \
		DX8WrapperState::render_state_changes++;                                                  \
	}

class TextureObject
{
public:
	int m_head;							// +0x00
	unsigned short m_refs;				// +0x04
};

class TextureHandle
{
    void *m_texture;
public:
    ~TextureHandle() { if (m_texture) releaseTextureRef(m_texture); }
    operator TextureBaseClass *&() { return *(TextureBaseClass **)&m_texture; }
    operator TextureBaseClass &() { return *(TextureBaseClass *)&m_texture; }
};

// ?bfmeSetTexture@@YAXIABVTextureHandle@@@Z absent-from-retail
__forceinline void bfmeSetTexture(unsigned stage, const TextureHandle &texture)
{
    IDirect3DDevice8 *device = DX8Wrapper::_Get_D3D_Device8();
    (*(BFMESetTextureFn **)device)[65](device, stage, ((const TextureBaseClass &)texture).Peek_D3D_Base_Texture());
}

class W3DShroud
{
    char m_head[0x10];
    float m_cellWidth;
    float m_cellHeight;
    char m_texture18[4];
    void *m_dstTexture;
    int m_dstTextureWidth;
    int m_dstTextureHeight;
    char m_gap[4];
    float m_drawOriginX;
    float m_drawOriginY;
public:
    __declspec(noinline) TextureHandle getShroudTexture();
    float getCellWidth() { return m_cellWidth; }
    float getCellHeight() { return m_cellHeight; }
    int getTextureWidth() { return m_dstTextureWidth; }
    int getTextureHeight() { return m_dstTextureHeight; }
    float getDrawOriginX() { return m_drawOriginX; }
    float getDrawOriginY() { return m_drawOriginY; }
};

class WorldHeightMap;
class BaseHeightMapRenderObjClass
{
    char m_head[0x2ff4];
    WorldHeightMap *m_map;
    char m_gap[0x30b8-0x2ff8];
    W3DShroud *m_shroud;
public:
    W3DShroud *getShroud() { return m_shroud; }
    WorldHeightMap *getMap() { return m_map; }
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;


#include "Lib/BaseType.h"
#include "W3DDevice/GameClient/W3DShaderManager.h"
	enum { BFME_SAMP_ADDRESSU = 1, BFME_SAMP_ADDRESSV = 2, BFME_SAMP_MAGFILTER = 5,
	       BFME_SAMP_MINFILTER = 6, BFME_SAMP_MIPFILTER = 7, BFME_SAMP_MAXANISOTROPY = 10 };
	enum { BFME_SET_SAMP_SLOT = 69 };
#define BFME_SET_SAMP(stage_, type_, value_)                                                 \
	{                                                                                        \
		IDirect3DDevice8 *samp_device_ = DX8Wrapper::_Get_D3D_Device8();                      \
		(*(BFMESetTSSFn **)samp_device_)[BFME_SET_SAMP_SLOT](samp_device_,                    \
			(stage_), (type_), (value_));                                                     \
		number_of_DX8_calls++;                                                                \
		DX8WrapperState::texture_stage_state_changes++;                                            \
	}

void __cdecl setTerrainTextureFilters(unsigned stage);
void BoxSetTexture(unsigned stage, TextureBaseClass *&texture);

namespace {
struct FlatTerrainDeviceRva01340534 {
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void slot30() = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void slot37() = 0;
	virtual void slot38() = 0;
	virtual void slot39() = 0;
	virtual void slot40() = 0;
	virtual void slot41() = 0;
	virtual void slot42() = 0;
	virtual void slot43() = 0;
	virtual HRESULT __stdcall SetTransform(DWORD, const void*) = 0;
	virtual HRESULT __stdcall GetTransform(DWORD, void*) = 0;
	virtual void slot46() = 0;
	virtual void slot47() = 0;
	virtual void slot48() = 0;
	virtual void slot49() = 0;
	virtual void slot50() = 0;
	virtual void slot51() = 0;
	virtual void slot52() = 0;
	virtual void slot53() = 0;
	virtual void slot54() = 0;
	virtual void slot55() = 0;
	virtual void slot56() = 0;
	virtual HRESULT __stdcall SetRenderState(DWORD, DWORD) = 0;
	virtual void slot58() = 0;
	virtual void slot59() = 0;
	virtual void slot60() = 0;
	virtual void slot61() = 0;
	virtual void slot62() = 0;
	virtual void slot63() = 0;
	virtual void slot64() = 0;
	virtual HRESULT __stdcall SetTexture(DWORD, IDirect3DBaseTexture8*) = 0;
	virtual void slot66() = 0;
	virtual HRESULT __stdcall SetTextureStageState(DWORD, DWORD, DWORD) = 0;
	virtual void slot68() = 0;
	virtual HRESULT __stdcall SetSamplerState(DWORD, DWORD, DWORD) = 0;
};
__forceinline void bfmeFlatSetTransform(D3DTRANSFORMSTATETYPE type, const Matrix4x4 &m)
{
    DX8WrapperState::matrix_changes++;
    DX8Wrapper::_Get_D3D_Device8()->SetTransform(type, (const D3DMATRIX *)&m);
    number_of_DX8_calls++;
}
__forceinline D3DXMATRIX bfmeFlatMultiply(const D3DXMATRIX &a, const D3DXMATRIX &b)
{
    D3DXMATRIX result;
    D3DXMatrixMultiply(&result, &a, &b);
    return result;
}
#define BFME_FLAT_TEXTURE(stage, texture) ((FlatTerrainDeviceRva01340534 *)DX8Wrapper::_Get_D3D_Device8())->SetTexture(stage, texture)
} // namespace


class TerrainShader2Stage {
public:
    void updateNoise1(D3DXMATRIX *, D3DXMATRIX *, bool);
};
extern TerrainShader2Stage terrainShader2Stage;
struct Rva007DCF00Matrix { float m[16]; };
class Rva007DCF00TextureMatrix {
public:
    void build(Rva007DCF00Matrix *, Rva007DCF00Matrix *, bool);
};
class RoadShader2Stage {
	virtual int set007CE290(int pass);	// slot 0; the ILT order contradicts the plain name set
	virtual void reset();
	virtual int init();
	virtual int shutdown();
};

int RoadShader2Stage::set007CE290(int pass)
{
	BoxSetTexture(0, (TextureBaseClass *&)bfmeGet(0));
	BoxSetTexture(1, (TextureBaseClass *&)bfmeGet(1));
	//Force system to apply world/view transforms.
	DX8Wrapper::Apply_Render_State_Changes();

	if (pass == 0)
	{
		if ((TextureBaseClass *&)bfmeGet(1) != 0) {
			BFME_FLAT_TEXTURE(1, ((TextureBaseClass &)bfmeGet(1)).Peek_D3D_Base_Texture());
		}
		BFME_SET_TSS(1, D3DTSS_TEXCOORDINDEX, 0);
		W3DShroud *shroud = TheTerrainRenderObject->getShroud();
		if (shroud) {
			{
				D3DXMATRIX inv;
				float det;
				Matrix4x4 curView;
				DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
				D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
				D3DXMATRIX scale,offset;
				//We need to make all world coordinates be relative to the heightmap data origin since that
				//is where the shroud begins.
				float xoffset = 0;
				float yoffset = 0;
				float width=shroud->getCellWidth();
				float height=shroud->getCellHeight();
				if (TheTerrainRenderObject->getMap())
				{	//subtract origin position from all coordinates.  Origin is shifted by 1 cell width/height to allow for unused border texels.
					xoffset = -(float)shroud->getDrawOriginX() + width;
					yoffset = -(float)shroud->getDrawOriginY() + height;
				}
				D3DXMatrixTranslation(&offset, xoffset, yoffset,0);
				width = 1.0f/(width*shroud->getTextureWidth());
				height = 1.0f/(height*shroud->getTextureHeight());
				D3DXMatrixScaling(&scale, width, height, 1);
				*((D3DXMATRIX *)&curView) = bfmeFlatMultiply(bfmeFlatMultiply(inv, offset), scale);
				bfmeFlatSetTransform(D3DTS_TEXTURE1, curView);
			}
			BFME_SET_TSS(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
			BFME_SET_TSS(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
			if ((TextureBaseClass *&)shroud->getShroudTexture() != 0) {
				bfmeSetTexture(1, shroud->getShroudTexture());
			}
		}
		BFME_SET_TSS(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
		BFME_SET_TSS(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
		BFME_SET_TSS(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
		BFME_SET_TSS(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
		BFME_SET_SAMP(1, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		BFME_SET_SAMP(1, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);

		if ((TextureBaseClass *&)bfmeGet(0) != 0) {
			BFME_FLAT_TEXTURE(0, ((TextureBaseClass &)bfmeGet(0)).Peek_D3D_Base_Texture());
		}
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
		BFME_SET_TSS(0, D3DTSS_TEXCOORDINDEX, 0);
		setTerrainTextureFilters(0);
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
		BFME_SET_TSS(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		BFME_SET_TSS(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		BFME_SET_TSS(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
		BFME_SET_TSS(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		BFME_SET_TSS(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
		BFME_SET_TSS(0, D3DTSS_TEXCOORDINDEX, 0);

		BFME_SET_RS(D3DRS_ALPHABLENDENABLE, TRUE);	//blend roads into terrain
		BFME_SET_RS(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		BFME_SET_RS(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	}	//pass 0
	else
	{	//pass 1, apply additional noise pass
		if ((TextureBaseClass *&)bfmeGet(0) != 0) {
			BoxSetTexture(0, (TextureBaseClass *&)bfmeGet(0));
		}
		bool hasNoise1 = (TextureBaseClass *&)bfmeGet(1) != 0;

		Matrix4x4 curView;
		DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
		D3DXMATRIX inv;
		float det;
		D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);

		if (hasNoise1) {
			BoxSetTexture(1, (TextureBaseClass *&)bfmeGet(1));
			terrainShader2Stage.updateNoise1(((D3DXMATRIX*)&curView),&inv, false);	//update curView with texture matrix
		} else {
			BoxSetTexture(1, (TextureBaseClass *&)bfmeGet(2));
			((Rva007DCF00TextureMatrix *)&terrainShader2Stage)->build((Rva007DCF00Matrix *)&curView, (Rva007DCF00Matrix *)&inv, false);	//update curView with texture matrix
		}
		DX8Wrapper::Apply_Render_State_Changes();

		BFME_SET_TSS(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
		BFME_SET_TSS(0, D3DTSS_TEXCOORDINDEX, 0);
		BFME_SET_TSS(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
		// Two output coordinates are used.
		BFME_SET_TSS(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
		BFME_SET_SAMP(1, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
		BFME_SET_SAMP(1, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
		BFME_SET_SAMP(0, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);

		//Force color channel to white by copying the alpha into RGB
		BFME_SET_TSS(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(0, D3DTSS_COLORARG2, D3DTA_TEXTURE|D3DTA_ALPHAREPLICATE);
		BFME_SET_TSS(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
		BFME_SET_TSS(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
		BFME_SET_TSS(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

		BFME_SET_TSS(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
		BFME_SET_TSS(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
		BFME_SET_TSS(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		BFME_SET_TSS(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
		BFME_SET_TSS(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);

		BFME_SET_RS(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
		BFME_SET_RS(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

		bfmeFlatSetTransform(D3DTS_TEXTURE1, curView);
	}

	BFME_SET_RS(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	BFME_SET_RS(D3DRS_ZWRITEENABLE, FALSE);
	BFME_SET_RS(D3DRS_LIGHTING, FALSE);
	setTerrainTextureFilters(0);
	BFME_SET_RS(D3DRS_ALPHABLENDENABLE, TRUE);
	return TRUE;
}
