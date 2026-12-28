// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Benchmark /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWAudio /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
#define HEAP_ZERO_MEMORY 8
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// W3DFlatTerrainShaderPixelShader::set, retail 0x007C7FD0 (12,130 bytes): the pixel
// shader path for terrain drawn as flat, pre-blended tiles. It is the BFME version of
// FlatTerrainShaderPixelShader::set in Zero Hour's W3DShaderManager.cpp.
// Identity: targets/game/reverse/identity_evidence/007c7fd0-w3d-flat-terrain-pixel-shader.md

// The state caches and counters updated in line below are protected statics of
// DX8Wrapper. Confined to this include so no later member is re-mangled.
// Get_String and Free_String stay private; the anonymous-namespace helpers call their pins directly.
#include "wwstring.h"
#include "dx8wrapper.h"
// The names below are protected in DX8Wrapper. A derived view reads them and keeps their link names.
struct DX8WrapperState : public DX8Wrapper
{
	using DX8Wrapper::Pixel_Shader_Constants;
	using DX8Wrapper::RenderStates;
	using DX8Wrapper::TextureStageStates;
	using DX8Wrapper::matrix_changes;
	using DX8Wrapper::render_state_changes;
	using DX8Wrapper::texture_stage_state_changes;
};
extern "C" TCHAR *__identifier("?m_EmptyString@StringClass@@0PADA");
#define StringClassEmptyString __identifier("?m_EmptyString@StringClass@@0PADA")
#include "Lib/BaseType.h"
#include "W3DDevice/GameClient/W3DShaderManager.h"
#define W3DShroud W3DShroud_ZH
#include "W3DDevice/GameClient/W3DShroud.h"
#include "W3DDevice/GameClient/HeightMap.h"
#undef W3DShroud
#include "common/GlobalData.h"

// A BFME texture is released through an out-of-line body, not RefCountClass's inline one.
extern "C" void __identifier("?Release_Ref@TextureBaseClass@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Free_String@StringClass@@AAEXXZ")() throw(...);
extern "C" void __identifier("?Get_String@StringClass@@AAEXH_N@Z")() throw(...);
// ?getShroudTexture@W3DShroud@@QAE?AVTextureHandle@@XZ is declared in W3DShroud.h as TextureClass*.
// Match W3DShaderManager_setShroudTex.cpp's TextureHandle cleanup (COMDAT hash c8486981f4f1).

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

// The counted one-pointer handle the texture getters return by value.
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
};

class TextureHandle
{
	void *m_texture;
public:
	~TextureHandle()
	{
		if (m_texture)
			releaseTextureRef(m_texture);
	}
	operator TextureBaseClass *&() { return *(TextureBaseClass **)&m_texture; }
	operator TextureBaseClass &() { return *(TextureBaseClass *)&m_texture; }
};

class W3DShroud
{
public:
	TextureHandle getShroudTexture();
};

BfmeHandleCX __cdecl bfmeGet(int index);

void __cdecl setTerrainTextureFilters(unsigned stage);
void BoxSetTexture(unsigned stage, TextureBaseClass *&texture);

class W3DShaderInterface
{
public:
	virtual Int set(Int pass) {return TRUE;};		///<setup shader for the specified rendering pass.
	virtual void reset(void) {};					///<do any custom resetting necessary to bring W3D in sync.
	virtual Int init(void) = 0;						///<perform any one time initialization and validation
	virtual Int shutdown(void) { return TRUE;};		///<release resources used by shader
protected:
	Int m_numPasses;						///<number of passes to complete shader
};

class TerrainShader2Stage : public W3DShaderInterface
{
public:
	virtual Int set(Int pass);
	virtual Int init(void);
	virtual void reset(void);
	void updateNoise1 (D3DXMATRIX *destMatrix,D3DXMATRIX *curViewInverse, Bool doUpdate=true);	///<generate the uv coordinates for Noise1 (i.e clouds)
};
extern TerrainShader2Stage terrainShader2Stage;

