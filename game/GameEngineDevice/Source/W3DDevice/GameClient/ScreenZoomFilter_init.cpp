// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x007D2390: filter init that loads shaders\monochromezoom.nvp and
// circleFade.tga.  Same device-global / chipset ladder as ScreenBWFilter::init
// plus a texture-handle member at this+8.

class TextureBaseClass
{
public:
	void Release_Ref();
};

class BFMEWaterTrackTextureHandle
{
public:
	TextureBaseClass *m_texture;
	~BFMEWaterTrackTextureHandle()
	{
		if (m_texture)
			((TextureBaseClass *)m_texture)->Release_Ref();
	}
};

BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char *name, int mipCount, int format);

class TextureHolder
{
public:
	void bind(const BFMEWaterTrackTextureHandle &h);
};

extern "C" int *__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
#define g_bfmeA986B __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")
extern "C" int *__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
#define g_bfmeB986B __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")
extern int ZoomCurrentFrame;
// W3DShaderManager.cpp owns the table at 0x012F9CCC.
extern "C" char * __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[10];
#define g_bfmePtr986B __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[6]
// Zoom-filter init reads the sibling target at VA 0x013071D4. The conversion
// helper's g_bfmeTarget986B is the distinct VA 0x013071E4 object.
extern char Rva00F071D4Target986B[];

int bfmeCheck986B(void);

// Matched body at 0x00718B70 (game/GameEngineDevice/Source/W3DDevice/GameClient/BfmeShaderLoader.cpp).
extern "C" void __identifier("?LoadAndCreateD3DShader@Rva00718B70ShaderLoader@@SAJPBDPAK@Z")() throw(...);
static __forceinline int loadAndCreateD3DShader_Call(const char *filename, unsigned int *shader)
{
	return ((int (__cdecl *)(const char *, unsigned int *))__identifier("?LoadAndCreateD3DShader@Rva00718B70ShaderLoader@@SAJPBDPAK@Z"))(filename, shader);
}

class ScreenZoomFilter
{
public:
	virtual int init();

private:
	unsigned int m_shader;
	TextureHolder m_tex;
};

int ScreenZoomFilter::init()
{
	int res;
	int hr;

	m_shader = 0;
	ZoomCurrentFrame = 0;

	if (g_bfmeA986B != 0 && g_bfmeB986B != 0)
	{
		if ((res = bfmeCheck986B()) != 0)
		{
			if (res >= 3)
			{
				hr = loadAndCreateD3DShader_Call("shaders\\monochromezoom.nvp", &m_shader);
				if (hr < 0)
					return 0;
				g_bfmePtr986B = Rva00F071D4Target986B;
				m_tex.bind(BFMEGetWaterTrackTexture("circleFade.tga", 0, 0));
				return 1;
			}
		}
	}
	return 0;
}
