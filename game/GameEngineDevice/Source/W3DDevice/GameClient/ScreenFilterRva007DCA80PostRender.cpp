// cl: /DNDEBUG /MD
//
// Retail 0x007DBD40, 1911 bytes: slot 3 (postRender) of the smoke and glow
// screen filter; slots 0 and 2 are matched as Rva007DCA80::init and preRender.
// It blurs the rendered scene with a pulsing width, scrolls the two vapor
// textures, and draws one blended quad over the tactical view.
//
// Statement order from Open BFME 2, ScreenFilterRva007DCA80PostRender.cpp;
// offsets, device slots, constants and callees are BFME 1's own. Three details
// decide the code: the quad setup is its own scope, the texture coordinates
// are scaled in a loop with the scale factors in locals, and the additive flag
// at 0x012BC2C3 is an ordinary global, which lets its load move up.

#include "../../../../GameEngine/Source/Common/System/d3dx8math.h"
#include "../../../../Libraries/Source/math/MathCoord2D.h"

typedef float Real;

struct IDirect3DBaseTexture8;
struct IDirect3DSurface8;
struct Texture;

struct Device;
struct DeviceVtable
{
	char pad0[0xe4];
	long (__stdcall *SetRenderState)(Device *, unsigned long, unsigned);
	char pad1[0x104 - 0xe8];
	long (__stdcall *SetTexture)(Device *, unsigned, void *);
	char pad2[4];
	long (__stdcall *SetTextureStageState)(Device *, unsigned, unsigned,
		unsigned);
	char samplerGap[4];
	long (__stdcall *SetSamplerState)(Device *, unsigned, unsigned, unsigned);
	char pad3[0x14c - 0x118];
	long (__stdcall *DrawPrimitiveUP)(Device *, unsigned, unsigned,
		const void *, unsigned);
	char pad4[0x164 - 0x150];
	long (__stdcall *SetFVF)(Device *, unsigned);
	char pad5[0x170 - 0x168];
	long (__stdcall *SetVertexShader)(Device *, void *);
};

struct Device
{
	DeviceVtable *v;
};

class BfmeTacticalView
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual int getWidth() = 0;
	virtual void slot16() = 0;
	virtual int getHeight() = 0;
	virtual void slot18() = 0;
	virtual void getOrigin(int *, int *) = 0;
};

// Existing 0x0090DC60 routing declaration; ECX receives a handle address.
// The decoded receiver does not prove the canonical TextureBaseClass layout.
class TextureBaseClass
{
public:
	IDirect3DBaseTexture8 *Peek_D3D_Base_Texture() const;
};

class ShroudTexture
{
public:
	TextureBaseClass *p;
};

class DX8Wrapper
{
public:
	static void Set_Render_Target(IDirect3DSurface8 *, bool);
	static void Set_DX8_Render_State(unsigned long, unsigned);
	static void Apply_Render_State_Changes();
};

void BoxSetTexture(unsigned, TextureBaseClass *&);
unsigned bfmeCurrentCU();
void bfmeHighlightApply(unsigned, void *, unsigned, Texture *,
	IDirect3DSurface8 *, Texture *, IDirect3DSurface8 *);
extern "C" __declspec(dllimport) double floor(double);
// ?fast_float2long_round@@YAJM@Z absent-from-retail
// The native BaseType helper uses the active x87 rounding mode.
__forceinline long fast_float2long_round(float value)
{
	long result;
	__asm {
		fld [value]
		fistp [result]
	}
	return result;
}

extern "C" Device *__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A");
#define ScreenDevice __identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A")
class View;
extern View *TheTacticalView;
static inline BfmeTacticalView *tacticalView() { return (BfmeTacticalView *)TheTacticalView; }
extern bool HighlightRendering;

// This inherited layout view represents only the witnessed flag at +0xDBD.
struct GlobalData
{
	char pad[0xdbd];
	bool active;
};
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")

extern Real BfmeCameraGlobal12BB214;
// Retail 0x013073B8 (.data, zero-filled): phase of the glow pulse, 0 to 13.
Real g_Va013073B8 = 0.0f;
// Retail 0x012BC2C3 (.data, byte 0x01): additive blending instead of alpha blending.
bool g_Va012BC2C3 = true;

