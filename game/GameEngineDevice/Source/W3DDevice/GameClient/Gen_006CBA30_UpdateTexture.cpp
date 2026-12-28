// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#include "../../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"
//
// Retail 0x006CBA30, 223 bytes. Near twin of the one-argument texture-name
// refresh at 0x006D0150 (Gen_006D0150_UpdateTexture.cpp): same
// BFMEGetWaterTrackTexture/ShroudTexture/Release_Ref shape, but the string
// type is UnicodeString (call target 0xc87c90, ?set@UnicodeString ...) not
// AsciiString, the fields sit at +0x3058/+0x3074/+0x3084 instead of
// +0x3064/+0x3078/+0x3088, and there is no name->compare() gate: this body
// always re-sets and re-fetches the texture. Identity is not recovered.



class TextureClass
{
public:
	void Release_Ref(void);
};

class ShroudFilter
{
};

class ShroudTexture
{
public:
	ShroudFilter *getFilter(void);

	TextureClass *m_texture;
	char m_padding04[0x10];
};

template <typename T>
class StringBase
{
	friend class UnicodeString;
private:
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();
	char *m_data;
};

class UnicodeString : private StringBase<char>
{
public:
	void set(const UnicodeString &other);
	char *&dataPtr() { return m_data; }
};

class TextureBaseClass { public: void Release_Ref(); };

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
	char *name, int mipCount, int format);

static inline void Gen006CBA30AssignTexture(
	TextureClass *&destination,
	const BFMEWaterTrackTextureHandle &texture)
{
	if (texture.m_texture)
		++*(unsigned short *)((char *)texture.m_texture + 4);
	if (destination)
		destination->Release_Ref();
	destination = texture.m_texture;
}

class Gen006CBA30Owner
{
public:
	void updateTexture(UnicodeString textureName);

private:
	char m_padding00[0x3058];
	ShroudTexture m_texture;
	char m_padding306c[0x3074 - 0x3058 - 0x14];
	UnicodeString m_textureName;
	char m_padding3078[0x3084 - 0x3078];
	UnicodeString m_defaultTextureName;
};

void Gen006CBA30Owner::updateTexture(UnicodeString textureName)
{
	if (textureName.dataPtr() == 0 ||
		*(unsigned short *)((char *)textureName.dataPtr() + 4) == 0)
	{
		textureName.set(m_defaultTextureName);
	}

	m_textureName.set(textureName);

	const char *text;
	if (m_textureName.dataPtr())
		text = m_textureName.dataPtr() + 8;
	else
		text = "";

	Gen006CBA30AssignTexture(
		m_texture.m_texture,
		BFMEGetWaterTrackTexture((char *)text, 0, 0));
	reinterpret_cast<TextureFilterClass *>(m_texture.getFilter())->Set_Mip_Mapping(TextureFilterClass::FILTER_TYPE_FAST);
}
