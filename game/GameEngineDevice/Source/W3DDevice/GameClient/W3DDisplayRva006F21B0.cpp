// ?rva006F21B0@W3DDisplay@@UAEXPBVImage@@MMMMHH@Z
//
// W3DDisplay virtual at retail 0x006F21B0, 1285 bytes plus alignment and a
// six-entry switch table. It draws an image into a rectangle, clipped to the
// display's clip region: Zero Hour W3DDisplay::drawImage with float coordinates
// and a render mode that is set before the draw and put back to 2 after it. The
// historical name is not proved, so the method keeps its RVA token.
//
// The clipping code and the two rotated triangles are Zero Hour's; the mode
// switch follows the Open BFME 2 twin W3DDisplay::Rva0004776F
// (Render2DClassAddTri.cpp). Layouts and callees are BFME 1's own.
//
// Two things the bytes depend on:
//  - Render2DClass::Add_Tri needs a visible body, or the compiler cannot reuse
//    the six Vector2 temporaries of the first call for the second. The copy here
//    is the row at 0x006EB070 (Render2DClassAddTri.cpp).
//  - The texture handle is assigned with its own operator=, and the flag word is
//    then computed from the stored member, as in W3DDisplayRva006ECFE0.cpp.
//
// The private helper 0x006F18F0 is TU-local, as in RadialImage006F1AC0Draw.cpp:
// it has a compiler-private register and cleanup convention that a separate
// declaration cannot reproduce.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug

// stlport
#define __PLACEMENT_VEC_NEW_INLINE
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>
#include "ascii_string.h"
#include <stdlib.h>

typedef unsigned long UnsignedInt;


#include "rect.h"
#include "texture.h"

class ShroudFilter { public: unsigned char pad[0x0c]; int field0c; int field10; };
class ShroudTexture { public: ShroudFilter *getFilter(); };
class Gen_0090E810 { public: void bfmeSetFlag(unsigned char); };
class BFMEWaterTrackTextureHandle
{
public:
 TextureClass *texture;
 BFMEWaterTrackTextureHandle(const BFMEWaterTrackTextureHandle &o):texture(o.texture){if(texture)texture->Add_Ref();}
 BFMEWaterTrackTextureHandle &operator=(const BFMEWaterTrackTextureHandle &o)
 {
  if(o.texture)o.texture->Add_Ref();
  if(texture)texture->Release_Ref();
  texture=o.texture;
  return *this;
 }
 ~BFMEWaterTrackTextureHandle(){if(texture)texture->Release_Ref();}
 ShroudFilter *getFilter(){return ((ShroudTexture*)this)->getFilter();}
 void setFlag(unsigned char value){((Gen_0090E810*)this)->bfmeSetFlag(value);}
};
extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char*,int,int);
struct Rva001408C0Target;
class AssetList
{
 _STL::set<Rva001408C0Target*> prototypes;
 volatile unsigned int field0c;
 volatile bool changed;
public:
 AssetList();
 AssetList &operator<<(const AsciiString &);
};
// Retail 0x00143B20, called through ILT 0x0002FB80. Pick-any copy; the volatile
// members keep the retail order of the two stores.
inline __declspec(noinline) AssetList::AssetList()
{
 field0c = 0;
 changed = true;
}
extern void Rva009EBAC0(int);
struct Rect006F21B0 { struct Coord { float x,y; }; Coord lo,hi; };
class Image
{
 unsigned char pad00[0x14];
public:
 Rect006F21B0 m_UVCoords;
 const Rect006F21B0 *getUV()const{return &m_UVCoords;}
 unsigned char pad24[8];
 BFMEWaterTrackTextureHandle *m_rawTextureData;
 UnsignedInt m_status;
 UnsignedInt getStatus() const {return m_status;}
 AsciiString getFilename()const;
};
class Rva009EB960;
extern Rva009EB960 *Rva0134FAA0;
static BFMEWaterTrackTextureHandle texture006F18F0(const Image *image)
{
 if(image->getStatus() & 2)
 {
  BFMEWaterTrackTextureHandle texture(*image->m_rawTextureData);
  texture.getFilter()->field10=1;
  texture.getFilter()->field0c=1;
  return texture;
 }
 else
 {
  if(Rva0134FAA0)
  {
   AssetList assets;
   assets << image->getFilename();
   Rva009EBAC0((int)&assets);
  }
  BFMEWaterTrackTextureHandle texture(BFMEGetWaterTrackTexture((char*)image->getFilename().str(),1,0));
  texture.getFilter()->field10=1;
  texture.getFilter()->field0c=1;
  texture.setFlag(1);
  return texture;
 }
}

