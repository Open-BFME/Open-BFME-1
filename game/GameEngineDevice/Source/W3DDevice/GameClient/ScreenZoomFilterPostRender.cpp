// cl: /DNDEBUG /MD
// Retail 0x007D24A0: postRender of the zoom screen filter, slot 3 of the vtable
// at 0x011289D4 (slot 0 is the matched init at 0x007D2390, slot 5 the matched
// set at 0x007D1F00, slot 6 the matched reset at 0x007D2230). Those units call
// the class ScreenZoomFilter; retail's thunk table contradicts that name, so the
// class keeps an address-derived name here.
//
// Draws the captured frame through the monochrome zoom pixel shader with the
// zoom texture on stage 1, then, while the pulse counter runs, repeats the
// quad up to 30 times, shrunk by 0.99 and blended at alpha 0x15.
#include <string.h>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Source/math/MathCoord2D.h"
#include "../../../../GameEngine/Include/Common/Enums/FilterModes.h"

struct D3DXVECTOR4
{
	float x, y, z, w;
	D3DXVECTOR4() {}
	D3DXVECTOR4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
	operator const float *() const { return &x; }
};

struct BfmeDevice;

// The device keeps its D3D8 type name but is a Direct3D 9 object.
struct BfmeDeviceVt
{
	char pad000[0xe4];
	long (__stdcall *SetRenderState)(BfmeDevice *, unsigned int, unsigned int);
	char pad0e8[0x104 - 0xe8];
	long (__stdcall *SetTexture)(BfmeDevice *, unsigned int, void *);
	char pad108[0x114 - 0x108];
	long (__stdcall *SetSamplerState)(BfmeDevice *, unsigned int, unsigned int, unsigned int);
	char pad118[0x14c - 0x118];
	long (__stdcall *DrawPrimitiveUP)(BfmeDevice *, unsigned int, unsigned int, const void *, unsigned int);
	char pad150[0x164 - 0x150];
	long (__stdcall *SetFVF)(BfmeDevice *, unsigned int);
	char pad168[0x1ac - 0x168];
	long (__stdcall *SetPixelShader)(BfmeDevice *, unsigned int);
	char pad1b0[0x1b4 - 0x1b0];
	long (__stdcall *SetPixelShaderConstantF)(BfmeDevice *, unsigned int, const float *, unsigned int);
};

struct BfmeDevice
{
	BfmeDeviceVt *vt;
};

class Vector4
{
public:
	float X, Y, Z, W;
};

extern unsigned int number_of_DX8_calls;

struct IDirect3DDevice8;

class DX8Wrapper
{
public:
	static BfmeDevice *_Get_D3D_Device8() { return (BfmeDevice *)D3DDevice; }
	static void Apply_Render_State_Changes();
	static void Set_DX8_Render_State(unsigned long state, unsigned int value);
	static __forceinline void Set_Pixel_Shader_Constant(int reg, const void *data, int count)
	{
		int memsize = sizeof(Vector4) * count;
		if (memcmp(data, &Pixel_Shader_Constants[reg], memsize) == 0)
			return;
		memcpy(&Pixel_Shader_Constants[reg], data, memsize);
		_Get_D3D_Device8()->vt->SetPixelShaderConstantF(_Get_D3D_Device8(), reg, (const float *)data, count);
		number_of_DX8_calls++;
	}

protected:
	static IDirect3DDevice8 *D3DDevice;
	static Vector4 Pixel_Shader_Constants[];
};

class TextureBaseClass;
void BoxSetTexture(unsigned int stage, TextureBaseClass *&texture);

// The call names the retained ILT of W3DShaderManager::endRenderToTexture.
void *__cdecl bfmeEndRenderToTexture();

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

// TU-local view of the tactical view singleton; only these slots are read.
class View;
extern View *TheTacticalView;
static inline BfmeTacticalView *theTacticalView() { return (BfmeTacticalView *)TheTacticalView; }

// TU-local view of the game logic singleton; only the frame is read.
class GameLogic;
extern GameLogic *TheGameLogic;
struct ZoomLogicView
{
	char pad00[0x3c];
	int frame;
};
static inline int zoomLogicFrame() { return ((ZoomLogicView *)TheGameLogic)->frame; }

// Defined with ScreenZoomFilter::set.
extern int ZoomPulse;
extern int ZoomLastFrame;
extern bool ZoomPulseDown;
extern float ZoomFadeValue;

class Rva007D24A0Filter
{
public:
	virtual Int init();
	virtual Int shutdown();
	virtual Bool preRender(Bool &, Int &);
	virtual Bool postRender(FilterModes, Coord2D &, Bool &, Coord2D *);
	virtual Bool setup(FilterModes);
	virtual Int set(FilterModes);
	virtual void reset();

private:
	unsigned int m_shader;			// +0x04
	TextureBaseClass *m_texture;	// +0x08
	Int m_savedMode;				// +0x0c
};

