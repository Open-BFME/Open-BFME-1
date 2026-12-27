// cl: /DNDEBUG /MD /EHsc
// Retail 0x007D5020 (3851 bytes): postRender, slot 3 of the filter vftable
// 0x01128B24 that the matched Rva007D6B70 constructor installs. The BFME 2
// version is 0x000F7187. It drifts the scroll and spread offsets, uploads eight
// pixel shader constants, lets the grid helper 0x007D4AF0 fill a 10x10 dynamic
// grid, and draws the grid or a plain quad while the draw strength is positive.
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../GameEngine/Include/Common/Enums/FilterModes.h"
class StringClass
{
	char *m_Buffer;
	static char *m_EmptyString;
	static char m_NullChar;
	void Get_String(int, bool);
	void Free_String();

public:
	StringClass(int n = 0, bool temp = false) : m_Buffer(m_EmptyString)
	{
		Get_String(n, temp);
		m_Buffer[0] = m_NullChar;
	}
	~StringClass() { Free_String(); }
};
struct IDirect3DSurface8;
struct Texture;
struct IDirect3DBaseTexture8;
struct D3DXVECTOR4
{
	D3DXVECTOR4() {}
	D3DXVECTOR4(Real a, Real b, Real c, Real d)
	{
		x = a;
		y = b;
		z = c;
		w = d;
	}
	Real x, y, z, w;
};
struct RGBColor
{
	Real red, green, blue;
};
struct Device;
struct DeviceVtable
{
	char pad[0xe4];
	int(__stdcall *SetRenderState)(Device *, unsigned long, unsigned);
	char pad2[0x104 - 0xe8];
	int(__stdcall *SetTexture)(Device *, unsigned, void *);
	char pad3[0x10c - 0x108];
	int(__stdcall *SetTextureStageState)(Device *, unsigned, unsigned long, unsigned);
	char pad4[0x114 - 0x110];
	int(__stdcall *SetSamplerState)(Device *, unsigned, unsigned long, unsigned);
	char pad5[0x14c - 0x118];
	int(__stdcall *DrawPrimitiveUP)(Device *, unsigned, unsigned, const void *, unsigned);
	char pad6[0x164 - 0x150];
	int(__stdcall *SetFVF)(Device *, unsigned);
	char pad7[0x1ac - 0x168];
	int(__stdcall *SetPixelShader)(Device *, void *);
	char pad8[0x1b4 - 0x1b0];
	int(__stdcall *SetPixelShaderConstantF)(Device *, unsigned, const void *, unsigned);
};
struct Device
{
	DeviceVtable *v;
};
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
class DynamicVBAccessClass;
class DynamicIBAccessClass
{
public:
	DynamicIBAccessClass(unsigned short, unsigned short);
	~DynamicIBAccessClass();
	char m[0xc];
};
class BoxDynamicVBAccessClass
{
public:
	BoxDynamicVBAccessClass(unsigned, unsigned, unsigned short, unsigned);
	~BoxDynamicVBAccessClass();
	char m[0x18];
};
class DX8Wrapper
{
public:
	static void Set_Render_Target(IDirect3DSurface8 *, bool);
	static void Apply_Render_State_Changes();
	static void Set_Index_Buffer(const DynamicIBAccessClass &, unsigned short);
	static void Set_Vertex_Buffer(const DynamicVBAccessClass &);
	static void Draw_Triangles(unsigned short, unsigned short, unsigned short, unsigned short);
	static void Get_DX8_Render_State_Value_Name(StringClass &, unsigned long, unsigned int);
	static void Get_DX8_Texture_Stage_State_Value_Name(StringClass &, unsigned long, unsigned int);
	static __forceinline void Set_DX8_Render_State(unsigned long state, unsigned value)
	{
		if (ScreenRenderStates[state] == value)
			return;
		if (ScreenSnapshot)
		{
			StringClass s(0, true);
			Get_DX8_Render_State_Value_Name(s, state, value);
		}
		ScreenRenderStates[state] = value;
		ScreenDevice->v->SetRenderState(ScreenDevice, state, value);
		++number_of_DX8_calls;
		++ScreenRenderStateChanges;
	}
	static __forceinline void Set_DX8_Texture_Stage_State(unsigned stage, unsigned long state, unsigned value)
	{
		if (stage >= 8)
		{
			ScreenDevice->v->SetTextureStageState(ScreenDevice, stage, state, value);
			++number_of_DX8_calls;
			return;
		}
		if (ScreenTextureStageStates[stage][state] == value)
			return;
		if (ScreenSnapshot)
		{
			StringClass s(0, true);
			Get_DX8_Texture_Stage_State_Value_Name(s, state, value);
		}
		ScreenTextureStageStates[stage][state] = value;
		ScreenDevice->v->SetTextureStageState(ScreenDevice, stage, state, value);
		++number_of_DX8_calls;
		++ScreenTextureStageStateChanges;
	}
};
class TextureBaseClass
{
public:
	IDirect3DBaseTexture8 *Peek_D3D_Base_Texture() const;
	void *m;
};
class View
{
public:
	virtual void p00();
	virtual void p01();
	virtual void p02();
	virtual void p03();
	virtual void p04();
	virtual void p05();
	virtual void p06();
	virtual void p07();
	virtual void p08();
	virtual void p09();
	virtual void p10();
	virtual void p11();
	virtual void p12();
	virtual void p13();
	virtual void p14();
	virtual Int getWidth();
	virtual void p16();
	virtual Int getHeight();
	virtual void p18();
	virtual void getOrigin(Int *, Int *);
};
extern View *TheTacticalView;
struct GridGlobals
{
	Real m_00, m_04;
	RGBColor m_08, m_14;
	Real m_20, m_24;
	char pad[0x4c - 0x28];
	Real m_4C, m_50, m_54;
};
GridGlobals *GridScaleRva007D4AF0();
void bfmeHighlightApply(unsigned int, void *, unsigned int, Texture *, IDirect3DSurface8 *, Texture *,
                        IDirect3DSurface8 *);
