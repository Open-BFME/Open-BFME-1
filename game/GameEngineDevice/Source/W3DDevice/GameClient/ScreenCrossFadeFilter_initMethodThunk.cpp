// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// Retail 0x007D3760: ScreenCrossFadeFilter::init, vtable 0x01128A50 slot 0.
// The constructor at 0x007D3740 installs that table; its slot 2 is the
// matched CrossFade preRender at 0x007D36B0 and slot 0 reaches this body
// through ILT 0x00044BCF.  BFME's texture loader returns a four-byte,
// reference-counted handle rather than the Zero Hour TextureClass pointer.

// The release leaf at 0x009EB7A0 is TextureBaseClass::Release_Ref in the real
// WW3D2 header, so the stage pointer uses that type rather than a stand-in.
#include "../../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"
#include <texture.h>

class BFMEWaterTrackTextureHandle
{
public:
	TextureBaseClass *m_texture;

	~BFMEWaterTrackTextureHandle(void)
	{
		if (m_texture)
			((TextureBaseClass *)m_texture)->Release_Ref();
	}
};

extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(
	char *name, int mipCount, int format);

class ShroudFilter
{
public:
	char m_padding00[0x0c];
	int m_uAddress;
	int m_vAddress;
};

class ShroudTexture
{
public:
	TextureBaseClass *m_texture;
	ShroudFilter *getFilter(void);
	__forceinline void bind(const BFMEWaterTrackTextureHandle &texture)
	{
		if (texture.m_texture)
			++*(unsigned short *)((char *)texture.m_texture + 4);
		if (m_texture)
			m_texture->Release_Ref();
		m_texture = texture.m_texture;
	}
};

// Retail 0x012F1270 is EA's `Display *TheDisplay`, defined once in
// game/GameEngine/Source/GameClient/Display.cpp.  Only the null test is
// observed here, so the forward declaration is all this TU needs.
class Display;
extern Display *TheDisplay;
extern "C" int __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" volatile int __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
class BfmeHandleCX;
extern BfmeHandleCX g_bfmeCurrentCZ;

class W3DFilterInterface
{
public:
	virtual int init(void);
};

// m_curFadeFrame is defined in W3DShaderManager.cpp (retail 0x0130720C, the
// recorded ?m_curFadeFrame@ScreenCrossFadeFilter@@1HA); the class view only
// declares it.  A static member does not change the class layout.
// MSVC 7.1 folds the static member's access level into its mangled linkage
// digit: a `protected:` declaration references it as ...@@1HA (retail's form),
// a `public:` one as ...@@2HA.  The real header (W3DShaderManager.h) and the
// UpdateFadeLevel thunk both declare it protected, so keep it here too.
class ScreenCrossFadeFilter : public W3DFilterInterface
{
public:
	int init(void);
protected:
	static int m_curFadeFrame;
};

extern W3DFilterInterface *W3DFilterTable[];
extern ScreenCrossFadeFilter screenCrossFadeFilter;

// ?init@ScreenCrossFadeFilter@@UAEHXZ
int ScreenCrossFadeFilter::init(void)
{
	if (!TheDisplay)
		return 0;

	ScreenCrossFadeFilter::m_curFadeFrame = 0;

	if (!__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))
		return 0;
	if (!__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))
		return 0;

	reinterpret_cast<ShroudTexture &>(g_bfmeCurrentCZ).bind(
		BFMEGetWaterTrackTexture((char *)"exmask_g.tga", 0, 0));

	if (!reinterpret_cast<ShroudTexture &>(g_bfmeCurrentCZ).m_texture)
		return 0;

	int result = 1;
	reinterpret_cast<ShroudTexture &>(g_bfmeCurrentCZ).getFilter()->m_uAddress = result;
	reinterpret_cast<ShroudTexture &>(g_bfmeCurrentCZ).getFilter()->m_vAddress = result;
	reinterpret_cast<TextureFilterClass *>(reinterpret_cast<ShroudTexture &>(g_bfmeCurrentCZ).getFilter())->Set_Mip_Mapping(TextureFilterClass::FILTER_TYPE_NONE);

	W3DFilterTable[3] = &screenCrossFadeFilter;
	return result;
}
