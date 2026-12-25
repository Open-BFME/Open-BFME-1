// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// Retail 0x0094D450, 1111 bytes: rebuilds a texture atlas. It sorts the
// textures by area, packs them into a square made of 32-pixel cells, largest
// first, then creates the result texture and copies every texture into place.
//
// Open BFME 2 has the same function as TexturePacker::UpdateResultTexture
// (WW3D2/texturepacker.cpp), a name taken from a WorldBuilder twin; this one
// keeps the ledger's BfmeHostEY spelling. Layout, constants and callees are
// BFME 1's own; see identity_evidence/0094d450-atlas-iterator-layout.md.
//
// The area map must be the real STLport multimap with the real make_pair. Their
// bodies are then visible here, so the compiler knows that they do not keep the
// addresses of the temporaries, which decides the frame slots and registers.
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#define __PLACEMENT_VEC_NEW_INLINE
#include <map>

class TextureClass
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual bool Is_Initialized() const;		///< vtable +0x28

	void Release_Ref();
	void Add_Ref()
	{
		++m_refs;
	}

private:
	unsigned short m_refs;						///< +0x04
};

template <class T>
class RefCountPtr
{
public:
	RefCountPtr() : Referent(0) {}
	RefCountPtr(const RefCountPtr &other) : Referent(other.Referent)
	{
		if (Referent != 0)
			Referent->Add_Ref();
	}
	~RefCountPtr()
	{
		if (Referent != 0)
			Referent->Release_Ref();
	}
	bool operator<(const RefCountPtr &other) const
	{
		return Referent < other.Referent;
	}
	bool Is_Initialized() const
	{
		if (Referent)
			return Referent->Is_Initialized();
		return false;
	}

private:
	T *Referent;
};

typedef RefCountPtr<TextureClass> TexturePtr;

// Matched accessors of the texture handle: width (0x0090DC90) and height
// (0x0090DCC0).
class BfmeThingEF
{
public:
	int bfmeAskEF();
};

class BfmeThingGN
{
public:
	int bfmeAskGN();
};

// These are macros on purpose: an inline wrapper around the two calls changes
// the registers of the whole function.
#define getWidth(texture) (((BfmeThingEF *)&(texture))->bfmeAskEF())
#define getHeight(texture) (((BfmeThingGN *)&(texture))->bfmeAskGN())

// Releases the result texture (0x0090F240).
class BfmeThing930A
{
public:
	void bfmeGo930A();
};

// Creates the result texture (0x0090DBC0).
class Rva006D6050
{
public:
	void init(unsigned int width, unsigned int height, unsigned int format,
		unsigned int, unsigned int, unsigned int);
};

struct IDirect3DBaseTexture8;

class TextureBaseClass
{
public:
	IDirect3DBaseTexture8 *Peek_D3D_Base_Texture() const;
};

class W3DRadarResetSurface
{
public:
	~W3DRadarResetSurface();
	void clear(bool white);

	void *m_surface;
};

class W3DRadarResetTexture
{
public:
	W3DRadarResetSurface getSurfaceLevel();
};

struct RECT
{
	long left;
	long top;
	long right;
	long bottom;
};

extern "C" long __stdcall D3DXLoadSurfaceFromSurface(void *dst, const void *dstPalette,
	const RECT *dstRect, void *src, const void *srcPalette, const RECT *srcRect,
	unsigned long filter, unsigned long colorKey);
extern "C" long __stdcall D3DXFilterTexture(IDirect3DBaseTexture8 *texture,
	const void *palette, unsigned long srcLevel, unsigned long filter);

// The rectangle of one texture in the atlas, in pixels.
struct Rva0094D370Value
{
	unsigned int left;
	unsigned int top;
	unsigned int right;
	unsigned int bottom;
};

typedef _STL::map<TexturePtr, Rva0094D370Value> RectangleMap;

namespace _STL
{
template <> Rva0094D370Value &RectangleMap::operator[](const TexturePtr &);
}

// Mapped value of the area map, as spelled by its matched _M_insert 0x0094CA90.
struct Rva0094CA90Value
{
	Rva0094CA90Value(const TexturePtr &other) : texture(other) {}

	TexturePtr texture;
};