struct BfmeRenderVertex
{
	float x;
	float y;
	float z;
	unsigned char m_unmodelled_0C[0x0C];
	UnsignedInt color;
	float u;
	float v;
	unsigned char m_unmodelled_24[0x08];
};

typedef UnsignedInt(__cdecl *BfmeColorConverter)(UnsignedInt color);

extern "C" float __identifier("?rva01346DD8@@3IA");
#define g_bfmeStencilDepthRef __identifier("?rva01346DD8@@3IA")
#define g_BfmeRender2DZ g_bfmeStencilDepthRef

// retail 0x012D7198: the one definition of this storage is the static member
// `Rva00782E10::s_value`, whose address `Rva00782E10::store` writes
// (game/GameEngine/Source/Common/TinyGlobalStores.cpp).  That file has no
// header, so its class definition is repeated here verbatim.  Retail keeps a
// function pointer in the slot the setter writes as an int, so the call is made
// through the address of the member rather than through a pointer variable.
class Rva00782E10
{
public:
	static void store( int value );
	static int s_value;
};

// Retail calls the pointer stored in the slot, so the call goes through the
// memory at the member's address rather than through a register copy of it.

class Render2DClass
{
private:
	int m_mode;
	float m_coordinateScaleX;
	float m_coordinateScaleY;
	float m_biasedCoordinateOffsetX;
	float m_biasedCoordinateOffsetY;
	unsigned char m_unmodelled_14[0x38];
	BFMEWaterTrackTextureHandle m_texture;
	int m_textureFlags;
	unsigned char m_texturingEnabled;

	BfmeRenderVertex *allocateGeometry006e(
		unsigned int vertexCount,
		unsigned int indexCount,
		UnsignedInt **indices,
		UnsignedInt *baseVertexPair);

	void convertPosition006e(BfmeRenderVertex &vertex, const Vector2 &v)
	{
		vertex.x = v.X * m_coordinateScaleX + m_biasedCoordinateOffsetX;
		vertex.y = v.Y * m_coordinateScaleY + m_biasedCoordinateOffsetY;
	}

public:
	void setMode(int mode) { m_mode = mode; }
	void enableTexturing() { m_texturingEnabled = 1; }

	void setTexture(const BFMEWaterTrackTextureHandle &handle)
	{
		if (handle.texture == m_texture.texture)
			return;
		m_texture = handle;
		m_textureFlags = m_texture.texture ? -1 : 0;
	}

	void Add_Tri(const Vector2 &v0, const Vector2 &v1, const Vector2 &v2,
		const Vector2 &uv0, const Vector2 &uv1, const Vector2 &uv2,
		UnsignedInt color);

	void Add_Quad(const RectClass &screen, const RectClass &uv,
		UnsignedInt color0, UnsignedInt color1,
		UnsignedInt color2, UnsignedInt color3);
};

// Render2DClass::Add_Tri, retail 0x006EB070; see the note at the top.
__declspec(noinline) inline void Render2DClass::Add_Tri(const Vector2 &v0, const Vector2 &v1, const Vector2 &v2,
	const Vector2 &uv0, const Vector2 &uv1, const Vector2 &uv2,
	UnsignedInt color)
{
	UnsignedInt baseVertexPair;
	UnsignedInt *indices;
	BfmeRenderVertex *vertices = allocateGeometry006e(
		3, 3, &indices, &baseVertexPair);

	convertPosition006e(vertices[0], v0);
	vertices[0].z = g_BfmeRender2DZ;
	convertPosition006e(vertices[1], v1);
	vertices[1].z = g_BfmeRender2DZ;
	convertPosition006e(vertices[2], v2);
	vertices[2].z = g_BfmeRender2DZ;

	vertices[0].u = uv0.X;
	vertices[0].v = uv0.Y;
	vertices[1].u = uv1.X;
	vertices[1].v = uv1.Y;
	vertices[2].u = uv2.X;
	vertices[2].v = uv2.Y;

	UnsignedInt convertedColor = (*(BfmeColorConverter *)&Rva00782E10::s_value)(color);
	vertices[2].color = convertedColor;
	vertices[1].color = convertedColor;
	vertices[0].color = convertedColor;

	reinterpret_cast<unsigned short *>(indices)[0] = (unsigned short)baseVertexPair;
	reinterpret_cast<unsigned short *>(indices)[1] = (unsigned short)baseVertexPair + 1;
	reinterpret_cast<unsigned short *>(indices)[2] = (unsigned short)baseVertexPair + 2;
}

