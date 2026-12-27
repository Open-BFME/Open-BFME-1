// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x007D1020, 1206 bytes.  The vtable at 0x0112898C is installed by
// the ScreenBWFilter constructor at 0x007D0CB0; slot 5 is this set method.

#include <string.h>
#include "d3dx8math.h"
// Retail keeps ShaderClass::_PresetOpaqueShader (0x012D6E08) beside the screen
// filter's own shader cache word; shader.h declares the real identity.
#include "shader.h"

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"



class TextureBaseClass;

class Vector4
{
public:
	float X;
	float Y;
	float Z;
	float W;
};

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
	~StringClass() throw()
	{
		Free_String();
	}
};

class VertexMaterialClass
{
public:
	virtual void Delete_This();
	int refs;
	enum PresetType { PRELIT_DIFFUSE };
	static VertexMaterialClass *Get_Preset(PresetType);
	void Release_Ref()
	{
		if (!--refs)
			Delete_This();
	}
};

class TextureClass
{
public:
	void Release_Ref();
};

class TextureHandle
{
public:
	TextureClass *p;
	TextureHandle() : p(0) {}
	~TextureHandle() throw()
	{
		if (p)
			p->Release_Ref();
	}
};

void BoxSetTexture(unsigned int, TextureBaseClass *&);

struct BfmeDevice;
struct BfmeDeviceVtable
{
	void *reserved000[57];
	long (__stdcall *SetRenderState)(BfmeDevice *, unsigned long,
		unsigned int);
	void *reserved0e8[49];
	long (__stdcall *SetPixelShader)(BfmeDevice *, unsigned int);
	void *reserved1ac[1];
	long (__stdcall *SetPixelShaderConstant)(BfmeDevice *, unsigned int,
		const void *, unsigned int);
};

struct BfmeDevice
{
	BfmeDeviceVtable *v;
};

#define ScreenMaterial (*(VertexMaterialClass * *)((char *)&__identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A") + 4))
extern "C" unsigned int __identifier("?render_state_changed@DX8Wrapper@@1IA");
#define TheBoxTextureDirtyMask __identifier("?render_state_changed@DX8Wrapper@@1IA")
// ShaderDirty is protected in ShaderClass; this view keeps its link name.
struct ShaderClassState : public ShaderClass { using ShaderClass::ShaderDirty; };
#define ScreenShaderDirty ShaderClassState::ShaderDirty
extern "C" unsigned int __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A");
#define ScreenCurrentShader __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A")
extern "C" bool __identifier("?SnapshotActivated@WW3D@@0_NA");
#define ScreenSnapshot __identifier("?SnapshotActivated@WW3D@@0_NA")
extern "C" unsigned int __identifier("?RenderStates@DX8Wrapper@@1PAIA")[];
#define ScreenRenderStates __identifier("?RenderStates@DX8Wrapper@@1PAIA")
extern "C" BfmeDevice *__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A");
#define ScreenDevice __identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A")
extern "C" unsigned int __identifier("?render_state_changes@DX8Wrapper@@1IA");
#define ScreenStateChanges __identifier("?render_state_changes@DX8Wrapper@@1IA")
extern unsigned int number_of_DX8_calls;

class DX8Wrapper
{
public:
	static void Apply_Render_State_Changes();
	static void Get_DX8_Render_State_Value_Name(StringClass &,
		unsigned long, unsigned int);
	static BfmeDevice *_Get_D3D_Device8()
	{
		return ScreenDevice;
	}

	static __forceinline void Set_DX8_Render_State(unsigned long state,
		unsigned int value)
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
		++ScreenStateChanges;
	}

	static __forceinline void Set_Pixel_Shader_Constant(int reg,
		const void *data, int count)
	{
		int memsize = sizeof(Vector4) * count;
		if (memcmp(data, &Pixel_Shader_Constants[reg], memsize) == 0)
			return;
		memcpy(&Pixel_Shader_Constants[reg], data, memsize);
		_Get_D3D_Device8()->v->SetPixelShaderConstant(
			_Get_D3D_Device8(), reg, data, count);
		++number_of_DX8_calls;
	}

protected:
	static Vector4 Pixel_Shader_Constants[8];
};

class FadeView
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
	virtual void setMode(int) = 0;
	virtual void slot45() = 0;
	virtual void setFilter(int) = 0;
};

// 012F1600 is EA's tactical view singleton, defined once as
// View *TheTacticalView in game/GameEngine/Source/GameClient/View.cpp.
class View;
extern View *TheTacticalView;
static inline FadeView *theTacticalView() { return (FadeView *)TheTacticalView; }

enum FilterModes
{
	FM_NULL_MODE = 0,
	FM_VIEW_BW_BLACK_AND_WHITE = 1,
	FM_VIEW_BW_RED_AND_WHITE = 2,
	FM_VIEW_BW_GREEN_AND_WHITE = 3
};