extern Real BfmeCameraGlobal12BB214;
// Only read here. They are file statics: retail reads the first one before the
// store through doExtraRender.
static Bool g_Va01307281; // glow enabled
static Bool g_Va01307280; // draw the grid
class ScreenGridRva007D4AF0
{
public:
	void update(DynamicIBAccessClass *ib, Int indexCount, BoxDynamicVBAccessClass *vb, Int vertexCount,
	            Int columns, Int rows, Real left, Real top, Real width, Real height, Coord2D *displaySize);
};
class Rva007D6B70
{
public:
	virtual int init();
	virtual int shutdown();
	virtual Bool preRender(Bool &, Int &);
	virtual Bool postRender(FilterModes mode, Coord2D &scrollDelta, Bool &doExtraRender,
	                        Coord2D *displaySize);
	virtual Bool setup(FilterModes);
	virtual int set(FilterModes);
	virtual void reset();
	void *m_pixelShader;
	void *m_08, *m_0C;
	TextureBaseClass m_texture1, m_texture2;
	Texture *m_renderTexture;
	void *m_1C;
	Real m_scrollX, m_scrollY, m_spread;
	char m_glowSamples[0xc];
	Texture *m_glowTexture, *m_3C;
	IDirect3DSurface8 *m_glowSurface, *m_44;
};
__forceinline D3DXVECTOR4 colorConstant(RGBColor color)
{
	return D3DXVECTOR4(color.red, color.green, color.blue, 1.0f);
}
Bool Rva007D6B70::postRender(FilterModes mode, Coord2D &scrollDelta, Bool &doExtraRender,
                             Coord2D *displaySize)
{
	DX8Wrapper::Set_Render_Target(0, true);
	if (!set(mode))
		return false;
	doExtraRender = true;
	Device *pDev = ScreenDevice;
	if (g_Va01307281)
		bfmeHighlightApply(0x3f4ccccd /* 0.8f */, m_glowSamples, 0x100, m_renderTexture, m_glowSurface,
		                   m_glowTexture, m_44);
	struct Vertex
	{
		D3DXVECTOR4 p;
		unsigned color;
		Real u, v, u1, v1, u2, v2;
	} v[4];
	Int xpos, ypos, width, height;
	TheTacticalView->getOrigin(&xpos, &ypos);
	width = TheTacticalView->getWidth();
	height = TheTacticalView->getHeight();
	if (m_scrollY > 1.0f)
		m_scrollY -= 1.0f;
	if (m_scrollX < -1.0f)
		m_scrollX += 1.0f;
	if (m_spread > 1.0f)
		m_spread -= 1.0f;
	m_scrollY += GridScaleRva007D4AF0()->m_4C * 0.03f;
	m_scrollX -= GridScaleRva007D4AF0()->m_4C * 0.0225f;
	m_spread += GridScaleRva007D4AF0()->m_50 * 0.005;
	Real scale = BfmeCameraGlobal12BB214 * 0.0125f;
	if (scale > 6.0f)
		scale = 6.0f;
	else if (scale < 0.6f)
		scale = 0.6f;
	Real amplitude = GridScaleRva007D4AF0()->m_54 * scale;
	v[0].p = D3DXVECTOR4((xpos + width) - 0.5f, (ypos + height) - 0.5f, 0.0f, 1.0f);
	v[0].u = (Real)(xpos + width) / displaySize->x;
	v[0].v = (Real)(ypos + height) / displaySize->y;
	v[0].u1 = amplitude;
	v[0].v1 = amplitude;
	v[1].p = D3DXVECTOR4((xpos + width) - 0.5f, (ypos)-0.5f, 0.0f, 1.0f);
	v[1].u = (Real)(xpos + width) / displaySize->x;
	v[1].v = (Real)(ypos) / displaySize->y;
	v[1].u1 = amplitude;
	v[1].v1 = 0.0f;
	v[2].p = D3DXVECTOR4((xpos)-0.5f, (ypos + height) - 0.5f, 0.0f, 1.0f);
	v[2].u = (Real)(xpos) / displaySize->x;
	v[2].v = (Real)(ypos + height) / displaySize->y;
	v[2].u1 = 0.0f;
	v[2].v1 = amplitude;
	v[3].p = D3DXVECTOR4((xpos)-0.5f, (ypos)-0.5f, 0.0f, 1.0f);
	v[3].u = (Real)(xpos) / displaySize->x;
	v[3].v = (Real)(ypos) / displaySize->y;
	v[3].u1 = 0.0f;
	v[3].v1 = 0.0f;
	for (Int i = 0; i < 4; ++i)
	{
		v[i].color = 0x64ffffff;
		v[i].u1 = v[i].u1 * 2 + m_scrollX;
		v[i].v1 += m_scrollY;
		Real u = v[i].u1 + m_spread;
		v[i].v2 = v[i].v1 + m_spread;
		v[i].u2 = u - m_spread;
		v[i].u1 = u + m_spread;
	}
	pDev->v->SetFVF(pDev, 0x344);
	pDev->v->SetPixelShaderConstantF(pDev, 0, &D3DXVECTOR4(0.3f, 0.59f, 0.11f, 1.0f), 1);
	D3DXVECTOR4 color1 = colorConstant(GridScaleRva007D4AF0()->m_14);
	pDev->v->SetPixelShaderConstantF(pDev, 1, &color1, 1);
	D3DXVECTOR4 color2 = colorConstant(GridScaleRva007D4AF0()->m_08);
	pDev->v->SetPixelShaderConstantF(pDev, 2, &color2, 1);
	{
		Real f = GridScaleRva007D4AF0()->m_20;
		pDev->v->SetPixelShaderConstantF(pDev, 3, &D3DXVECTOR4(f, f, f, f), 1);
	}
	{
		Real f = GridScaleRva007D4AF0()->m_00 / (scale * 80.0f);
		pDev->v->SetPixelShaderConstantF(pDev, 4, &D3DXVECTOR4(f, f, f, 1.0f), 1);
	}
	Real strength = GridScaleRva007D4AF0()->m_04;
	pDev->v->SetPixelShaderConstantF(pDev, 5, &D3DXVECTOR4(strength, strength, strength, strength), 1);
	{
		Real f = GridScaleRva007D4AF0()->m_24;
		pDev->v->SetPixelShaderConstantF(pDev, 6, &D3DXVECTOR4(f, f, f, f), 1);
	}
	pDev->v->SetPixelShaderConstantF(pDev, 7, &D3DXVECTOR4(0.55f, 0.45f, 0.5f, 0.5f), 1);
	DX8Wrapper::Set_DX8_Render_State(27, 1);
	DX8Wrapper::Apply_Render_State_Changes();
	pDev->v->SetTexture(pDev, 0, m_renderTexture);
	pDev->v->SetTexture(pDev, 1, 0);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 1);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 5, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 6, 1);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 4, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 11, 0);
	DynamicIBAccessClass ib(2, 606);
	BoxDynamicVBAccessClass vb(2, 14, 202, 0);
	((ScreenGridRva007D4AF0 *)this)
	    ->update(&ib, 606, &vb, 202, 10, 10, (Real)xpos, (Real)ypos, (Real)width, (Real)height, displaySize);
	DX8Wrapper::Set_Index_Buffer(ib, 0);
	DX8Wrapper::Set_Vertex_Buffer((const DynamicVBAccessClass &)vb);
	DX8Wrapper::Apply_Render_State_Changes();
	if (g_Va01307281)
	{
		pDev->v->SetTexture(pDev, 3, m_3C);
		pDev->v->SetTexture(pDev, 4, m_3C);
	}
	else
	{
		pDev->v->SetTexture(pDev, 3, m_renderTexture);
		pDev->v->SetTexture(pDev, 4, m_renderTexture);
	}
	pDev->v->SetTexture(pDev, 1, m_texture1.Peek_D3D_Base_Texture());
	pDev->v->SetTexture(pDev, 2, m_texture2.Peek_D3D_Base_Texture());
	pDev->v->SetSamplerState(pDev, 0, 1, 3);
	pDev->v->SetSamplerState(pDev, 0, 2, 3);
	pDev->v->SetSamplerState(pDev, 1, 1, 1);
	pDev->v->SetSamplerState(pDev, 1, 2, 1);
	pDev->v->SetSamplerState(pDev, 2, 1, 1);
	pDev->v->SetSamplerState(pDev, 2, 2, 1);
	pDev->v->SetSamplerState(pDev, 3, 1, 3);
	pDev->v->SetSamplerState(pDev, 3, 2, 3);
	pDev->v->SetSamplerState(pDev, 4, 1, 3);
	pDev->v->SetSamplerState(pDev, 4, 2, 3);
	pDev->v->SetRenderState(pDev, 27, 1);
	DX8Wrapper::Set_DX8_Render_State(19, 2);
	DX8Wrapper::Set_DX8_Render_State(20, 2);
	pDev->v->SetPixelShader(pDev, m_pixelShader);
	DX8Wrapper::Set_Render_Target(0, true);
	if (strength > 0.0f)
	{
		if (g_Va01307280)
			DX8Wrapper::Draw_Triangles(0, 200, 0, 202);
		else
		{
			pDev->v->SetFVF(pDev, 0x344);
			pDev->v->DrawPrimitiveUP(pDev, 5, 2, v, sizeof(Vertex));
		}
	}
	reset();
	return true;
}