// The noise 2 (light map) half of the same object, 0x007DCF00.
struct Rva007DCF00Matrix;
class Rva007DCF00TextureMatrix {
public:
    void build(Rva007DCF00Matrix *, Rva007DCF00Matrix *, bool);
};

class W3DFlatTerrainShaderPixelShader : public W3DShaderInterface
{
public:
	DWORD					m_dwBasePixelShader;	///<handle to terrain D3D pixel shader
	DWORD					m_dwBaseNoise1PixelShader;	///<handle to terrain/single noise D3D pixel shader
	DWORD					m_dwBaseNoise2PixelShader;	///<handle to terrain/double noise D3D pixel shader
	DWORD					m_dwBase0PixelShader;	///<handle to terrain only pixel shader
	DWORD					m_dwTaintPixelShader;	///<BFME-only
	DWORD					m_dwTaint2PixelShader;	///<BFME-only
	virtual Int set(Int pass);		///<setup shader for the specified rendering pass.
	virtual Int init(void);			///<perform any one time initialization and validation
	virtual void reset(void);		///<do any custom resetting necessary to bring W3D in sync.
	virtual Int shutdown(void);			///<release resources used by shader
};

// BFME bodies this pass calls. The two texture getters return a counted handle.
class Rva006D2630Shroud
{
public:
	BfmeHandleCX Rva006D2630() const;
};
class Gen_006D2660
{
public:
	BfmeHandleCX bfmeGet() const;
};
class CloudEffectSystem;
extern CloudEffectSystem *TheCloudEffectSystem;

namespace {

// BFME's device has the D3D9 method table, which differs from the SDK header's. Sampler
// states (addressing, filtering) are a method of their own there, numbered as in D3D9.
struct FlatTerrainDevice
{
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
	virtual HRESULT __stdcall SetTransform(DWORD, const void *) = 0;
	virtual void slot45() = 0;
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
	virtual HRESULT __stdcall SetTexture(DWORD, IDirect3DBaseTexture8 *) = 0;
	virtual void slot66() = 0;
	virtual HRESULT __stdcall SetTextureStageState(DWORD, DWORD, DWORD) = 0;
	virtual void slot68() = 0;
	virtual HRESULT __stdcall SetSamplerState(DWORD, DWORD, DWORD) = 0;
	virtual void slot70() = 0;
	virtual void slot71() = 0;
	virtual void slot72() = 0;
	virtual void slot73() = 0;
	virtual void slot74() = 0;
	virtual void slot75() = 0;
	virtual void slot76() = 0;
	virtual void slot77() = 0;
	virtual void slot78() = 0;
	virtual void slot79() = 0;
	virtual void slot80() = 0;
	virtual void slot81() = 0;
	virtual void slot82() = 0;
	virtual void slot83() = 0;
	virtual void slot84() = 0;
	virtual void slot85() = 0;
	virtual void slot86() = 0;
	virtual void slot87() = 0;
	virtual void slot88() = 0;
	virtual void slot89() = 0;
	virtual void slot90() = 0;
	virtual void slot91() = 0;
	virtual void slot92() = 0;
	virtual void slot93() = 0;
	virtual void slot94() = 0;
	virtual void slot95() = 0;
	virtual void slot96() = 0;
	virtual void slot97() = 0;
	virtual void slot98() = 0;
	virtual void slot99() = 0;
	virtual void slot100() = 0;
	virtual void slot101() = 0;
	virtual void slot102() = 0;
	virtual void slot103() = 0;
	virtual void slot104() = 0;
	virtual void slot105() = 0;
	virtual void slot106() = 0;
	virtual HRESULT __stdcall SetPixelShader(DWORD) = 0;
	virtual void slot108() = 0;
	virtual HRESULT __stdcall SetPixelShaderConstant(DWORD, const void *, DWORD) = 0;
};
enum { BFME_SAMP_ADDRESSU = 1, BFME_SAMP_ADDRESSV = 2, BFME_SAMP_MAGFILTER = 5,
       BFME_SAMP_MINFILTER = 6, BFME_SAMP_MIPFILTER = 7 };

__forceinline FlatTerrainDevice *flatDevice() { return (FlatTerrainDevice *)DX8Wrapper::_Get_D3D_Device8(); }

// Four-byte StringClass storage for a state's name in the snapshot log.
class FlatTerrainValueName
{
	TCHAR *m_Buffer;

public:
	__forceinline FlatTerrainValueName(int initial_len, bool hint_temporary)
		: m_Buffer(StringClassEmptyString)
	{
		callStringClassGetString(this, initial_len, hint_temporary);
		m_Buffer[0] = *(volatile TCHAR *)&g_bfmeCh1035;
	}

