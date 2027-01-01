// cl: /DNDEBUG /MD /EHsc /DWIN32 /D_WINDOWS /Igame/Libraries/Include /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#include "dx8wrapper.h"
#include "../../../../Libraries/Source/math/MathCoord2D.h"

enum FilterModes { FM_NULL_MODE=0 };

struct Device;
struct DeviceVtable {
 char p0[0xe4]; long (__stdcall *SetRenderState)(Device*,unsigned long,unsigned);
 char p1[0x104-0xe8]; long (__stdcall *SetTexture)(Device*,unsigned,IDirect3DBaseTexture8*);
 char p2[4]; long (__stdcall *SetTextureStageState)(Device*,unsigned,unsigned,unsigned);
 char p3[4]; long (__stdcall *SetSamplerState)(Device*,unsigned,unsigned,unsigned);
 char p4[0x14c-0x118]; long (__stdcall *DrawPrimitiveUP)(Device*,unsigned,unsigned,const void*,unsigned);
 char p5[0x164-0x150]; long (__stdcall *SetVertexShader)(Device*,unsigned);
 char p6[8]; long (__stdcall *SetNativeShader)(Device*,unsigned);
 char p6b[0x1ac-0x174]; long (__stdcall *SetPixelShader)(Device*,unsigned);
 char p7[4]; long (__stdcall *SetPixelShaderConstantF)(Device*,unsigned,const float*,unsigned);
};
struct Device { DeviceVtable*v; };
extern "C" struct IDirect3DDevice8 *__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A");
#define ScreenDevice (*(Device **)&__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A"))
extern "C" bool __identifier("?SnapshotActivated@WW3D@@0_NA");
#define ScreenSnapshot __identifier("?SnapshotActivated@WW3D@@0_NA")
extern "C" unsigned __identifier("?RenderStates@DX8Wrapper@@1PAIA")[];
#define ScreenRenderStates __identifier("?RenderStates@DX8Wrapper@@1PAIA")
extern "C" unsigned __identifier("?TextureStageStates@DX8Wrapper@@1PAY0CA@IA")[][32];
#define ScreenTextureStageStates __identifier("?TextureStageStates@DX8Wrapper@@1PAY0CA@IA")
extern unsigned number_of_DX8_calls;
extern "C" unsigned __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA");
#define ScreenTextureStageStateChanges __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA")
extern "C" unsigned __identifier("?render_state_changes@DX8Wrapper@@1IA");
#define ScreenStateChanges __identifier("?render_state_changes@DX8Wrapper@@1IA")


class Rva012F1600Interface {
public:
 virtual void s00();virtual void s01();virtual void s02();virtual void s03();
 virtual void s04();virtual void s05();virtual void s06();virtual void s07();
 virtual void s08();virtual void s09();virtual void s10();virtual void s11();
 virtual void s12();virtual void s13();virtual void s14();virtual int width();
 virtual void s16();virtual int height();virtual void s18();virtual void origin(int*,int*);
};
class View; extern View *TheTacticalView;
static __forceinline Rva012F1600Interface *tacticalView() { return (Rva012F1600Interface *)TheTacticalView; }
struct GridValueRva007D9AA0 {float X,Y,Z;};
struct GridGlobals {
 float m_00, m_04;
 GridValueRva007D9AA0 m_08, m_14;
 float m_20, m_24;
 char pad28[0x24];
 float m_4C, m_50, scale; int count, count1;
};
GridGlobals *GridScaleRva007D95B0();
extern float BfmeCameraGlobal12BB214;
class BoxDynamicVBAccessClass {
 void *m_bfmeSlot;
 unsigned m_bfmeType,m_bfmeFVF,m_bfmeStart;
 unsigned short m_bfmeCount,m_bfmePad;
 void *m_bfme0014;
public:
 BoxDynamicVBAccessClass(unsigned,unsigned,unsigned short,unsigned);
 ~BoxDynamicVBAccessClass();
};
class ScreenGridRva007D95B0 {
 char pad[0x20];float scrollX,scrollY,spread;
public:
 void update(DynamicIBAccessClass*,int,BoxDynamicVBAccessClass*,int,int,int,float,float,float,float,Coord2D*);
};
struct Texture;
void bfmeHighlightApply(unsigned,void*,unsigned,Texture*,IDirect3DSurface8*,Texture*,IDirect3DSurface8*);

