// ?set@CloudTextureShader007C34E0@@EAEHH@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Benchmark /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWAudio /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// CloudTextureShader007C34E0 uses native DX8 declarations and a counted texture return.
// Evidence: targets/game/reverse/identity_evidence/007c34e0-ordered-initialization.md

#define Matrix4x4 Matrix4
// Get_String and Free_String stay private; the anonymous-namespace helper calls their pins directly.
#include "wwstring.h"
#include "dx8wrapper.h"
// The names below are protected in DX8Wrapper. A derived view reads them and keeps their link names.
struct DX8WrapperState : public DX8Wrapper
{
	using DX8Wrapper::TextureStageStates;
	using DX8Wrapper::matrix_changes;
	using DX8Wrapper::render_state;
	using DX8Wrapper::render_state_changed;
	using DX8Wrapper::texture_stage_state_changes;
};
struct ShaderClassState : public ShaderClass
{
	using ShaderClass::ShaderDirty;
};
extern "C" TCHAR *__identifier("?m_EmptyString@StringClass@@0PADA");
#define StringClassEmptyString __identifier("?m_EmptyString@StringClass@@0PADA")
#include "d3dx8math.h"
extern "C" void __identifier("?Release_Ref@TextureBaseClass@@QAEXXZ")() throw(...);

extern "C" void __identifier("?Free_String@StringClass@@AAEXXZ")() throw(...);
extern "C" void __identifier("?Get_String@StringClass@@AAEXH_N@Z")() throw(...);
extern "C" TCHAR __identifier("?m_NullChar@StringClass@@0DA");
#define g_bfmeCh1035 __identifier("?m_NullChar@StringClass@@0DA")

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

BfmeHandleCX __cdecl bfmeGet(int index);

namespace {
class BFMEValueName
{
	TCHAR *m_Buffer;

public:
	BFMEValueName(int initial_len, bool hint_temporary, bool observed = false)
		: m_Buffer(StringClassEmptyString)
	{
		callStringClassGetString(this, initial_len, hint_temporary);
		if (observed) {
			*(volatile TCHAR *)*(TCHAR *volatile *)&m_Buffer = g_bfmeCh1035;
		} else {
			TCHAR null_char = g_bfmeCh1035;
			TCHAR *buffer = m_Buffer;
			*buffer = null_char;
		}
	}

	~BFMEValueName()
	{
		callStringClassFreeString(this);
	}
};
}

typedef HRESULT (__stdcall *BFMESetTextureFn)(IDirect3DDevice8 *, DWORD, IDirect3DBaseTexture8 *);
typedef HRESULT (__stdcall *BFMESetTSSFn)(IDirect3DDevice8 *, DWORD, DWORD, DWORD);
enum { BFME_SET_TSS_SLOT = 67 };