typedef _STL::multimap<unsigned int, Rva0094CA90Value> AreaMap;

enum
{
	CELL_SHIFT = 5,
	CELL_SIZE = 1 << CELL_SHIFT
};

class BfmeHostEY
{
public:
	void bfmeRefreshEY();

private:
	unsigned int m_maxSize;						///< +0x00
	unsigned int m_format;						///< +0x04
	RectangleMap m_rectangles;					///< +0x08
	RectangleMap::iterator m_current;			///< +0x14
	TexturePtr m_result;						///< +0x18
	bool m_dirty;								///< +0x1C
	bool m_fill;								///< +0x1D
	float m_scaleY;								///< +0x20
	float m_scaleX;								///< +0x24
};

// ?bfmeRefreshEY@BfmeHostEY@@QAEXXZ
void BfmeHostEY::bfmeRefreshEY()
{
	m_dirty = false;
	((BfmeThing930A *)&m_result)->bfmeGo930A();
	m_scaleY = m_scaleX = 1.0f;
	AreaMap byArea;
	for (RectangleMap::iterator it = m_rectangles.begin(); it != m_rectangles.end(); ++it)
	{
		unsigned int area = getHeight(it->first) * getWidth(it->first);
		byArea.insert(_STL::make_pair(area, it->first));
	}
	int side = 1;
	int skyline[64];
	skyline[0] = 0;
	for (AreaMap::reverse_iterator it = byArea.rbegin(); it != byArea.rend(); ++it)
	{
		TexturePtr texture(it->second.texture);
		int width = (unsigned int)(getWidth(texture) + CELL_SIZE - 1) >> CELL_SHIFT;
		int height = (unsigned int)(getHeight(texture) + CELL_SIZE - 1) >> CELL_SHIFT;
		// Find a run of rows that is high enough and still has room for the width.
		for (;;)
		{
			int row;
			for (row = 0; row <= side - height; ++row)
			{
				int j;
				for (j = 0; j < height; ++j)
					if (skyline[row + j] + width > side)
						break;
				if (j == height)
					break;
			}
			if (row > side - height)
			{
				// No room: double the side, or give up at the size limit.
				if ((unsigned int)(side * 2 * CELL_SIZE) > m_maxSize)
					return;
				for (int k = side; k < side * 2; ++k)
					skyline[k] = 0;
				side *= 2;
			}
			else
			{
				int column = 0;
				for (int j = 0; j < height; ++j)
					if (skyline[row + j] > column)
						column = skyline[row + j];
				for (int j = 0; j < height; ++j)
					skyline[row + j] = column + width;
				Rva0094D370Value &rect = m_rectangles[texture];
				rect.left = column << CELL_SHIFT;
				rect.top = row << CELL_SHIFT;
				rect.right = rect.left + getWidth(texture);
				rect.bottom = rect.top + getHeight(texture);
				break;
			}
		}
	}
	((Rva006D6050 *)&m_result)->init(side << CELL_SHIFT, side << CELL_SHIFT, m_format, 0, 1, 0);
	if (!m_result.Is_Initialized())
		return;
	m_scaleY = m_scaleX = 1.0f / (side << CELL_SHIFT);
	W3DRadarResetSurface destination = ((W3DRadarResetTexture *)&m_result)->getSurfaceLevel();
	destination.clear(m_fill);
	for (RectangleMap::iterator it = m_rectangles.begin(); it != m_rectangles.end(); ++it)
	{
		TexturePtr texture(it->first);
		const Rva0094D370Value &packed = it->second;
		RECT rect;
		rect.left = packed.left;
		rect.top = packed.top;
		rect.right = packed.right;
		rect.bottom = packed.bottom;
		W3DRadarResetSurface source = ((W3DRadarResetTexture *)&texture)->getSurfaceLevel();
		D3DXLoadSurfaceFromSurface(destination.m_surface, 0, &rect, source.m_surface, 0, 0, 1, 0);
	}
	D3DXFilterTexture(((TextureBaseClass *)&m_result)->Peek_D3D_Base_Texture(), 0, ~0u, ~0u);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?clear@W3DRadarResetSurface@@QAEX_N@Z=?clear@W3DRadarResetSurface@@QAEXI@Z")