	~FlatTerrainValueName()
	{
		callStringClassFreeString(this);
	}
};

__forceinline void flatSetTransform(D3DTRANSFORMSTATETYPE type, const Matrix4x4 &m)
{
	DX8WrapperState::matrix_changes++;
	flatDevice()->SetTransform(type, &m);
	number_of_DX8_calls++;
}
// The shroud's BFME fields.
__forceinline float flatShroudCellWidth(W3DShroud *shroud) { return *(float *)((char *)shroud + 0x10); }
__forceinline float flatShroudCellHeight(W3DShroud *shroud) { return *(float *)((char *)shroud + 0x14); }
__forceinline int flatShroudTextureWidth(W3DShroud *shroud) { return *(int *)((char *)shroud + 0x20); }
__forceinline int flatShroudTextureHeight(W3DShroud *shroud) { return *(int *)((char *)shroud + 0x24); }
__forceinline float flatShroudDrawOriginX(W3DShroud *shroud) { return *(float *)((char *)shroud + 0x2c); }
__forceinline float flatShroudDrawOriginY(W3DShroud *shroud) { return *(float *)((char *)shroud + 0x30); }

// The two CloudEffectSystem calls made here, by table offset.
class FlatTerrainCloud
{
public:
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
	virtual bool query28() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual float query38() = 0;
};

struct FlatTerrainCloudColor { float red, green, blue; };

struct FlatTerrainConstant
{
	float values[4];
	__forceinline FlatTerrainConstant(float x, float y, float z, float w)
	{
		values[0] = x;
		values[1] = y;
		values[2] = z;
		values[3] = w;
	}
};

// Uploads one pixel shader constant unless the cached copy already holds it.
__forceinline void flatSetConstant(int reg, const FlatTerrainConstant &constant)
{
	if (memcmp(constant.values, &DX8WrapperState::Pixel_Shader_Constants[reg], 16) != 0) {
		memcpy(&DX8WrapperState::Pixel_Shader_Constants[reg], constant.values, 16);
		flatDevice()->SetPixelShaderConstant(reg, constant.values, 1);
		number_of_DX8_calls++;
	}
}

__forceinline void flatMultiplyCopy(D3DXMATRIX *out, const D3DXMATRIX &left, const D3DXMATRIX *right)
{
	D3DXMatrixMultiply(out, &left, right);
}

} // namespace

#define FLAT_SET_TEXTURE(stage, texture) flatDevice()->SetTexture(stage, texture)

#define FLAT_SET_SAMP(stage_, type_, value_) \
	{ \
		flatDevice()->SetSamplerState((stage_), (type_), (value_)); \
		number_of_DX8_calls++; \
		DX8WrapperState::texture_stage_state_changes++; \
	}