#include "../../../../Libraries/Include/Lib/Coord2D.h"

class ScreenBWFilter
{
protected:
	static Int m_fadeFrames;
	static Int m_fadeDirection;
	static Int m_curFadeFrame;
	static Real m_curFadeValue;
	friend class Rva007D1020ScreenBWFilter;
};

class Rva007D1020ScreenBWFilter
{
	unsigned int m_dwBWPixelShader;

public:
	virtual Int init();
	virtual Int shutdown();
	virtual Bool preRender(Bool &, Int &);
	virtual Bool postRender(FilterModes, Coord2D &, Bool &, Coord2D *);
	virtual Bool setup(FilterModes);
	static void setFadeParameters(Int, Int);

protected:
	virtual Int set(FilterModes);
	virtual void reset();
};

// ?set@ScreenBWFilter@@MAEHW4FilterModes@@@Z
Int Rva007D1020ScreenBWFilter::set(FilterModes mode)
{
	if (mode > FM_NULL_MODE)
	{
		if (ScreenBWFilter::m_fadeDirection > 0)
		{
			ScreenBWFilter::m_curFadeFrame++;
			Int fade = ScreenBWFilter::m_curFadeFrame;
			if (fade < ScreenBWFilter::m_fadeFrames)
			{
				ScreenBWFilter::m_curFadeValue = (Real)fade / (Real)ScreenBWFilter::m_fadeFrames;
			}
			else
			{
				ScreenBWFilter::m_curFadeFrame = 0;
				ScreenBWFilter::m_curFadeValue = 1.0f;
				ScreenBWFilter::m_fadeDirection = 0;
			}
		}
		else if (ScreenBWFilter::m_fadeDirection < 0)
		{
			ScreenBWFilter::m_curFadeFrame++;
			Int fade = ScreenBWFilter::m_curFadeFrame;
			if (fade < ScreenBWFilter::m_fadeFrames)
			{
				ScreenBWFilter::m_curFadeValue = 1.0f - (Real)fade / (Real)ScreenBWFilter::m_fadeFrames;
			}
			else
			{
				ScreenBWFilter::m_curFadeValue = 0.0f;
				theTacticalView()->setMode(FM_NULL_MODE);
				theTacticalView()->setFilter(0);
				ScreenBWFilter::m_curFadeFrame = 0;
				ScreenBWFilter::m_fadeDirection = 0;
			}
		}

		VertexMaterialClass *vmat =
			VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
		if (vmat)
			++vmat->refs;
		if (ScreenMaterial)
			ScreenMaterial->Release_Ref();
		ScreenMaterial = vmat;
		TheBoxTextureDirtyMask |= 0x4000;
		if (vmat)
			vmat->Release_Ref();

		if (ScreenShaderDirty || ShaderClass::_PresetOpaqueShader.Get_Bits() != ScreenCurrentShader)
		{
			ScreenCurrentShader = ShaderClass::_PresetOpaqueShader.Get_Bits();
			TheBoxTextureDirtyMask |= 0x8000;
			StringClass s;
		}
		{
			TextureHandle tex;
			BoxSetTexture(0, (TextureBaseClass *&)tex.p);
		}

		DX8Wrapper::Apply_Render_State_Changes();
		DX8Wrapper::Set_DX8_Render_State(23, 8);
		DX8Wrapper::Set_DX8_Render_State(14, 0);
		DX8Wrapper::Apply_Render_State_Changes();

// ?_Get_D3D_Device8@DX8Wrapper@@QAEXXZ absent-from-retail
		DX8Wrapper::_Get_D3D_Device8()->v->SetPixelShader(
			DX8Wrapper::_Get_D3D_Device8(), m_dwBWPixelShader);

		{
			D3DXVECTOR4 c0(0.3f, 0.59f, 0.11f, 1.0f);
			DX8Wrapper::Set_Pixel_Shader_Constant(0, &c0, 1);
		}

		D3DXVECTOR4 color(1.0f, 1.0f, 1.0f, 1.0f);
		if (mode == FM_VIEW_BW_BLACK_AND_WHITE)
		{
			color.x = 1.0f;
			color.y = 1.0f;
			color.z = 1.0f;
		}
		if (mode == FM_VIEW_BW_RED_AND_WHITE)
		{
			color.x = 1.0f;
			color.y = 0.0f;
			color.z = 0.0f;
		}
		if (mode == FM_VIEW_BW_GREEN_AND_WHITE)
		{
			color.x = 0.0f;
			color.y = 1.0f;
			color.z = 0.0f;
		}

		DX8Wrapper::Set_Pixel_Shader_Constant(1, &color, 1);
		D3DXVECTOR4 c2(ScreenBWFilter::m_curFadeValue, ScreenBWFilter::m_curFadeValue,
			ScreenBWFilter::m_curFadeValue, 1.0f);
		DX8Wrapper::Set_Pixel_Shader_Constant(2, &c2, 1);
		return true;
	}
	return false;
}