static __forceinline void setRenderState(unsigned long state,unsigned value) {
 if(ScreenRenderStates[state]==value)return;
 if(ScreenSnapshot) { StringClass s(0,true);DX8Wrapper::Get_DX8_Render_State_Value_Name(s,(D3DRENDERSTATETYPE)state,value); }
 ScreenRenderStates[state]=value;
 ScreenDevice->v->SetRenderState(ScreenDevice,state,value);
 ++number_of_DX8_calls;++ScreenStateChanges;
}
static __forceinline void setStageState(unsigned state,unsigned value) {
 if(ScreenTextureStageStates[0][state]==value)return;
 if(ScreenSnapshot) { StringClass s(0,true);DX8Wrapper::Get_DX8_Texture_Stage_State_Value_Name(s,(D3DTEXTURESTAGESTATETYPE)state,value); }
 ScreenTextureStageStates[0][state]=value;
 ScreenDevice->v->SetTextureStageState(ScreenDevice,0,state,value);
 ++number_of_DX8_calls;++ScreenTextureStageStateChanges;
}
struct PositionRva007D9AA0 { float X,Y,Z,W; PositionRva007D9AA0(){} PositionRva007D9AA0(float x,float y,float z,float w):X(x),Y(y),Z(z),W(w){} };
class Rva007DB820 {
public:
 virtual int init();virtual int shutdown();virtual bool preRender(bool&,int&);
 virtual bool postRender(FilterModes,Coord2D&,bool&,Coord2D*);virtual bool setup(int);
protected:
 virtual int set(FilterModes);virtual void reset();
 unsigned m_04,m_08,m_0C;
 TextureBaseClass *m_10,*m_14;
 unsigned m_18,m_1C;
 float scrollX,scrollY,spread;
 unsigned m_2C,m_30,m_34;
 unsigned m_38,m_3C,m_40;Texture *m_44,*m_48;IDirect3DSurface8 *m_4C,*m_50;
};


typedef PositionRva007D9AA0 V4;
static __forceinline GridGlobals *filterSettings() { return GridScaleRva007D95B0(); }
static __forceinline V4 colorConstant(GridValueRva007D9AA0 c) { return V4(c.X,c.Y,c.Z,1.0f); }
static __forceinline void setConstant(Device *d,int r,const void *p,int n) { d->v->SetPixelShaderConstantF(d,r,(const float *)p,n); }
// Retail 0x012BC294 (.data, byte 0x01): nonzero draws the grid, zero draws the plain quad.
bool g_Va012BC294 = true;