enum
{
	D3DRS_SRCBLEND = 0x13,
	D3DRS_DESTBLEND = 0x14,
	D3DRS_ALPHABLENDENABLE = 0x1B,
	D3DBLEND_ONE = 2,
	D3DBLEND_INVSRCCOLOR = 4,
	D3DBLEND_SRCALPHA = 5,
	D3DBLEND_INVSRCALPHA = 6
};

// One corner of the quad, named after its empty constructor at 0x007DB9B0.
struct Rva007DB9B0Vertex
{
	D3DXVECTOR4 p;
	unsigned color;
	Real u0, v0, u1, v1, u2, v2;
};

enum FilterModes { FM_NULL_MODE = 0 };

class Rva007DCA80
{
public:
	virtual int init();
	virtual int shutdown();
	virtual bool preRender(bool &, int &);
	virtual bool postRender(FilterModes, Coord2D &, bool &, Coord2D *);
	virtual bool setup(int);
	virtual int set(FilterModes);
	virtual void reset();

	unsigned long pixelShader;
	unsigned long vertexShader;
	unsigned pad0[2];
	Real m_14;
	int count;
	bool saved;
	char pad1[3];
	Real offset20, offset24, offset28;
	unsigned size;
	bool valid;
	char pad2[3];
	unsigned snap[3];
	TextureBaseClass *texture[3];
	IDirect3DSurface8 *surface[3];
	ShroudTexture vapor[2];
};

