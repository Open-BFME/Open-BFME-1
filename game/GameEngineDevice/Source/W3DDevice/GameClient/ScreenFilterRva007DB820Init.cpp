// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug
#include "dx8wrapper.h"

// Rva007DB820::init at retail RVA 0x007DB1F0 (1035 bytes).
// Lane 05 scratch reconstruction; the integer alias in the first sample
// normalization loop preserves retail's [ebx+ecx+8] SIB ordering.

struct Surface;
struct Texture;
struct Device;

struct TextureVtable {
	char p0[8];
	unsigned long (__stdcall *Release)(Texture *);
	char p1[0x48 - 12];
	long (__stdcall *GetSurfaceLevel)(Texture *, unsigned, Surface **);
};

struct Texture {
	TextureVtable *v;
};

struct DeviceVtable {
	char p[0x5c];
	long (__stdcall *CreateTexture)(
		Device *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned,
		Texture **, void *);
};

struct Device {
	DeviceVtable *v;
};

// 0x012F9D04 and 0x012F9D0C are W3DShaderManager's render target surfaces, tested here for non-null.
extern "C" unsigned __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" unsigned __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");

int bfmeCheck986B();
void bfmeCopyCuSnap(void *, void *);

#include "texture.h"

class BFMEWaterTrackTextureHandle {
public:
	TextureClass *m_texture;

	~BFMEWaterTrackTextureHandle()
	{
		if (m_texture)
			((TextureBaseClass *)m_texture)->Release_Ref();
	}
};

BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char *, int, int);

class Rva007DB820TextureRef {
public:
	TextureClass *p;

	__forceinline void bind(const BFMEWaterTrackTextureHandle &t)
	{
		if (t.m_texture)
			++*(unsigned short *)((char *)t.m_texture + 4);
		if (p)
			p->Release_Ref();
		p = t.m_texture;
	}
};

// Matched at 0x00718B70 in BfmeShaderLoader.cpp.
class Rva00718B70ShaderLoader {
public:
	static long LoadAndCreateD3DShader(const char *, unsigned long *);
};

struct GridGlobals {
	char pad[0x54];
	float scale;
	int count;
};

GridGlobals *GridScaleRva007D95B0();

struct Rva007DB820Sample {
	float x;
	float y;
	float weight;
};

struct Rva007DB820Samples {
	Rva007DB820Sample *begin;
	Rva007DB820Sample *end;
	Rva007DB820Sample *capacity;

	unsigned size()
	{
		return end - begin;
	}

	Rva007DB820Sample &operator[](unsigned n)
	{
		return begin[n];
	}
};

struct Rva007DB820Snap {
	int mode;
	int count;
	float a;
	float b;
	float c;
	float d;
};

// Retail 0x0130733C. Same static Rva007DB820::set already names Rva007DB820FadeCurrentFrame.
extern int Rva007DB820FadeCurrentFrame;
// Retail 0x012F9CE8 (.data, zero-filled): active ring-filter singleton slot.
// W3DShaderManager.cpp owns the table at 0x012F9CCC.
extern "C" void * __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[10];
#define RingFilterSlot __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[7]
class Rva007DB820;
extern Rva007DB820 RingFilterObject;

class Rva007DB820 {
public:
	virtual int init();
	virtual int shutdown();
	unsigned shader[3];
	Rva007DB820TextureRef vapor[2];
	Texture *texture0;
	Surface *surface0;
	char pad[0x2c - 0x20];
	Rva007DB820Samples samples0;
	Rva007DB820Samples samples1;
	Texture *texture1;
	Texture *texture2;
	Surface *surface1;
	Surface *surface2;
};

int Rva007DB820::init()
{
	shader[0] = 0;
	Rva007DB820FadeCurrentFrame = 0;

	if (!__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A") || !__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))
		return 0;

	int chip = bfmeCheck986B();
	if (chip == 0)
		return 0;
	if (chip < 8)
		return 0;

	vapor[0].bind(BFMEGetWaterTrackTexture("EXVapor01.tga", 0, 0));
	vapor[1].bind(BFMEGetWaterTrackTexture("EXVapor02.tga", 0, 0));

	bool failed = false;
	if (reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8())->v->CreateTexture(
			reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8()), 512, 512, 1, 1, 21, 0, &texture0, 0) >= 0)
	{
		if (texture0->v->GetSurfaceLevel(texture0, 0, &surface0) < 0)
			failed = true;
	}
	if (reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8())->v->CreateTexture(
			reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8()), 512, 512, 1, 1, 21, 0, &texture1, 0) >= 0)
	{
		if (texture1->v->GetSurfaceLevel(texture1, 0, &surface1) < 0)
			failed = true;
	}
	if (reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8())->v->CreateTexture(
			reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8()), 512, 512, 1, 1, 21, 0, &texture2, 0) >= 0)
	{
		if (texture2->v->GetSurfaceLevel(texture2, 0, &surface2) < 0)
			failed = true;
	}

	if (failed || !surface2 || !surface1 || !surface0)
	{
		shutdown();
		return 0;
	}

	Rva00718B70ShaderLoader::LoadAndCreateD3DShader("shaders\\ring.nvp", reinterpret_cast<unsigned long *>(&shader[0]));
	Rva00718B70ShaderLoader::LoadAndCreateD3DShader("shaders\\ring1.nvp", reinterpret_cast<unsigned long *>(&shader[1]));
	Rva00718B70ShaderLoader::LoadAndCreateD3DShader("shaders\\ring2.nvp", reinterpret_cast<unsigned long *>(&shader[2]));

	RingFilterSlot = &RingFilterObject;

	Rva007DB820Snap s;
	s.mode = 1;
	s.count = GridScaleRva007D95B0()->count;
	s.b = .06f;
	s.d = .11f;
	s.a = .18f;
	s.c = 4.5f;
	bfmeCopyCuSnap(&samples0, &s);

	s.mode = 2;
	s.count = GridScaleRva007D95B0()->count;
	s.b = .06f;
	s.d = .11f;
	s.a = .18f;
	s.c = 4.5f;
	bfmeCopyCuSnap(&samples1, &s);

	float total = 0;
	for (unsigned i = 0; i < samples0.size(); ++i)
		total += samples0[i].weight;

	float inv = 1.0f / total;
	unsigned &base = *(unsigned *)&samples0.begin;
	for (unsigned j = 0; j < samples0.size(); ++j)
		*(float *)(j * 12 + base + 8) *= inv;

	total = 0;
	for (unsigned k = 0; k < samples1.size(); ++k)
		total += samples1[k].weight;

	inv = 1.0f / total;
	for (unsigned l = 0; l < samples1.size(); ++l)
		samples1[l].weight *= inv;

	return 1;
}
