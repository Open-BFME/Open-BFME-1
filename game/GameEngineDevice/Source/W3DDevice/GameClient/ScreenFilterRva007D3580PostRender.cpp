// cl: /DNDEBUG /MD
// Retail 0x007D2D30: Rva007D3580::postRender.
// The BFME filter wrapper forwards a fourth Coord2D* display-size argument;
// the ZH ScreenBWFilterDOT3 body is the semantic source; this owner remains
// address-qualified because its constructor/vtable chain is distinct.

#include "d3dx8math.h"

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"



extern const Real g_rva0107533C;
extern Real g_bfmeDefaultBU;


#include "../../../../Libraries/Include/Lib/Coord2D.h"

enum FilterModes
{
	FM_NULL_MODE = 0
};

struct BfmeDevice;

struct BfmeDeviceVtable
{
	char pad000[0x104];
	long (__stdcall *SetTexture)(BfmeDevice *, unsigned int, void *);
	char pad108[0x44];
	long (__stdcall *DrawPrimitiveUP)(BfmeDevice *, unsigned int,
		unsigned int, const void *, unsigned int);
	char pad150[0x14];
	long (__stdcall *SetVertexShader)(BfmeDevice *, unsigned int);
};

struct BfmeDevice
{
	BfmeDeviceVtable *v;
};

// 012F1600 is EA's tactical view singleton, defined once as
// View *TheTacticalView in game/GameEngine/Source/GameClient/View.cpp.
class View;
extern View *TheTacticalView;
#define BfmeDeviceGlobal ((BfmeDevice *)DX8Wrapper::D3DDevice)
#define BfmeCurrentCapsGlobal ((struct BfmeCaps *)DX8Wrapper::CurrentCaps)
// Retail 0x013071BC. ScreenBWFilter::m_curFadeValue is a different static at
// 0x013071A8 (Rva007D1E60 postRender); naming both ScreenBWFilter collides.
extern float ZoomFadeValue;
extern "C" char __identifier("?ShaderDirty@ShaderClass@@1_NA");
#define g_rva007A2330Flag __identifier("?ShaderDirty@ShaderClass@@1_NA")
/* ShaderClass::_PresetAlphaShader is declared below. */

class BfmeTacticalView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual Int getWidth();
	virtual void slot16();
	virtual Int getHeight();
	virtual void slot18();
	virtual void getOrigin(Int *, Int *);
};

// TU-local view of the tactical view singleton; the witnessed slots are read here.
static inline BfmeTacticalView *theTacticalView() { return (BfmeTacticalView *)TheTacticalView; }

struct BfmeCaps
{
	char pad[0x272];
	Bool dot3;
};

class ShaderClass
{
public:
	static ShaderClass _PresetAlphaShader;
	unsigned int bits;
	ShaderClass(unsigned int value) : bits(value) {}
};

// This is the call-site ILT retained by retail.  Its body is the named
// DX8Wrapper::Set_Shader target behind that thunk.
void BaseHeightMapScorchSetShader(const ShaderClass &);

struct IDirect3DDevice8;
class DX8Caps;

class DX8Wrapper
{
	friend class Rva007D3580;

public:
	static void Set_DX8_Render_State(unsigned long, unsigned int);
	static void Set_DX8_Texture_Stage_State(unsigned int, unsigned long,
		unsigned int);
	static void Apply_Render_State_Changes();

protected:
	static DX8Caps *CurrentCaps;
	static IDirect3DDevice8 *D3DDevice;
};

void *__cdecl bfmeEndRenderToTexture();

class ScreenBWFilter
{
public:
	virtual Int init();
	virtual Int shutdown();
	virtual Bool preRender(Bool &, Int &);
	virtual Bool postRender(FilterModes, Coord2D &, Bool &, Coord2D *);
	virtual Bool setup(FilterModes);
	protected:
	virtual Int set(FilterModes);
	virtual void reset();
};

class Rva007D3580 : public ScreenBWFilter
{
public:
	virtual Int init();
	virtual Int shutdown();
	virtual Bool preRender(Bool &, Int &);
	virtual Bool postRender(FilterModes, Coord2D &, Bool &, Coord2D *);
	virtual Bool setup(FilterModes);
};