// Macros because MSVC 7.1 won't inline a function that builds an object with a destructor.
#define FLAT_SET_TSS(stage_, state_, value_) \
	if ((unsigned)(stage_) >= MAX_TEXTURE_STAGES) { \
		flatDevice()->SetTextureStageState((stage_), (state_), (value_)); \
		number_of_DX8_calls++; \
	} else if (DX8WrapperState::TextureStageStates[stage_][state_] != (unsigned)(value_)) { \
		if (WW3D::Is_Snapshot_Activated()) { \
			FlatTerrainValueName value_name(0, true); \
			DX8Wrapper::Get_DX8_Texture_Stage_State_Value_Name(*(StringClass *)&value_name, \
				(D3DTEXTURESTAGESTATETYPE)(state_), (value_)); \
		} \
		DX8WrapperState::TextureStageStates[stage_][state_] = (value_); \
		flatDevice()->SetTextureStageState((stage_), (state_), (value_)); \
		number_of_DX8_calls++; \
		DX8WrapperState::texture_stage_state_changes++; \
	}

#define FLAT_SET_RS(state_, value_) \
	if (DX8WrapperState::RenderStates[state_] != (unsigned)(value_)) { \
		if (WW3D::Is_Snapshot_Activated()) { \
			FlatTerrainValueName value_name(0, true); \
			DX8Wrapper::Get_DX8_Render_State_Value_Name(*(StringClass *)&value_name, \
				(D3DRENDERSTATETYPE)(state_), (value_)); \
		} \
		DX8WrapperState::RenderStates[state_] = (value_); \
		flatDevice()->SetRenderState((state_), (value_)); \
		number_of_DX8_calls++; \
		DX8WrapperState::render_state_changes++; \
	}

// Projects the shroud over the terrain and binds its texture to one stage.
#define FLAT_SHROUD_TRANSFORM(stage_, shroud_) \
	{ \
		D3DXMATRIX inv; \
		float det; \
		Matrix4x4 curView; \
		DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView); \
		D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView); \
		D3DXMATRIX scale,offset; \
		float xoffset = 0; \
		float yoffset = 0; \
		Real width=flatShroudCellWidth(shroud_); \
		Real height=flatShroudCellHeight(shroud_); \
		if (*(WorldHeightMap **)((char *)TheTerrainRenderObject + 0x2ff4)) \
		{	/* origin is shifted by 1 cell to allow for unused border texels */ \
			xoffset = -(float)flatShroudDrawOriginX(shroud_) + width; \
			yoffset = -(float)flatShroudDrawOriginY(shroud_) + height; \
		} \
		D3DXMatrixTranslation(&offset, xoffset, yoffset,0); \
		width = 1.0f/(width*flatShroudTextureWidth(shroud_)); \
		height = 1.0f/(height*flatShroudTextureHeight(shroud_)); \
		D3DXMatrixScaling(&scale, width, height, 1); \
		D3DXMATRIX product; \
		D3DXMatrixMultiply(&product, &inv, &offset); \
		D3DXMATRIX result; \
		flatMultiplyCopy(&result, D3DXMATRIX(product), &scale); \
		*((D3DXMATRIX *)&curView) = result; \
		flatSetTransform((D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0+(stage_)), curView); \
	} \
	FLAT_SET_SAMP(stage_, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP); \
	FLAT_SET_SAMP(stage_, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP); \
	FLAT_SET_SAMP(stage_, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR); \
	FLAT_SET_SAMP(stage_, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR); \
	if ((TextureBaseClass *&)shroud_->getShroudTexture() != NULL) \
		FLAT_SET_TEXTURE(stage_, ((TextureBaseClass &)shroud_->getShroudTexture()).Peek_D3D_Base_Texture())

// The first stage in use selects its texture, every later one multiplies.
#define FLAT_BLEND_STAGE(stage_) \
	FLAT_SET_TSS(stage_, D3DTSS_COLORARG1, D3DTA_TEXTURE); \
	FLAT_SET_TSS(stage_, D3DTSS_COLORARG2, D3DTA_CURRENT); \
	FLAT_SET_TSS(stage_, D3DTSS_ALPHAOP, D3DTOP_DISABLE); \
	if ((stage_) == 0) { \
		FLAT_SET_TSS(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1); \
	} else { \
		FLAT_SET_TSS(stage_, D3DTSS_COLOROP, D3DTOP_MODULATE); \
	}