bool Rva007DB820::postRender(FilterModes mode,Coord2D &scrollDelta,bool &doExtraRender,Coord2D *displaySize)
{
	DX8Wrapper::Set_Render_Target(0,true);
	if (!set(mode))
		return false;
	doExtraRender = false;
	Device *pDev = ScreenDevice;
	static bool glowEnabled = filterSettings()->count > 1;
	if (glowEnabled)
		bfmeHighlightApply(0x3f4ccccd,&m_2C,0x100,(Texture*)m_18,m_4C,m_44,m_50);
	if (filterSettings()->count1 > 1)
		bfmeHighlightApply(0x3f800000,&m_38,0x100,(Texture*)m_18,m_4C,m_44,(IDirect3DSurface8*)m_1C);
	int xpos, ypos, width, height;
	struct _TRANS_LIT_TEX_VERTEX
	{
		V4 p;
		unsigned color;
		float u, v, u1, v1, u2, v2;
	} v[4];
	tacticalView()->origin(&xpos,&ypos);
	width = tacticalView()->width();
	height = tacticalView()->height();
	if (scrollY > 1.0f) scrollY -= 1.0f;
	if (scrollX < -1.0f) scrollX += 1.0f;
	if (spread > 1.0f) spread -= 1.0f;
	scrollY += filterSettings()->m_4C * 0.03f;
	scrollX -= filterSettings()->m_4C * 0.0225f;
	spread += filterSettings()->m_50 * 0.005;
	float scale = BfmeCameraGlobal12BB214 * 0.0125f;
	if (scale > 6.0f) scale = 6.0f;
	else if (scale < 0.6f) scale = 0.6f;
	float amplitude = filterSettings()->scale * scale;
	// bottom right
	v[0].p = V4((width + xpos) - 0.5f, (ypos + height) - 0.5f, 0.0f, 1.0f);
	v[0].u = (float)(width + xpos) / displaySize->x;
	v[0].v = (float)(ypos + height) / displaySize->y;
	// top right
	v[1].p = V4((width + xpos) - 0.5f, ypos - 0.5f, 0.0f, 1.0f);
	v[1].u = (float)(width + xpos) / displaySize->x;
	v[1].v = (float)ypos / displaySize->y;
	// bottom left
	v[2].p = V4(xpos - 0.5f, (ypos + height) - 0.5f, 0.0f, 1.0f);
	v[2].u = (float)xpos / displaySize->x;
	v[2].v = (float)(ypos + height) / displaySize->y;
	// top left
	v[3].p = V4(xpos - 0.5f, ypos - 0.5f, 0.0f, 1.0f);
	v[3].u = (float)xpos / displaySize->x;
	v[3].v = (float)ypos / displaySize->y;
	v[0].color = 0x64ffffff;
	v[1].color = 0x64ffffff;
	v[2].color = 0x64ffffff;
	v[3].color = 0x64ffffff;
	v[0].u1 = amplitude;
	v[0].v1 = amplitude;
	v[1].u1 = amplitude;
	v[1].v1 = 0.0f;
	v[2].u1 = 0.0f;
	v[2].v1 = amplitude;
	v[3].u1 = 0.0f;
	v[3].v1 = 0.0f;
	v[0].u1 = v[0].u1 * 2 + scrollX;
	v[0].v1 = v[0].v1 + scrollY;
	v[0].u1 = v[0].u1 + spread;
	v[0].v2 = v[0].v1 + spread;
	v[0].u2 = v[0].u1 - spread;
	v[0].u1 += spread;
	v[1].u1 = v[1].u1 * 2 + scrollX;
	v[1].v1 = v[1].v1 + scrollY;
	v[1].u1 = v[1].u1 + spread;
	v[1].v2 = v[1].v1 + spread;
	v[1].u2 = v[1].u1 - spread;
	v[1].u1 += spread;
	v[2].u1 = v[2].u1 * 2 + scrollX;
	v[2].v1 = v[2].v1 + scrollY;
	v[2].u1 = v[2].u1 + spread;
	v[2].v2 = v[2].v1 + spread;
	v[2].u2 = v[2].u1 - spread;
	v[2].u1 += spread;
	v[3].u1 = v[3].u1 * 2 + scrollX;
	v[3].v1 = v[3].v1 + scrollY;
	v[3].u1 = v[3].u1 + spread;
	v[3].v2 = v[3].v1 + spread;
	v[3].u2 = v[3].u1 - spread;
	v[3].u1 += spread;
	pDev->v->SetVertexShader(pDev,0x344);
	setConstant(pDev,0,&V4(0.3f, 0.59f, 0.11f, 1.0f),1);
	V4 color1 = colorConstant(filterSettings()->m_14);
	setConstant(pDev,1,&color1,1);
	V4 color2 = colorConstant(filterSettings()->m_08);
	setConstant(pDev,2,&color2,1);
	{
		float f = filterSettings()->m_20;
		setConstant(pDev,3,&V4(f, f, f, f),1);
	}
	{
		float f = filterSettings()->m_00 / (scale * 80.0f);
		setConstant(pDev,4,&V4(f, f, f, 1.0f),1);
	}
	float strength = filterSettings()->m_04;
	setConstant(pDev,5,&V4(strength, strength, strength, strength),1);
	{
		float f = filterSettings()->m_24;
		setConstant(pDev,6,&V4(f, f, f, f),1);
	}
	setConstant(pDev,7,&V4(0.55f, 0.45f, 0.5f, 0.5f),1);
	setRenderState(27,0);
	DX8Wrapper::Apply_Render_State_Changes();
	pDev->v->SetTexture(pDev,0,(IDirect3DBaseTexture8*)m_18);
	pDev->v->SetTexture(pDev,1,0);
	setStageState(2,2);
	setStageState(3,1);
	setStageState(1,2);
	setStageState(5,2);
	setStageState(6,1);
	setStageState(4,2);
	setStageState(11,0);
	pDev->v->SetPixelShader(pDev,m_0C);
	pDev->v->SetNativeShader(pDev,0);
	pDev->v->SetVertexShader(pDev,0x344);
	pDev->v->DrawPrimitiveUP(pDev,5,2,v,44);
	DynamicIBAccessClass ib(2,606);
	BoxDynamicVBAccessClass vb(2,14,202,0);
	((ScreenGridRva007D95B0*)this)->update(&ib,606,&vb,202,10,10,(float)xpos,(float)ypos,(float)width,(float)height,displaySize);
	DX8Wrapper::Set_Index_Buffer(ib,0);
	DX8Wrapper::Set_Vertex_Buffer((const DynamicVBAccessClass&)vb);
	DX8Wrapper::Apply_Render_State_Changes();
	if (glowEnabled) {
		pDev->v->SetTexture(pDev,3,(IDirect3DBaseTexture8*)m_48);
		pDev->v->SetTexture(pDev,4,(IDirect3DBaseTexture8*)m_48);
	}
	else {
		pDev->v->SetTexture(pDev,3,(IDirect3DBaseTexture8*)m_18);
		pDev->v->SetTexture(pDev,4,(IDirect3DBaseTexture8*)m_18);
	}
	pDev->v->SetTexture(pDev,1,((const TextureBaseClass*)&m_10)->Peek_D3D_Base_Texture());
	pDev->v->SetTexture(pDev,2,((const TextureBaseClass*)&m_14)->Peek_D3D_Base_Texture());
	pDev->v->SetSamplerState(pDev,0,1,3);
	pDev->v->SetSamplerState(pDev,0,2,3);
	pDev->v->SetSamplerState(pDev,1,1,1);
	pDev->v->SetSamplerState(pDev,1,2,1);
	pDev->v->SetSamplerState(pDev,2,1,1);
	pDev->v->SetSamplerState(pDev,2,2,1);
	pDev->v->SetSamplerState(pDev,3,1,3);
	pDev->v->SetSamplerState(pDev,3,2,3);
	pDev->v->SetSamplerState(pDev,4,1,3);
	pDev->v->SetSamplerState(pDev,4,2,3);
	pDev->v->SetRenderState(pDev,27,1);
	setRenderState(19,3);
	setRenderState(20,4);
	pDev->v->SetPixelShader(pDev,m_08);
	DX8Wrapper::Set_Render_Target(0,true);
	if (strength>0) {
		pDev->v->SetVertexShader(pDev,0x444);
		if (g_Va012BC294)
			DX8Wrapper::Draw_Triangles(0,200,0,202);
		else {
			pDev->v->DrawPrimitiveUP(pDev,5,2,v,44);
		}
	}
	reset();
	return true;
}