// ?postRender@Rva007D3580@@UAE_NW4FilterModes@@AAUCoord2D@@AA_NPAU3@@Z
Bool Rva007D3580::postRender(FilterModes mode, Coord2D &scrollDelta,
	Bool &doExtraRender, Coord2D *displaySize)
{
	void *tex = bfmeEndRenderToTexture();
	if (!tex)
		return false;
	if (!set(mode))
		return false;

	BfmeDevice *pDev = BfmeDeviceGlobal;
	Int xpos, ypos, width, height;
	struct Vertex
	{
		D3DXVECTOR4 p;
		unsigned int color;
		Real u;
		Real v;
	} v[4];

	theTacticalView()->getOrigin(&xpos, &ypos);
	width = theTacticalView()->getWidth();
	height = theTacticalView()->getHeight();

	v[0].p = D3DXVECTOR4(xpos + width - g_rva0107533C,
		ypos + height - g_rva0107533C, 0.0f, 1.0f);
	v[0].u = (g_bfmeDefaultBU / displaySize->x) *
		(Real)(xpos + width);
	v[0].v = (g_bfmeDefaultBU / displaySize->y) *
		(Real)(ypos + height);
	v[1].p = D3DXVECTOR4(xpos + width - g_rva0107533C,
		ypos - g_rva0107533C, 0.0f, 1.0f);
	v[1].u = (g_bfmeDefaultBU / displaySize->x) *
		(Real)(xpos + width);
	v[1].v = (g_bfmeDefaultBU / displaySize->y) * (Real)ypos;
	v[2].p = D3DXVECTOR4(xpos - g_rva0107533C,
		ypos + height - g_rva0107533C, 0.0f, 1.0f);
	v[2].u = (g_bfmeDefaultBU / displaySize->x) * (Real)xpos;
	v[2].v = (g_bfmeDefaultBU / displaySize->y) *
		(Real)(ypos + height);
	v[3].p = D3DXVECTOR4(xpos - g_rva0107533C,
		ypos - g_rva0107533C, 0.0f, 1.0f);
	v[3].u = (g_bfmeDefaultBU / displaySize->x) * (Real)xpos;
	v[3].v = (g_bfmeDefaultBU / displaySize->y) * (Real)ypos;
	unsigned int currentFade =
		((Int)((g_bfmeDefaultBU - ZoomFadeValue) * 255.0f) << 24) |
		0x00ffffff;
	v[0].color = currentFade;
	v[1].color = currentFade;
	v[2].color = currentFade;
	v[3].color = currentFade;

	pDev->v->SetVertexShader(pDev, 0x144);
	if (BfmeCurrentCapsGlobal->dot3)
	{
		DX8Wrapper::Set_DX8_Render_State(60, 0x80a5ca8e);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 26, 35);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 35);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 25);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 2, 1);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 3, 3);
		DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 24);
	}
	else
	{
		DX8Wrapper::Set_DX8_Render_State(60, 0x60606060);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 3);
		DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 4);
	}

	BfmeDeviceGlobal->v->SetTexture(BfmeDeviceGlobal, 0, tex);
	pDev->v->DrawPrimitiveUP(pDev, 5, 2, v,
		sizeof(Vertex));

	g_rva007A2330Flag = 1;
	BaseHeightMapScorchSetShader(
		ShaderClass(ShaderClass::_PresetAlphaShader.bits | 7));
	DX8Wrapper::Apply_Render_State_Changes();
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 4, 3);
	pDev->v->DrawPrimitiveUP(pDev, 5, 2, v,
		sizeof(Vertex));
	reset();
	return true;
}

// Retail 0x000173C3 jumps to the matched DX8Wrapper::Set_Shader at 0x006C5AC0.
#pragma comment(linker, "/alternatename:?BaseHeightMapScorchSetShader@@YAXABVShaderClass@@@Z=?j_000173c3@@YAXXZ")
// Retail 0x0003FAC6 jumps to the matched W3DShaderManager::endRenderToTexture at 0x00717420.
#pragma comment(linker, "/alternatename:?bfmeEndRenderToTexture@@YAPAXXZ=?j_0003fac6@@YAXXZ")
// One byte at VA 0x012D6DFC, ShaderClass::ShaderDirty (shader.cpp).
