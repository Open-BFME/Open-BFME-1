// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
//
// Rva0090E470Thing's virtual at vtable slot 3 (0x0113A668), retail RVA
// 0x0090D280, 1392 bytes with its switch tables.
//
// The object is a named texture with a colour at +0x40.  The method loads the
// texture, then recolours its top surface in place: a compressed texture (the
// fourth letter of the name is 'D' or 'd') gets a 16 step ramp of the colour
// written straight into its first 16 texels, a 32 bit surface takes the colour
// in every texel that is not white, and a 4444 surface takes the colour's hue
// and scales its own saturation by it.
//
// Nothing in retail names the method.

#include "vector3.h"
#include "wwmath.h"

// Both are the Zero Hour bodies (colorspace.h).  They have to be visible here:
// the compiler then knows that neither keeps the address of its arguments.
inline __declspec(noinline) void RGB_To_HSV(Vector3 &hsv,const Vector3 &rgb)
// modified from Foley et al. page 592
// converts rgb[0..1] to h [0,360), s and v in [0,1]
// negative h values are to signify undefined
{
	float max=WWMath::Max(rgb.X,rgb.Y);
	max=WWMath::Max(max,rgb.Z);
	float min=WWMath::Min(rgb.X,rgb.Y);
	min=WWMath::Min(min,rgb.Z);

	// value
	hsv.Z=max;

	// saturation
	hsv.Y=(max!=0.0f)?((max-min)/max):0.0f;
	if (hsv.Y==0.0f) hsv.X=-1.0f;
	else
	{
		float delta=max-min;
		if (rgb.X==max)
			hsv.X=(rgb.Y-rgb.Z)/delta;
		else if (rgb.Y==max)
			hsv.X=2.0f+ (rgb.Z-rgb.X)/delta;
		else if (rgb.Z==max)
			hsv.X=4.0f+ (rgb.X-rgb.Y)/delta;
		hsv.X*=60.0f;
		if (hsv.X<0.0f) hsv.X+=360.0f;
	}
}

inline __declspec(noinline) void HSV_To_RGB(Vector3 &rgb, const Vector3 &hsv)
{
	float h=hsv.X;
	float s=hsv.Y;
	float v=hsv.Z;	

	if (hsv.Y==0.0f)	{
		rgb.Set(v,v,v);
	} else	{
		float f,p,q,t;		

		int i;

		if (h==360.0f) h=0.0f;

		h/=60.0f;
		i=WWMath::Floor(h);
		f=h-i;
		p=v*(1.0f-s);
		q=v*(1.0f-(s*f));
		t=v*(1.0f-(s*(1.0f-f)));
		switch (i)	{
		case 0:
			rgb.Set(v,t,p);
			break;
		case 1:
			rgb.Set(q,v,p);
			break;
		case 2:
			rgb.Set(p,v,t);
			break;
		case 3:
			rgb.Set(p,q,v);
			break;
		case 4:
			rgb.Set(t,p,v);
			break;
		case 5:
			rgb.Set(v,p,q);
			break;
		}
	}
}

class BFMEDebugStream008FC660
{
public:
	virtual BFMEDebugStream008FC660 *Put_Unsigned(unsigned value);
	virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
	virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
	virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
	virtual void Slot30(); virtual void Slot34();
	virtual BFMEDebugStream008FC660 *Put_String(const char *text);
	virtual void Slot3C(); virtual void Slot40(); virtual void Slot44(); virtual void Slot48();
	virtual BFMEDebugStream008FC660 *Finish(int report);
};

class BFMEDebugClass008FC660
{
public:
	virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
	virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
	virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
	virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
	virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
	virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5C();
	virtual void Begin_Report();
	virtual void Slot64(); virtual void Slot68();
	virtual BFMEDebugStream008FC660 *Get_Stream(void *owner, void *context);
};

extern void *g_Rva00F36E5C;
#define g_BFMEDebug reinterpret_cast<BFMEDebugClass008FC660 *>(g_Rva00F36E5C)
extern void _bfme_debugRecordCallsite(int kind);

static __forceinline void BFME_DX8_ErrorCode(unsigned result)
{
	if (result != 0) {
		_bfme_debugRecordCallsite(1);
		g_BFMEDebug->Begin_Report();
		g_BFMEDebug->Get_Stream(0, 0)->Put_String("DX8 error ")->Put_Unsigned(result)->Finish(1);
	}
}

struct IDirect3DSurface9
{
	virtual void s00();
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
};

struct IDirect3DTexture9
{
	virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
	virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
	virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
	virtual void s30(); virtual void s34(); virtual void s38(); virtual void s3c();
	virtual void s40(); virtual void s44();
	virtual unsigned __stdcall GetSurfaceLevel(unsigned level, IDirect3DSurface9 **surface);
};

// BFME's SurfaceClass is a one-pointer value.
class SurfaceClass
{
public:
	struct SurfaceDescription
	{
		int Format;
		unsigned Width;
		unsigned Height;
	};

	SurfaceClass(IDirect3DSurface9 *surface);
	~SurfaceClass();
	void Get_Description(SurfaceDescription &description);
	void *Lock(int *pitch, bool discard);
	void Unlock();

private:
	IDirect3DSurface9 *D3DSurface;
};

enum
{
	FORMAT_A8R8G8B8 = 21,
	FORMAT_X8R8G8B8 = 22,
	FORMAT_R5G6B5 = 23,
	FORMAT_X1R5G5B5 = 24,
	FORMAT_A1R5G5B5 = 25,
	FORMAT_A4R4G4B4 = 26,
	FORMAT_A8R3G3B2 = 29,
	FORMAT_X4R4G4B4 = 30,
	FORMAT_A8P8 = 40,
	FORMAT_A8L8 = 51
};