#define BFME_SET_TSS(stage_, state_, value_)                                                 \
	if ((unsigned)(stage_) >= MAX_TEXTURE_STAGES) {                                          \
		IDirect3DDevice8 *tss_raw_ = DX8Wrapper::_Get_D3D_Device8();                         \
		(*(BFMESetTSSFn **)tss_raw_)[BFME_SET_TSS_SLOT](tss_raw_,                            \
			(stage_), (state_), (value_));                                                   \
		number_of_DX8_calls++;                                                               \
	} else if (DX8WrapperState::TextureStageStates[stage_][state_] != (unsigned)(value_)) {       \
		if (WW3D::Is_Snapshot_Activated()) {                                                 \
			BFMEValueName value_name(0, true, (state_) == D3DTSS_ALPHAARG1 || (state_) == D3DTSS_ALPHAOP);                                               \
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

#define BFME_SET_SAMP(stage_, type_, value_)                                                 \
	{                                                                                        \
		IDirect3DDevice8 *samp_device_ = DX8Wrapper::_Get_D3D_Device8();                      \
		(*(BFMESetTSSFn **)samp_device_)[BFME_SET_SAMP_SLOT](samp_device_,                    \
			(stage_), (type_), (value_));                                                     \
		number_of_DX8_calls++;                                                                \
		DX8WrapperState::texture_stage_state_changes++;                                            \
	}

enum { BFME_SAMP_MINFILTER = 6, BFME_SAMP_MAGFILTER = 5,
       BFME_SAMP_ADDRESSU = 1, BFME_SAMP_ADDRESSV = 2,
       BFME_SET_SAMP_SLOT = 69, BFME_SET_TEXTURE_SLOT = 65 };

// ??$bfmeSetStage@$04$01@@YAXI@Z absent-from-retail
template<unsigned State, unsigned Value>
static __forceinline void bfmeSetStage(unsigned stage)
{
    BFME_SET_TSS(stage, State, Value);
}

class W3DShaderInterface
{
public:
    virtual int set(int pass);
    virtual void reset();
    virtual int init();
    virtual int shutdown();
protected:
    int m_numPasses;
};

class TerrainShader2Stage : public W3DShaderInterface
{
public:
	float m_xSlidePerSecond ;	 ///< How far the clouds move per second.
	float m_ySlidePerSecond ;	 ///< How far the clouds move per second.
	int	  m_curTick;
	float m_xOffset;
	float m_yOffset;
	virtual int set(int pass);
	virtual int init(void);
	virtual void reset(void);
	void updateNoise1 (D3DXMATRIX *destMatrix,D3DXMATRIX *curViewInverse, bool doUpdate=true);
	void updateNoise2 (D3DXMATRIX *destMatrix,D3DXMATRIX *curViewInverse, bool doUpdate=true);
};
extern TerrainShader2Stage terrainShader2Stage;

class CloudTextureShader007C34E0 : public W3DShaderInterface
{
	virtual int set(int stage);
	virtual int init(void);
	virtual void reset(void);
	int m_stageOfSet;
};

// ?bfmeBindCloudTexture@@YAXIABVBfmeHandleCX@@@Z absent-from-retail
__forceinline void bfmeBindCloudTexture(unsigned stage, const BfmeHandleCX &texture)
{
    IDirect3DDevice8 *device = DX8Wrapper::_Get_D3D_Device8();
    (*(BFMESetTextureFn **)device)[BFME_SET_TEXTURE_SLOT](device, stage, ((const TextureBaseClass &)texture).Peek_D3D_Base_Texture());
}

/**Setup a certain texture stage to project our cloud texture*/
// ?set@CloudTextureShader007C34E0@@EAEHH@Z
int CloudTextureShader007C34E0::set(int stage)
{
	Matrix4x4 curView;
	DX8Wrapper::_Get_DX8_Transform(D3DTS_VIEW, curView);

	D3DXMATRIX inv;
	float det;

	D3DXMatrixInverse(&inv, &det, (D3DXMATRIX*)&curView);

	
    if (stage == 0)
    {
        const ShaderClass &shader = ShaderClass::_PresetMultiplicativeSpriteShader;
        if (ShaderClassState::ShaderDirty || (unsigned &)shader != (unsigned &)DX8WrapperState::render_state.shader)
        {
            DX8WrapperState::render_state.shader = shader;
            DX8WrapperState::render_state_changed |= 0x8000;
            BFMEValueName value_name(0, false);
        }
    }

	//Get a texture matrix that applies the current cloud position
	terrainShader2Stage.updateNoise1(((D3DXMATRIX*)&curView),&inv,false);	//update curView with texture matrix

	BFME_SET_TSS(stage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	BFME_SET_TSS(stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
	{
		DX8WrapperState::matrix_changes++;
		IDirect3DDevice8 *device = DX8Wrapper::_Get_D3D_Device8();
		typedef HRESULT (__stdcall *SetTransformFn)(IDirect3DDevice8 *, DWORD, const Matrix4 *);
		(*(SetTransformFn **)device)[44](device, D3DTS_TEXTURE0 + stage, &curView);
		number_of_DX8_calls++;
	}
	BFME_SET_SAMP(stage, BFME_SAMP_MINFILTER, D3DTEXF_LINEAR);
	BFME_SET_SAMP(stage, BFME_SAMP_MAGFILTER, D3DTEXF_LINEAR);
	BFME_SET_SAMP(stage, BFME_SAMP_ADDRESSU, D3DTADDRESS_WRAP);
	BFME_SET_SAMP(stage, BFME_SAMP_ADDRESSV, D3DTADDRESS_WRAP);

	BFME_SET_TSS(stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	BFME_SET_TSS(stage, D3DTSS_COLORARG2, D3DTA_CURRENT);
	BFME_SET_TSS(stage, D3DTSS_COLOROP, D3DTOP_MODULATE);
	bfmeSetStage<D3DTSS_ALPHAARG1, D3DTA_TEXTURE>(stage);
	BFME_SET_TSS(stage, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	BFME_SET_TSS(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
	bfmeBindCloudTexture(stage, bfmeGet(stage));

	m_stageOfSet=stage;
	return 1;
}

