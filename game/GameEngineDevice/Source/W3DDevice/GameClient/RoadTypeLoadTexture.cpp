// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Retail 0x0091F2F0 is the DX8VertexBufferClass constructor (dx8vertexbuffer.cpp).
#pragma comment(linker, "/alternatename:??0BfmeDX8VertexBuffer@@QAE@IGW4UsageType@0@I@Z=??0DX8VertexBufferClass@@QAE@IGW4UsageType@0@I@Z")
#include "../../../../Libraries/Source/WWVegas/WW3D2/texturefilter.h"
// BFME retail 0x00708030: RoadType::loadTexture.

#include "../../../../GameEngine/Include/Common/ScalarTypes/Int.h"
typedef unsigned char Bool;
#include "../../../../GameEngine/Include/Common/ScalarTypes/UnsignedShort.h"
#include "../../../../GameEngine/Include/Common/ScalarTypes/Char.h"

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

static inline void BFMEAssignWaterTrackTexture(
	TextureClass *&destination,
	const BFMEWaterTrackTextureHandle &texture)
{
	if (texture.m_texture)
		++*(UnsignedShort *)((Char *)texture.m_texture + 4);
	if (destination)
		((TextureBaseClass *)destination)->Release_Ref();
	destination = texture.m_texture;
}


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
	AsciiString &operator=(const AsciiString &other) { ((StringBase<char> *)this)->set(*(const StringBase<char> *)&other); return *this; }
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	Char *str(void) const
	{
		if (m_data)
			return m_data + 8;
		return (Char *)"";
	}

	Char *m_data;
};

class Gen_00920a60
{
public:

	Char m_pad00[0x0c];
	Int m_uAddress;
	Int m_vAddress;
};

class ShroudFilter : public Gen_00920a60
{
};

class ShroudTexture
{
public:
	ShroudFilter *getFilter(void);

	TextureClass *m_texture;
};

class BfmeDX8VertexBuffer
{
public:
	enum UsageType
	{
		USAGE_DEFAULT = 0,
		USAGE_DYNAMIC = 1
	};

	BfmeDX8VertexBuffer(unsigned fvf, UnsignedShort count,
		UsageType usage, unsigned size);

private:
	Char m_body[0x20];
};

class DX8IndexBufferClass
{
public:
	enum UsageType
	{
		USAGE_DEFAULT = 0,
		USAGE_DYNAMIC = 1
	};

	DX8IndexBufferClass(unsigned count, UsageType usage);

private:
	Char m_body[0x18];
};

class GlobalData
{
private:
	Char m_pad00[0xa60];

public:
	UnsignedShort m_maxRoadVertex;
	UnsignedShort m_padA62;
	Int m_maxRoadIndex;
};

extern GlobalData *TheWritableGlobalData;

#define BFME_GLOBAL_DATA TheWritableGlobalData

Bool g_Va012F9C31 = 0;	// 0x012F9C31

#define BFME_ROAD_DYNAMIC g_Va012F9C31

class RoadType
{
public:
	void loadTexture(AsciiString path, Int id);

private:
	TextureClass *m_roadTexture;
	BfmeDX8VertexBuffer *m_vertexRoad;
	DX8IndexBufferClass *m_indexRoad;
	Int m_numRoadVertices;
	Int m_numRoadIndices;
	Int m_uniqueID;
	Bool m_isAutoLoaded;
	Char m_pad19[3];
	Int m_stackingOrder;
	AsciiString m_texturePath;
};

void RoadType::loadTexture(AsciiString path, Int id)
{
	BFMEAssignWaterTrackTexture(m_roadTexture,
		BFMEGetWaterTrackTexture(path.str(), 3, 0));

	reinterpret_cast<TextureFilterClass *>(((ShroudTexture *)this)->getFilter())->Set_Mip_Mapping(TextureFilterClass::FILTER_TYPE_BEST);
	((ShroudTexture *)this)->getFilter()->m_uAddress = 0;
	((ShroudTexture *)this)->getFilter()->m_vAddress = 0;

	m_vertexRoad = new BfmeDX8VertexBuffer(
		0x142, (UnsignedShort)(BFME_GLOBAL_DATA->m_maxRoadVertex + 4),
		(BFME_ROAD_DYNAMIC ? BfmeDX8VertexBuffer::USAGE_DYNAMIC :
		 BfmeDX8VertexBuffer::USAGE_DEFAULT), 0);
	m_indexRoad = new DX8IndexBufferClass(
		BFME_GLOBAL_DATA->m_maxRoadIndex + 4,
		(BFME_ROAD_DYNAMIC ? DX8IndexBufferClass::USAGE_DYNAMIC :
		 DX8IndexBufferClass::USAGE_DEFAULT));

	m_numRoadVertices = 0;
	m_numRoadIndices = 0;
	AsciiString *texturePath = &m_texturePath;
	texturePath->operator=(path);
	m_uniqueID = id;
}
