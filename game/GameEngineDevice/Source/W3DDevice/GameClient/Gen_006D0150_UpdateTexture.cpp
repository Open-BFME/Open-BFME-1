// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "../../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"
// Retail 0x006D0150 is the one-argument texture-name refresh on the
// BFME height-map terrain subobject.  The paired 0x006D0280 body has the
// same operation with the second terrain slot shifted by four bytes.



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
public:
	int compare(const StringBase<T> &other) const;	// 0x0005FEB0 (ILT 0x000220C5)
};
class AsciiString
{
public:
	int compare(const AsciiString &other) const	// retail calls StringBase<char>::compare (0x0005FEB0)
	{
		return reinterpret_cast<const StringBase<char> *>(this)->compare(*reinterpret_cast<const StringBase<char> *>(&other));
	}
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	char *m_data;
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

static inline void Gen006D0150AssignTexture(
	TextureClass *&destination,
	const BFMEWaterTrackTextureHandle &texture)
{
	if (texture.m_texture)
		++*(unsigned short *)((char *)texture.m_texture + 4);
	if (destination)
		destination->Release_Ref();
	destination = texture.m_texture;
}

class Gen006D0150Owner
{
public:
	void updateTexture(AsciiString textureName);

private:
	char m_padding00[0x3064];
	ShroudTexture m_texture;
	AsciiString m_textureName;
	char m_padding307c[0xc];
	AsciiString m_defaultTextureName;
};

void Gen006D0150Owner::updateTexture(AsciiString textureName)
{
	if (textureName.m_data == 0 ||
		*(unsigned short *)((char *)textureName.m_data + 4) == 0)
	{
		((StringBase<char> *)&textureName)->set(*(const StringBase<char> *)&m_defaultTextureName);
	}

	AsciiString *name = &m_textureName;
	if (textureName.compare(*name) != 0)
	{
		((StringBase<char> *)name)->set(*(const StringBase<char> *)&textureName);

		const char *text;
		if (name->m_data)
			text = name->m_data + 8;
		else
			text = "";

		Gen006D0150AssignTexture(
			m_texture.m_texture,
			BFMEGetWaterTrackTexture((char *)text, 0, 0));
		reinterpret_cast<TextureFilterClass *>(m_texture.getFilter())->Set_Mip_Mapping(TextureFilterClass::FILTER_TYPE_FAST);
	}
}