Int W3DFlatTerrainShaderPixelShader::set(Int pass)
{
	switch (pass)
	{
		case 0:
		{
			//setup base pass
			Int curStage = 1;

			BoxSetTexture(curStage, (TextureBaseClass *&)bfmeGet(2));
			//force WW3D2 system to set it's states so it won't later overwrite our custom settings.
			DX8Wrapper::Apply_Render_State_Changes();

			FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			//tell pixel shader which UV set to use for each stage
			FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, 0);
			FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
			setTerrainTextureFilters(curStage);

			if (*(bool *)((char *)TheWritableGlobalData + 0xcf5))
			{	//BFME-only: the taint layer replaces the shroud
				W3DShroud *taint = *(W3DShroud **)((char *)TheTerrainRenderObject + 0x30bc);
				if (taint)
				{
					FLAT_SET_TSS(0, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
					FLAT_SET_TSS(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
					{
						D3DXMATRIX inv;
						float det;
						Matrix4x4 curView;
						Matrix4x4 texture;
						DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
						D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
						D3DXMATRIX scale,offset;
						float xoffset = 0;
						float yoffset = 0;
						Real width=flatShroudCellWidth(taint);
						Real height=flatShroudCellHeight(taint);
						if (*(WorldHeightMap **)((char *)TheTerrainRenderObject + 0x2ff4))
						{
							xoffset = width - flatShroudDrawOriginX(taint);
							yoffset = height - flatShroudDrawOriginY(taint);
						}
						D3DXMatrixTranslation(&offset, xoffset, yoffset,0);
						width = 1.0f/(width*flatShroudTextureWidth(taint));
						height = 1.0f/(height*flatShroudTextureHeight(taint));
						D3DXMatrixScaling(&scale, width, height, 1);
						D3DXMATRIX product;
						D3DXMatrixMultiply(&product, &inv, &offset);
						D3DXMATRIX result;
						flatMultiplyCopy(&result, D3DXMATRIX(product), &scale);
						*((D3DXMATRIX *)&texture) = result;
						flatSetTransform(D3DTS_TEXTURE0, texture);
					}
					FLAT_SET_SAMP(0, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
					FLAT_SET_SAMP(0, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);
					FLAT_SET_SAMP(0, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
					FLAT_SET_SAMP(0, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
					if ((TextureBaseClass *&)((Gen_006D2660 *)taint)->bfmeGet() != NULL)
						FLAT_SET_TEXTURE(0, ((TextureBaseClass &)((Gen_006D2660 *)taint)->bfmeGet()).Peek_D3D_Base_Texture());
				}
			}
			else
			{
				curStage = 0;

				W3DShroud *shroud = *(W3DShroud **)((char *)TheTerrainRenderObject + 0x30b8);
				if (shroud)
				{
					FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
					FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
					FLAT_SHROUD_TRANSFORM(curStage, shroud);
					curStage++;
					if (curStage==1) curStage++;
				}
				FLAT_SET_TEXTURE(0, ((TextureBaseClass &)bfmeGet(0)).Peek_D3D_Base_Texture());
			}

			if (*(bool *)((char *)TheWritableGlobalData + 0xcf5))
			{
				FLAT_SET_SAMP(2, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
				FLAT_SET_SAMP(2, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);
				FLAT_SET_TSS(2, D3DTSS_TEXCOORDINDEX, 0);
				FLAT_SET_TSS(2, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
				setTerrainTextureFilters(2);
				FLAT_SET_TEXTURE(2, ((TextureBaseClass &)bfmeGet(5)).Peek_D3D_Base_Texture());

				FLAT_SET_SAMP(3, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
				FLAT_SET_SAMP(3, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);
				FLAT_SET_TSS(3, D3DTSS_TEXCOORDINDEX, 0);
				FLAT_SET_TSS(3, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
				if (TheWritableGlobalData && *(bool *)((char *)TheWritableGlobalData + 0x45) || *(bool *)((char *)TheWritableGlobalData + 0x46)) {
					FLAT_SET_SAMP(3, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
					FLAT_SET_SAMP(3, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
				} else {
					FLAT_SET_SAMP(3, BFME_SAMP_MINFILTER, D3DTEXF_POINT);
					FLAT_SET_SAMP(3, BFME_SAMP_MAGFILTER, D3DTEXF_POINT);
				}
				if (TheWritableGlobalData && *(bool *)((char *)TheWritableGlobalData + 0x46)) {
					FLAT_SET_SAMP(3, BFME_SAMP_MIPFILTER, D3DTEXF_LINEAR);
				} else {
					FLAT_SET_SAMP(3, BFME_SAMP_MIPFILTER, D3DTEXF_POINT);
				}
				FLAT_SET_TEXTURE(3, ((TextureBaseClass &)bfmeGet(6)).Peek_D3D_Base_Texture());

				float base = 0.5f;
				if (TheWritableGlobalData && *(bool *)((char *)TheWritableGlobalData + 0xdbc))
					base = 1.0f;
				float glow = 0.0f;
				if (TheCloudEffectSystem && ((FlatTerrainCloud *)TheCloudEffectSystem)->query28())
				{
					FlatTerrainCloudColor color =
						*(FlatTerrainCloudColor *)((char *)TheCloudEffectSystem + 0x2c);
					glow = ((FlatTerrainCloud *)TheCloudEffectSystem)->query38() * 0.5f;
					base = ((color.red + 3.0f) * base) * 0.25f;
				}
				flatSetConstant(1, FlatTerrainConstant(base, base, base, base));
				flatSetConstant(2, FlatTerrainConstant(glow, glow, glow, 0.0f));
				flatDevice()->SetPixelShader(m_dwTaintPixelShader);
				flatDevice()->SetRenderState(D3DRS_ALPHABLENDENABLE, false);
			}
			else
			{
				Bool doNoise1 = (W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE1 ||
									W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE12);
				if (doNoise1)
				{
					Matrix4x4 curView;
					DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
					D3DXMATRIX inv;
					float det;
					D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
					FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
					FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
					FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
					FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
					FLAT_SET_TEXTURE(curStage, ((TextureBaseClass &)bfmeGet(2)).Peek_D3D_Base_Texture());
					terrainShader2Stage.updateNoise1(((D3DXMATRIX*)&curView),&inv);	//update curView with texture matrix
					flatSetTransform((D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0+curStage), curView);
					FLAT_SET_SAMP(curStage, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
					FLAT_SET_SAMP(curStage, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
					float value = 0.0f;
					if (TheWritableGlobalData) value = *(float *)((char *)TheWritableGlobalData + 0x48);
					flatSetConstant(0, FlatTerrainConstant(value, value, value, value));
					curStage++;
					if (curStage==1) curStage++;
				}

				Bool doNoise2 = (W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE2 ||
									W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE12);
				if (doNoise2)
				{
					Matrix4x4 curView;
					DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
					D3DXMATRIX inv;
					float det;
					D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
					FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
					FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
					FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
					FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
					FLAT_SET_TEXTURE(curStage, ((TextureBaseClass &)bfmeGet(3)).Peek_D3D_Base_Texture());
					((Rva007DCF00TextureMatrix *)&terrainShader2Stage)->build((Rva007DCF00Matrix *)&curView, (Rva007DCF00Matrix *)&inv, true);
					flatSetTransform((D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0+curStage), curView);
					FLAT_SET_SAMP(curStage, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
					FLAT_SET_SAMP(curStage, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
					curStage++;
					if (curStage==1) curStage++;
				}

				float value = 0.5f;
				if (TheWritableGlobalData && *(bool *)((char *)TheWritableGlobalData + 0xdbc))
					value = 1.0f;
				flatSetConstant(1, FlatTerrainConstant(value, value, value, value));

				if (curStage == 4)
					flatDevice()->SetPixelShader(m_dwBaseNoise2PixelShader);
				else if (curStage == 3)
					flatDevice()->SetPixelShader(m_dwBaseNoise1PixelShader);
				else if (curStage == 2)
					flatDevice()->SetPixelShader(m_dwBasePixelShader);
				else
					flatDevice()->SetPixelShader(m_dwBase0PixelShader);
				flatDevice()->SetRenderState(D3DRS_ALPHABLENDENABLE, false);
			}
			DX8Wrapper::Apply_Render_State_Changes();
			return TRUE;
		}
		case 1:
		{	//BFME-only: the second pass darkens the first with shroud and noise
			Int curStage = 0;

			flatDevice()->SetPixelShader(0);
			FLAT_SET_SAMP(0, BFME_SAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			FLAT_SET_SAMP(0, BFME_SAMP_ADDRESSV, D3DTADDRESS_CLAMP);

			W3DShroud *shroud = *(W3DShroud **)((char *)TheTerrainRenderObject + 0x30b8);
			if (shroud)
			{
				FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
				FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
				FLAT_SHROUD_TRANSFORM(curStage, shroud);
				FLAT_BLEND_STAGE(curStage);
				curStage++;
			}

			Bool doNoise1 = (W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE1 ||
								W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE12);
			if (doNoise1)
			{
				Matrix4x4 curView;
				DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
				D3DXMATRIX inv;
				float det;
				D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
				FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
				FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
				FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
				FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
				FLAT_SET_TEXTURE(curStage, ((TextureBaseClass &)bfmeGet(2)).Peek_D3D_Base_Texture());
				terrainShader2Stage.updateNoise1(((D3DXMATRIX*)&curView),&inv);	//update curView with texture matrix
				flatSetTransform((D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0+curStage), curView);
				FLAT_SET_SAMP(curStage, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
				FLAT_SET_SAMP(curStage, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
				FLAT_BLEND_STAGE(curStage);
				curStage++;
			}

			Bool doNoise2 = (W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE2 ||
								W3DShaderManager::getCurrentShader() == W3DShaderManager::ST_FLAT_TERRAIN_BASE_NOISE12);
			if (doNoise2)
			{
				Matrix4x4 curView;
				DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);
				D3DXMATRIX inv;
				float det;
				D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);
				FLAT_SET_TSS(curStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
				FLAT_SET_TSS(curStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
				FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
				FLAT_SET_SAMP(curStage, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);
				FLAT_SET_TEXTURE(curStage, ((TextureBaseClass &)bfmeGet(3)).Peek_D3D_Base_Texture());
				((Rva007DCF00TextureMatrix *)&terrainShader2Stage)->build((Rva007DCF00Matrix *)&curView, (Rva007DCF00Matrix *)&inv, true);
				flatSetTransform((D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0+curStage), curView);
				FLAT_SET_SAMP(curStage, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
				FLAT_SET_SAMP(curStage, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
				FLAT_BLEND_STAGE(curStage);
				curStage++;
			}

			for (Int i = curStage; i < 4; i++)
			{
				FLAT_SET_TSS(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
				FLAT_SET_TSS(i, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
			}

			if (curStage > 0)
			{
				flatDevice()->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
				FLAT_SET_RS(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
				FLAT_SET_RS(D3DRS_DESTBLEND, D3DBLEND_ZERO);
			}
			else
			{
				flatDevice()->SetRenderState(D3DRS_ALPHABLENDENABLE, false);
			}
			DX8Wrapper::Apply_Render_State_Changes();
			return TRUE;
		}
	}
	return TRUE;
}
