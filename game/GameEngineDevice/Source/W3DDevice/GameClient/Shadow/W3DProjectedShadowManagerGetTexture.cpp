// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

#include <string.h>

typedef char Char;
typedef int Int;
typedef bool Bool;

class TextureClass
{
public:
	void Release_Ref(void);
};

class BFMEWaterTrackTexture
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
			((BFMEWaterTrackTexture *)m_texture)->Release_Ref();
	}
	BFMEWaterTrackTextureHandle &operator=(const BFMEWaterTrackTextureHandle &that)
	{
		if (that.m_texture)
			++*(unsigned short *)((Char *)that.m_texture + 4);
		if (m_texture)
			((BFMEWaterTrackTexture *)m_texture)->Release_Ref();
		m_texture = that.m_texture;
		return *this;
	}
};

extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(
	Char *name, Int mipCount, Int format);

class TextureFilterClass
{
public:
	enum FilterType { FILTER_TYPE_NONE };

	void Set_Mip_Mapping(FilterType mipmap);

	Char m_pad00[0x0c];
	Int m_uAddress;
	Int m_vAddress;
};

class ShroudFilter : public TextureFilterClass
{
};

class ShroudTexture
{
public:
	ShroudFilter *getFilter(void);

	TextureClass *m_texture;
};

class HashableClass
{
public:
	virtual ~HashableClass(void);
	virtual const Char *Get_Key(void);

	HashableClass *m_next;
};

class HashTableClass
{
public:
	HashableClass *Find(const Char *key);
	void Add(HashableClass *entry);
};

class RefCountClass
{
public:
	virtual void Delete_This(void);
	void Add_Ref(void) { ++m_refs; }

	Int m_refs;
};

class W3DShadowTexture : public RefCountClass, public HashableClass
{
public:
	W3DShadowTexture(void) throw();

	void Set_Name(const Char *name)
	{
		strncpy(m_namebuf, name, sizeof(m_namebuf) - 1);
		m_namebuf[sizeof(m_namebuf) - 1] = 0;
	}
	void setTexture(const BFMEWaterTrackTextureHandle &texture) { m_texture = texture; }

	Char m_namebuf[32];
	BFMEWaterTrackTextureHandle m_texture;
	Char m_tail[0x70];
};

class W3DShadowTextureManager
{
public:
	W3DShadowTexture *peekTexture(const Char *name) { return (W3DShadowTexture *)texturePtrTable->Find(name); }
	W3DShadowTexture *getTexture(const Char *name)
	{
		W3DShadowTexture *texture = peekTexture(name);
		if (texture)
			texture->Add_Ref();
		return texture;
	}
	Bool addTexture(W3DShadowTexture *newTexture)
	{
		newTexture->Add_Ref();
		texturePtrTable->Add(newTexture);
		return true;
	}

	HashTableClass *texturePtrTable;
};

class W3DProjectedShadowManager
{
private:
	W3DShadowTexture *getTexture(const Char *name);

	Char m_pad00[0x24c];
	W3DShadowTextureManager *m_W3DShadowTextureManager;
};

// Finds the shadow texture "<name>.tga" in the manager's cache, or loads it,
// clamps it and caches it.  The caller owns the returned reference.
W3DShadowTexture *W3DProjectedShadowManager::getTexture(const Char *name)
{
	Char textureName[64];
	Int length = (Int)strlen(name);
	if (length > 0x3b)
		length = 0x3b;

	strncpy(textureName, name, length);
	strcpy(textureName + length, ".tga");

	W3DShadowTexture *texture = m_W3DShadowTextureManager->getTexture(textureName);
	if (texture == 0)
	{
		BFMEWaterTrackTextureHandle handle = BFMEGetWaterTrackTexture(textureName, 0, 0);
		if (!handle.m_texture)
			return 0;
		((ShroudTexture *)&handle)->getFilter()->m_uAddress = 1;
		((ShroudTexture *)&handle)->getFilter()->m_vAddress = 1;
		((ShroudTexture *)&handle)->getFilter()->Set_Mip_Mapping(TextureFilterClass::FILTER_TYPE_NONE);

		W3DShadowTexture *created = new W3DShadowTexture;
		created->Set_Name(textureName);
		m_W3DShadowTextureManager->addTexture(created);
		created->setTexture(handle);
		texture = created;
	}
	return texture;
}
