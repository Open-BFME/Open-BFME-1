// cl: /DNDEBUG /MD /EHsc
// Retail 0x007C4660, 625 B. W3DShaderManager.cpp (same directory) documents
// this exact source under "ShroudTextureShader::reset" (present-unmatched)
// with the BFME_SET_RS/BFME_SET_TSS macro shapes this body's disassembly
// matches field-for-field: the D3DRS_ZFUNC/D3DCMP_LESSEQUAL global slot,
// then the runtime-stage D3DTSS_TEXCOORDINDEX/D3DTSS_TEXTURETRANSFORMFLAGS
// pair. Unlike the sibling FlatShroudTextureShader::reset
// (FlatShroudTextureShaderReset.cpp, landed), this body's BoxSetTexture
// call is UNCONDITIONAL -- no `m_stageOfSet<MAX_TEXTURE_STAGES` guard around
// the StageTextureRef scope, matching W3DShaderManager.cpp's narrative
// ShroudTextureShader::reset verbatim (no guard there either).
// This TU is a self-contained shim (own StringClass/Device/DX8Wrapper
// stand-ins), same style as FlatShroudTextureShaderReset.cpp, so it does not
// depend on the still-unmatched narrative file compiling.
class StringClass {
	char *m_Buffer;
	static char *m_EmptyString; static char m_NullChar;
	void Get_String(int,bool); void Free_String();
public:
	StringClass(int n=0,bool temp=false):m_Buffer(m_EmptyString) { Get_String(n,temp); m_Buffer[0]=m_NullChar; }
	~StringClass(){Free_String();}
};

class TextureClass { public: void Release_Ref(); };
class TextureBaseClass;
class StageTextureRef
{
	TextureClass *Texture;
public:
	StageTextureRef():Texture(0){}
	~StageTextureRef(){ if(Texture) Texture->Release_Ref(); }
	operator TextureBaseClass *&() { return *(TextureBaseClass **)&Texture; }
};
void BoxSetTexture(unsigned int, TextureBaseClass*&);

struct Device;
struct DeviceVtable {
	char pad[0xe4];
	int (__stdcall *SetRenderState)(Device*,unsigned long,unsigned);
	char pad2[0x24];
	int (__stdcall *SetTextureStageState)(Device*,unsigned,unsigned long,unsigned);
};
struct Device{ DeviceVtable *v; };

extern "C" Device *__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A");
#define ScreenDevice __identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A")
extern "C" unsigned __identifier("?RenderStates@DX8Wrapper@@1PAIA")[];
#define ScreenRenderStates __identifier("?RenderStates@DX8Wrapper@@1PAIA")
extern "C" unsigned __identifier("?TextureStageStates@DX8Wrapper@@1PAY0CA@IA")[8][32];
#define ScreenTextureStageStates __identifier("?TextureStageStates@DX8Wrapper@@1PAY0CA@IA")
extern "C" bool __identifier("?SnapshotActivated@WW3D@@0_NA");
#define ScreenSnapshot __identifier("?SnapshotActivated@WW3D@@0_NA")
extern unsigned number_of_DX8_calls;
extern "C" unsigned __identifier("?render_state_changes@DX8Wrapper@@1IA");
#define ScreenRenderStateChanges __identifier("?render_state_changes@DX8Wrapper@@1IA")
extern "C" unsigned __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA");
#define ScreenTextureStageStateChanges __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA")

enum { D3DRS_ZFUNC = 23, D3DCMP_LESSEQUAL = 4 };
enum { D3DTSS_TEXCOORDINDEX = 11, D3DTSS_TEXTURETRANSFORMFLAGS = 24, D3DTTFF_DISABLE = 0 };
enum { MAX_TEXTURE_STAGES = 8 };

class DX8Wrapper
{
public:
	static void Get_DX8_Render_State_Value_Name(StringClass&, unsigned long, unsigned int);
	static void Get_DX8_Texture_Stage_State_Value_Name(StringClass&, unsigned long, unsigned int);

	static __forceinline void Set_DX8_Render_State(unsigned long state, unsigned value)
	{
		if (ScreenRenderStates[state]==value) return;
		if (ScreenSnapshot) { StringClass s(0,true); Get_DX8_Render_State_Value_Name(s,state,value); }
		ScreenRenderStates[state]=value;
		ScreenDevice->v->SetRenderState(ScreenDevice,state,value);
		++number_of_DX8_calls; ++ScreenRenderStateChanges;
	}

	static __forceinline void Set_DX8_Texture_Stage_State(unsigned stage, unsigned long state, unsigned value)
	{
		if (stage>=MAX_TEXTURE_STAGES)
		{
			ScreenDevice->v->SetTextureStageState(ScreenDevice,stage,state,value);
			++number_of_DX8_calls;
			return;
		}
		if (ScreenTextureStageStates[stage][state]==value) return;
		if (ScreenSnapshot) { StringClass s(0,true); Get_DX8_Texture_Stage_State_Value_Name(s,state,value); }
		ScreenTextureStageStates[stage][state]=value;
		ScreenDevice->v->SetTextureStageState(ScreenDevice,stage,state,value);
		++number_of_DX8_calls; ++ScreenTextureStageStateChanges;
	}
};

#define BFME_SET_RS(state_, value_) DX8Wrapper::Set_DX8_Render_State(state_, value_)
#define BFME_SET_TSS(stage_, state_, value_) DX8Wrapper::Set_DX8_Texture_Stage_State(stage_, state_, value_)

class ShroudTextureShader
{
	virtual int set(int pass);
	virtual int init(void);
	virtual void reset(void);
	int m_numPasses;
	int m_stageOfSet;
};

// ?reset@ShroudTextureShader@@EAEXXZ
void ShroudTextureShader::reset(void)
{
	{
		StageTextureRef texture;
		BoxSetTexture(m_stageOfSet,texture);
	}
	BFME_SET_RS(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
	BFME_SET_TSS(m_stageOfSet,  D3DTSS_TEXCOORDINDEX, m_stageOfSet);
	BFME_SET_TSS(m_stageOfSet,  D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
}