class Rva0090C2F0Inner
{
public:
	void rva0090CD00LoadFromMemory(const char *name);

	void *m_vtable;
	int m_unknown04;
	IDirect3DTexture9 *m_texture;		///< this+0x08
};

class Rva0090E470Thing
{
public:
	virtual const char *Get_Name();
	virtual void slot04();
	virtual void slot08();
	virtual void method();

private:
	char f04[0x10];
	Rva0090C2F0Inner *m_holder;			///< this+0x14
	char f18[0x24];
	const char *m_name;					///< this+0x3c
	unsigned m_color;					///< this+0x40
};

// The brightness of each of the 16 ramp entries.
static const unsigned short RampScale[16] =
{
	0xff, 0xef, 0xdf, 0xd3, 0xc3, 0xae, 0xa7, 0x97,
	0x87, 0x7b, 0x6b, 0x5b, 0x4f, 0x3f, 0x2f, 0x23
};

void Rva0090E470Thing::method()
{
	m_holder->rva0090CD00LoadFromMemory(Get_Name());
	if (!m_holder->m_texture)
		return;

	IDirect3DSurface9 *level = 0;
	BFME_DX8_ErrorCode(m_holder->m_texture->GetSurfaceLevel(0, &level));
	SurfaceClass surface(level);
	if (level)
		level->Release();

	int pitch;
	void *pixels = surface.Lock(&pitch, false);
	SurfaceClass::SurfaceDescription desc;
	surface.Get_Description(desc);

	float blue = (m_color & 255) * (1.0f / 255.0f);
	float green = ((m_color >> 8) & 255) * (1.0f / 255.0f);
	Vector3 color(((m_color >> 16) & 255) * (1.0f / 255.0f), green, blue);
	unsigned entries[16];
	Vector3 shift;
	bool palette = m_name[3] == 'D' || m_name[3] == 'd';
	if (palette)
	{
		for (int i = 0; i < 16; ++i) {
			float scale = RampScale[i];
			int r = (int)(color.X * scale);
			int g = (int)(green * scale);
			int b = (int)(blue * scale);
			switch (desc.Format) {
			case FORMAT_A8R8G8B8:
			case FORMAT_X8R8G8B8:
				entries[i] = ((((0xffffff00 | r) << 8) | g) << 8) | b;
				break;
			case FORMAT_A4R4G4B4:
				entries[i] = ((((r >> 4) << 8) | g) >> 4 << 4) | (b >> 4) | 0xf000;
				break;
			case FORMAT_A1R5G5B5:
				entries[i] = ((((r >> 3) << 8) | g) >> 3 << 5) | (b >> 3) | 0x8000;
				break;
			case FORMAT_R5G6B5:
				entries[i] = ((((r >> 3) << 8) | g) >> 2 << 5) | (b >> 3);
				break;
			}
		}
	}
	else
		RGB_To_HSV(shift, color);
	switch (desc.Format) {
	case FORMAT_A8R8G8B8:
	case FORMAT_X8R8G8B8:
		if (palette) {
			unsigned *out = (unsigned *)pixels;
			out[0] = entries[0];
			out[1] = entries[1];
			out[2] = entries[2];
			out[3] = entries[3];
			out[4] = entries[4];
			out[5] = entries[5];
			out[6] = entries[6];
			out[7] = entries[7];
			out[8] = entries[8];
			out[9] = entries[9];
			out[10] = entries[10];
			out[11] = entries[11];
			out[12] = entries[12];
			out[13] = entries[13];
			out[14] = entries[14];
			out[15] = entries[15];
		} else {
			unsigned *p = (unsigned *)pixels;
			unsigned rowbytes = desc.Width * 4;
			for (unsigned y = 0; y < desc.Height; ++y) {
				for (unsigned x = 0; x < desc.Width; ++x, ++p) {
					if ((*p & 0xffffff) != 0xffffff) {
						double alpha = ((unsigned char *)p)[3] * (1.0 / 255.0);
						*p = ((((((int)(alpha * 255.0) << 8) | (int)(color.X * 255.0)) << 8)
							| (int)(green * 255.0)) << 8) | (int)(blue * 255.0);
					}
				}
				p += ((unsigned)pitch - rowbytes) / 4;
			}
		}
		break;

	case FORMAT_R5G6B5:
	case FORMAT_X1R5G5B5:
	case FORMAT_A1R5G5B5:
	case FORMAT_A4R4G4B4:
	case FORMAT_A8R3G3B2:
	case FORMAT_X4R4G4B4:
	case FORMAT_A8P8:
	case FORMAT_A8L8:
		if (palette) {
			for (int i = 0; i < 16; ++i)
				((unsigned short *)pixels)[i] = (unsigned short)entries[i];
		} else {
			unsigned short *p = (unsigned short *)pixels;
			for (unsigned y = 0; y < desc.Height; ++y, p += ((unsigned)pitch - desc.Width) / 2) {
				for (unsigned x = 0; x < desc.Width; ++x, ++p) {
					if (*p < 0xffff) {
						Vector3 rgb(((*p >> 8) & 15) * (1.0f / 15.0f), ((*p >> 4) & 15) * (1.0f / 15.0f),
							(*p & 15) * (1.0f / 15.0f));
						Vector3 hsv;
						RGB_To_HSV(hsv, rgb);
						hsv.X = shift.X;
						hsv.Y *= shift.Y;
						Vector3 result;
						HSV_To_RGB(result, hsv);
						float alpha = *p >> 12;
						*p = (((((unsigned short)(int)(result.X * 15.0f) << 4) | (int)(result.Y * 15.0f)) << 4)
							| (int)(result.Z * 15.0f)) | (int)alpha;
					}
				}
			}
		}
		break;
	}
	surface.Unlock();
}