// ?postRender@Rva007DCA80@@UAE_NW4FilterModes@@AAVCoord2D@@AA_NPAV3@@Z
bool Rva007DCA80::postRender(FilterModes mode, Coord2D &unused, bool &extra,
	Coord2D *displaySize)
{
	TheWritableGlobalData->active = saved;
	HighlightRendering = false;
	if (valid)
	{
		DX8Wrapper::Set_Render_Target(0, true);
		reset();
		extra = true;
		valid = false;
		return true;
	}
	if (!set(mode))
		return false;
	// Glow width for each step of the pulse, for an 80-unit frame scale.
	int frameCounts[13] = { 15, 16, 15, 17, 18, 17, 20, 21, 19, 20, 17, 18, 16 };
	Real frameScale = 80.0f / BfmeCameraGlobal12BB214;

	Real frame = g_Va013073B8 + 0.6f;
	g_Va013073B8 = frame;
	if (frame >= 13.0f)
		g_Va013073B8 = 0.0f;
	Real framePosition = (Real)floor(g_Va013073B8);
	int frameIndex = fast_float2long_round(framePosition);
	count = (int)((float)frameCounts[frameIndex] * frameScale);
	if (count < 3)
		count = 3;

	bfmeHighlightApply(*(unsigned *)(bfmeCurrentCU() + 8), snap,
		size, (Texture *)texture[0], surface[1], (Texture *)texture[1], surface[0]);

	Device *device = ScreenDevice;
	typedef Rva007DB9B0Vertex Vertex;
	Vertex v[4];

	if (offset24 > 1.0f)
		offset24 -= 1.0f;
	if (offset20 < -1.0f)
		offset20 += 1.0f;
	if (offset28 > 1.0f)
		offset28 -= 1.0f;
	offset24 += 0.03f;
	offset20 -= 0.0225f;
	offset28 += 0.02f;

	ScreenDevice->v->SetTexture(ScreenDevice, 0, texture[0]);
	{
		int x0, y0, width, height;
		tacticalView()->getOrigin(&x0, &y0);
		width = tacticalView()->getWidth();
		height = tacticalView()->getHeight();

		BoxSetTexture(1, vapor[1].p);
		device->v->SetSamplerState(device, 1, 1, 1);
		device->v->SetSamplerState(device, 1, 2, 1);
		device->v->SetSamplerState(device, 2, 1, 1);
		device->v->SetSamplerState(device, 2, 2, 1);
		BoxSetTexture(2, vapor[0].p);
		device->v->SetTexture(device, 2,
			((TextureBaseClass *)&vapor[0])->Peek_D3D_Base_Texture());

		Real radius = 3.0f / frameScale;
		// bottom right
		v[0].p = D3DXVECTOR4(x0 + width - 0.5f, y0 + height - 0.5f, 0.0f, 1.0f);
		v[0].u0 = (Real)(x0 + width) / displaySize->x;
		v[0].v0 = (Real)(y0 + height) / displaySize->y;
		v[0].u1 = radius;
		v[0].v1 = radius;
		// top right
		v[1].p = D3DXVECTOR4(x0 + width - 0.5f, y0 - 0.5f, 0.0f, 1.0f);
		v[1].u0 = (Real)(x0 + width) / displaySize->x;
		v[1].v0 = (Real)y0 / displaySize->y;
		v[1].u1 = radius;
		v[1].v1 = 0;
		// bottom left
		v[2].p = D3DXVECTOR4(x0 - 0.5f, y0 + height - 0.5f, 0.0f, 1.0f);
		v[2].u0 = (Real)x0 / displaySize->x;
		v[2].v0 = (Real)(y0 + height) / displaySize->y;
		v[2].u1 = 0;
		v[2].v1 = radius;
		// top left
		v[3].p = D3DXVECTOR4(x0 - 0.5f, y0 - 0.5f, 0.0f, 1.0f);
		v[3].u0 = (Real)x0 / displaySize->x;
		v[3].v0 = (Real)y0 / displaySize->y;
		v[3].u1 = 0;
		v[3].v1 = 0;
		Real uScale = 2.0f;
		Real vScale = 1.0f;
		for (int i = 0; i < 4; i++)
		{
			v[i].u1 = uScale * v[i].u1 + offset20;
			v[i].v1 = vScale * v[i].v1 + offset24;
			v[i].v2 = v[i].v1;
			v[i].u2 = v[i].u1 - offset28;
			v[i].u1 = v[i].u1 + offset28;
		}
		v[0].color = 0xffffffff;
		v[1].color = 0xffffffff;
		v[2].color = 0xffffffff;
		v[3].color = 0xffffffff;
		if (g_Va012BC2C3)
		{
			DX8Wrapper::Set_DX8_Render_State(D3DRS_SRCBLEND, D3DBLEND_ONE);
			DX8Wrapper::Set_DX8_Render_State(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
		}
		else
		{
			DX8Wrapper::Set_DX8_Render_State(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			DX8Wrapper::Set_DX8_Render_State(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		}
		DX8Wrapper::Set_DX8_Render_State(D3DRS_ALPHABLENDENABLE, 1);
		DX8Wrapper::Apply_Render_State_Changes();
		device->v->SetRenderState(device, D3DRS_ALPHABLENDENABLE, 1);
		device->v->SetVertexShader(device, 0);
		device->v->SetFVF(device, 0x344 /* XYZRHW | DIFFUSE | TEX3 */);
		device->v->SetTextureStageState(device, 0, 1, 3);
		device->v->SetTextureStageState(device, 0, 0xb, 0);
		device->v->SetTextureStageState(device, 0, 2, 1);
		device->v->SetTextureStageState(device, 0, 3, 2);
		device->v->SetTextureStageState(device, 0, 5, 1);
		device->v->SetTextureStageState(device, 0, 6, 2);
		device->v->SetTextureStageState(device, 0, 4, 3);
		device->v->SetTextureStageState(device, 1, 1, 4);
		device->v->SetTextureStageState(device, 1, 0xb, 1);
		device->v->SetTextureStageState(device, 1, 2, 1);
		device->v->SetTextureStageState(device, 1, 3, 2);
		device->v->SetTextureStageState(device, 1, 4, 5);
		device->v->SetTextureStageState(device, 1, 5, 1);
		device->v->SetTextureStageState(device, 1, 6, 2);
		device->v->SetTextureStageState(device, 2, 1, 5);
		device->v->SetTextureStageState(device, 2, 0x18, 0);
		device->v->SetTextureStageState(device, 2, 0xb, 2);
		device->v->SetTextureStageState(device, 2, 2, 1);
		device->v->SetTextureStageState(device, 2, 3, 2);
		device->v->SetTextureStageState(device, 2, 4, 5);
		device->v->SetTextureStageState(device, 2, 5, 1);
		device->v->SetTextureStageState(device, 2, 6, 2);
		device->v->DrawPrimitiveUP(device, 5, 2, v, sizeof(Vertex));
	}
	reset();
	return true;
}
