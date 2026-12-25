// cl: /DNDEBUG /MD /EHsc
// Constructor 0x007A4FD0 and initializer 0x007A4D40 pass the same 0x80-byte
// polygon object here. Its original class and method spelling are unproven;
// the address-derived owner distinguishes it from the larger water renderer.

#include "../../../../../GameEngine/Include/Common/ScalarTypes.h"



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureClass
{
public:
	void Release_Ref(void);
};

class TextureBaseClass
{
public:
	void Release_Ref(void);
};

class BFMEWaterTrackTextureHandle
{
public:
	TextureClass *m_texture;

	~BFMEWaterTrackTextureHandle(void)
	{
		if (m_texture)
			((TextureBaseClass *)m_texture)->Release_Ref();
	}
};

extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(
	Char *name, Int mipCount, Int format);

class TextureHolder
{
public:
	void bind(const BFMEWaterTrackTextureHandle &texture);
};

static inline void BFMEAssignWaterTrackTexture(
	TextureClass *&destination,
	const BFMEWaterTrackTextureHandle &texture)
{
	if (texture.m_texture)
		++*(unsigned short *)((char *)texture.m_texture + 4);
	if (destination)
		((TextureBaseClass *)destination)->Release_Ref();
	destination = texture.m_texture;
}

enum WW3DFormat
{
	WW3D_FORMAT_UNKNOWN = 0
};

enum WaterTextureIndex
{
	WATER_TEXTURE_0 = 0
};

class W3DRadarFormatCaps
{
public:
	Bool supportTextureFormat(WW3DFormat format);
};

// The device caps pointer at 0x01340578 is DX8Wrapper::CurrentCaps.
class DX8Caps;
class DX8Wrapper
{
public:
	static W3DRadarFormatCaps *&formatCaps() { return (W3DRadarFormatCaps *&)CurrentCaps; }
protected:
	static DX8Caps *CurrentCaps;
};
#define TheW3DRadarFormatCaps DX8Wrapper::formatCaps()

static __forceinline Bool BFMEWaterTrackIndexInRange(Int index)
{
	return (unsigned)index < 6;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

// Retail inlines this wrapper into StringBase<char> directly; declare just the
// StringBase<char> members it reaches (see build/whatif/wrapfix.py).
template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
public:
	void set(const StringBase<T> &other);
private:
	void releaseBuffer();
};
class AsciiString
{
public:
	Char *m_data;

	AsciiString();
	~AsciiString();

	AsciiString &operator=(const AsciiString &other) { ((StringBase<char> *)this)->set(*(const StringBase<char> *)&other); return *this; }

	Char *str(void) const
	{
		if (m_data)
			return m_data + 8;
		return (Char *)"";
	}

	Bool isEmpty(void) const
	{
		return m_data == 0 || *(unsigned short *)(m_data + 4) == 0;
	}
};

template <class T>
class RefCountPtr
{
	friend class Rva007A1230ArrayOwner;
public:
	RefCountPtr(void);
	~RefCountPtr(void);

private:
	T *m_referent;
};

class Rva007A1230ArrayOwner
{
public:
	Rva007A1230ArrayOwner(void *source);
	virtual ~Rva007A1230ArrayOwner(void);
	void setTexture(const AsciiString &name, WaterTextureIndex index);
	void rva007A4D40(void *source);

private:
	void releaseOwnedState(void);
	unsigned char m_flag04;
	unsigned char m_padding05[3];
	void *m_field08;
	AsciiString m_textureNames[6];
	RefCountPtr<TextureClass> m_textureReferences[6];
	unsigned char m_flag3c;
	unsigned char m_padding3d[0x0f];
	unsigned int m_value4c;
	unsigned int m_value50;
	// The initializer passes these raw values to AABoxClass(Vector3 *, int).
	unsigned int m_pointStorage;
	unsigned int m_pointCount;
	unsigned int m_value5c;
	unsigned int m_value60;
	unsigned char m_boundsValid;
	unsigned char m_padding65[3];
	// Initializer 0x007A4D40 copies the AABoxClass result to +0x68..+0x7F.
	unsigned char m_bounds[0x18];
};

typedef char WaterPolygonSize[(sizeof(Rva007A1230ArrayOwner) == 0x80) ? 1 : -1];

Rva007A1230ArrayOwner::Rva007A1230ArrayOwner(void *source)
	: m_flag04(0), m_field08(0)
{
	m_flag3c = 0;
	m_value4c = 0;
	m_value50 = 0;
	m_pointStorage = 0;
	m_pointCount = 0;
	m_value5c = 0;
	m_value60 = 0;
	m_boundsValid = 0;
	rva007A4D40(source);
}

Rva007A1230ArrayOwner::~Rva007A1230ArrayOwner()
{
	releaseOwnedState();
}

void Rva007A1230ArrayOwner::setTexture(
	const AsciiString &name, WaterTextureIndex index)
{
	register Rva007A1230ArrayOwner *self = this;
	Int indexValue = (Int)index;
	if (!BFMEWaterTrackIndexInRange(indexValue))
		return;

	self->m_textureNames[indexValue] = name;
	if (self->m_textureNames[indexValue].isEmpty())
		return;

	if (!self->m_flag04 && indexValue == 4)
	{
		Int format = 0;
		if (TheW3DRadarFormatCaps->supportTextureFormat(
			(WW3DFormat)0x3c))
			format = 0x3c;
		else if (TheW3DRadarFormatCaps->supportTextureFormat(
			(WW3DFormat)0x3e))
			format = 0x3e;
		else if (TheW3DRadarFormatCaps->supportTextureFormat(
			(WW3DFormat)0x3d))
			format = 0x3d;

		((TextureHolder *)((char *)self + 0x34))->bind(
			BFMEGetWaterTrackTexture(
				self->m_textureNames[4].str(), 1, format));
	}
	else
	{
		BFMEAssignWaterTrackTexture(
			self->m_textureReferences[indexValue].m_referent,
			BFMEGetWaterTrackTexture(
				self->m_textureNames[indexValue].str(), 0, 0));
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bind@TextureHolder@@QAEXABVBFMEWaterTrackTextureHandle@@@Z=??4Gen_005D2040@@QAEAAV0@ABV0@@Z")
#pragma comment(linker, "/alternatename:?releaseOwnedState@Rva007A1230ArrayOwner@@AAEXXZ=?bfmeClearUND@BfmeThingUND@@QAEXXZ")