// ?postRender@Rva007D24A0Filter@@UAE_NW4FilterModes@@AAVCoord2D@@AA_NPAV3@@Z
Bool Rva007D24A0Filter::postRender(FilterModes mode, Coord2D &scrollDelta,
	Bool &doExtraRender, Coord2D *displaySize)
{
	void *tex = bfmeEndRenderToTexture();
	BoxSetTexture(1, m_texture);
	DX8Wrapper::Apply_Render_State_Changes();
	if (!tex)
		return false;
	if (!set(mode))
		return false;

	BfmeDevice *pDev = DX8Wrapper::_Get_D3D_Device8();
	struct _TRANS_LIT_TEX2_VERTEX
	{
		D3DXVECTOR4 p;
		unsigned int color;
		Real u;
		Real v;
		Real u2;
		Real v2;
	} v[4];
	Int xpos, ypos, width, height;

	DX8Wrapper::_Get_D3D_Device8()->vt->SetTexture(DX8Wrapper::_Get_D3D_Device8(), 0, tex);

	theTacticalView()->getOrigin(&xpos, &ypos);
	width = theTacticalView()->getWidth();
	height = theTacticalView()->getHeight();

	Real zoom;
	if (ZoomFadeValue < 0.02f)
		zoom = 10.0f;
	else
		zoom = 0.15f / ZoomFadeValue;
	Real aspect = (Real)width / (Real)height;

	// bottom right
	v[0].p = D3DXVECTOR4(xpos + width - 0.5f, ypos + height - 0.5f, 0.0f, 1.0f);
	v[0].u = (Real)(xpos + width) / displaySize->x;
	v[0].v = (Real)(ypos + height) / displaySize->y;
	v[0].u2 = 0.5f + zoom * aspect;
	v[0].v2 = 0.5f + zoom;
	// top right
	v[1].p = D3DXVECTOR4(xpos + width - 0.5f, ypos - 0.5f, 0.0f, 1.0f);
	v[1].u = (Real)(xpos + width) / displaySize->x;
	v[1].v = (Real)ypos / displaySize->y;
	v[1].u2 = 0.5f + zoom * aspect;
	v[1].v2 = 0.5f - zoom;
	// bottom left
	v[2].p = D3DXVECTOR4(xpos - 0.5f, ypos + height - 0.5f, 0.0f, 1.0f);
	v[2].u = (Real)xpos / displaySize->x;
	v[2].v = (Real)(ypos + height) / displaySize->y;
	v[2].u2 = 0.5f - zoom * aspect;
	v[2].v2 = 0.5f + zoom;
	// top left
	v[3].p = D3DXVECTOR4(xpos - 0.5f, ypos - 0.5f, 0.0f, 1.0f);
	v[3].u = (Real)xpos / displaySize->x;
	v[3].v = (Real)ypos / displaySize->y;
	v[3].u2 = 0.5f - zoom * aspect;
	v[3].v2 = 0.5f - zoom;
	v[0].color = 0xffffffff;
	v[1].color = 0xffffffff;
	v[2].color = 0xffffffff;
	v[3].color = 0xffffffff;

	D3DXVECTOR4 color(0.6f * 0.8f, 0.6f * 0.8f, 1.0f * 0.8f, 0.8f * 0.8f);
	DX8Wrapper::_Get_D3D_Device8()->vt->SetPixelShader(DX8Wrapper::_Get_D3D_Device8(), m_shader);
	DX8Wrapper::Set_Pixel_Shader_Constant(0, D3DXVECTOR4(0.3f, 0.59f, 0.11f, 1.0f), 1);
	DX8Wrapper::Set_Pixel_Shader_Constant(1, color, 1);
	DX8Wrapper::Set_Pixel_Shader_Constant(3, D3DXVECTOR4(0.4f, 0.4f, 0.4f, 1.0f), 1);
	Real fade = ((1.0f - ZoomFadeValue) + 1.0f) * 0.5f;
	DX8Wrapper::Set_Pixel_Shader_Constant(2, D3DXVECTOR4(fade, fade, fade, 1.0f), 1);
	pDev->vt->SetSamplerState(pDev, 1, 1, 3);	// D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP
	pDev->vt->SetSamplerState(pDev, 1, 2, 3);	// D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP
	pDev->vt->SetFVF(pDev, 0x244);	// D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2
	pDev->vt->SetRenderState(pDev, 27, false);	// D3DRS_ALPHABLENDENABLE
	pDev->vt->DrawPrimitiveUP(pDev, 5 /* D3DPT_TRIANGLESTRIP */, 2, v, sizeof(_TRANS_LIT_TEX2_VERTEX));

	if (ZoomPulse)
	{
		if (ZoomLastFrame != zoomLogicFrame())
		{
			ZoomLastFrame = zoomLogicFrame();
			if (ZoomPulseDown)
			{
				ZoomPulse -= 3;
				if (ZoomPulse < 1)
				{
					ZoomPulseDown = false;
					ZoomPulse = 0;
				}
			}
			else
			{
				ZoomPulse += 3;
				if (ZoomPulse >= 30)
					ZoomPulseDown = true;
			}
		}
		DX8Wrapper::Set_DX8_Render_State(27, true);
		DX8Wrapper::Apply_Render_State_Changes();
		Int limit = ZoomPulse;
		if (limit > 30)
			limit = 30;
		for (Int i = 0; i < limit; i++)
		{
			for (Int j = 0; j < 4; j++)
			{
				v[j].color = 0x15ffffff;
				v[j].u = (v[j].u - 0.5f) * 0.99f + 0.5f;
				v[j].v = (v[j].v - 0.5f) * 0.99f + 0.5f;
			}
			pDev->vt->SetRenderState(pDev, 19, 5);	// D3DRS_SRCBLEND, D3DBLEND_SRCALPHA
			pDev->vt->SetRenderState(pDev, 20, 6);	// D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA
			pDev->vt->SetRenderState(pDev, 27, true);
			pDev->vt->DrawPrimitiveUP(pDev, 5 /* D3DPT_TRIANGLESTRIP */, 2, v, sizeof(_TRANS_LIT_TEX2_VERTEX));
		}
	}
	reset();
	return true;
}

// Retail 0x0003FAC6 jumps to the matched W3DShaderManager::endRenderToTexture at 0x00717420.
#pragma comment(linker, "/alternatename:?bfmeEndRenderToTexture@@YAPAXXZ=?j_0003fac6@@YAXXZ")