class W3DDisplay
{
private:
	unsigned char m_unmodelled_04[0x160];
	Render2DClass *m_render2D;
	int m_clipLeft;
	int m_clipTop;
	int m_clipRight;
	int m_clipBottom;
	unsigned char m_isClippedEnabled;

public:
	virtual void rva006F21B0(const Image *image, float startX, float startY,
		float endX, float endY, int color, int mode);
};

void W3DDisplay::rva006F21B0(const Image *image, float startX, float startY,
	float endX, float endY, int color, int mode)
{
	if (image == 0)
		return;

	const Rect006F21B0 *imageUV=image->getUV();
	m_render2D->enableTexturing();
	switch (mode)
	{
		case 1: m_render2D->setMode(3); break;
		case 3: m_render2D->setMode(1); break;
		case 0: m_render2D->setMode(0); break;
		case 4: m_render2D->setMode(4); break;
		case 5: m_render2D->setMode(6); break;
		default: break;
	}

	m_render2D->setTexture(texture006F18F0(image));

	RectClass screen(startX, startY, endX, endY);
	RectClass uv(imageUV->lo.x, imageUV->lo.y,
		imageUV->hi.x, imageUV->hi.y);

	if (m_isClippedEnabled)
	{	// need to clip this quad to clip rectangle

		//
		//	Check for completely clipped
		//
		if (	endX <= m_clipLeft ||
				endY <= m_clipTop)
		{
			return;	//nothing to render
		} else {
			RectClass clipped_rect;
			RectClass clipped_uv;

			if( (image->getStatus() & 1) )
			{
				//
				//	Clip the polygons to the specified area
				//

				clipped_rect.Left		= __max (screen.Left, m_clipLeft);
				clipped_rect.Right	= __min (screen.Right, m_clipRight);
				clipped_rect.Top		= __max (screen.Top, m_clipTop);
				clipped_rect.Bottom	= __min (screen.Bottom, m_clipBottom);

				//
				//	Clip the texture to the specified area
				//

				float percent				= ((clipped_rect.Left - screen.Left) / screen.Width ());
				clipped_uv.Top		= uv.Top + (uv.Height () * percent);

				percent						= ((clipped_rect.Right - screen.Left) / screen.Width ());
				clipped_uv.Bottom	= uv.Top + (uv.Height () * percent);

				percent						= ((clipped_rect.Top - screen.Top) / screen.Height ());
				clipped_uv.Right	= uv.Right - (uv.Width () * percent);

				percent						= ((clipped_rect.Bottom - screen.Top) / screen.Height ());
				clipped_uv.Left		= uv.Right - (uv.Width () * percent);
			}
			else
			{
				//
				//	Clip the polygons to the specified area
				//

				clipped_rect.Left		= __max (screen.Left, m_clipLeft);
				clipped_rect.Right	= __min (screen.Right, m_clipRight);
				clipped_rect.Top		= __max (screen.Top, m_clipTop);
				clipped_rect.Bottom	= __min (screen.Bottom, m_clipBottom);

				//
				//	Clip the texture to the specified area
				//

				float percent				= ((clipped_rect.Left - screen.Left) / screen.Width ());
				clipped_uv.Left		= uv.Left + (uv.Width () * percent);

				percent						= ((clipped_rect.Right - screen.Left) / screen.Width ());
				clipped_uv.Right	= uv.Left + (uv.Width () * percent);

				percent						= ((clipped_rect.Top - screen.Top) / screen.Height ());
				clipped_uv.Top		= uv.Top + (uv.Height () * percent);

				percent						= ((clipped_rect.Bottom - screen.Top) / screen.Height ());
				clipped_uv.Bottom	= uv.Top + (uv.Height () * percent);
			}

			//
			//	Use the clipped rectangles to render
			//
			screen = clipped_rect;
			uv		= clipped_uv;
		}
	}

	if (image->getStatus() & 1) {
		m_render2D->Add_Tri(
			Vector2(screen.Left, screen.Top),
			Vector2(screen.Left, screen.Bottom),
			Vector2(screen.Right, screen.Top),
			Vector2(uv.Right, uv.Top),
			Vector2(uv.Left, uv.Top),
			Vector2(uv.Right, uv.Bottom), color);
		m_render2D->Add_Tri(
			Vector2(screen.Right, screen.Bottom),
			Vector2(screen.Right, screen.Top),
			Vector2(screen.Left, screen.Bottom),
			Vector2(uv.Left, uv.Bottom),
			Vector2(uv.Right, uv.Bottom),
			Vector2(uv.Left, uv.Top), color);
	} else {
		m_render2D->Add_Quad(screen, uv, color, color, color, color);
	}

	if (mode != 2)
		m_render2D->setMode(2);
}
