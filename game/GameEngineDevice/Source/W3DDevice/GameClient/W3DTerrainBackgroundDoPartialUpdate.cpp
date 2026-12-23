// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// Retail 0x0072D210: after the tesselated terrain update this builds a second
// mesh of textured quads for the map's cliff cells, four vertices and six
// indices per cell, with the blend alpha of each corner in the diffuse color.
// The tesselated update is matched in W3DTerrainBackgroundTesselatedUpdate.cpp and
// the layout is the one that unit uses.
#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE
#define BFME_DYNAMIC_IB_UINT_CTOR_ABI
#include "winbase_shim.h"
#include "dx8vertexbuffer.h"
#include "dx8indexbuffer.h"
#include "dx8fvf.h"
#include "aabox.h"

typedef bool Bool;
typedef int Int;
typedef float Real;
typedef unsigned short UnsignedShort;

struct IRegion2D
{
	struct { Int x, y; } lo, hi;
};

// Scoped DX8 lock: retail brackets the refill with this pair.
void W3DRadarResetLock( void );
char bfmeUnlock1179(void);
struct BfmeDX8ScopedLock
{
	BfmeDX8ScopedLock() { W3DRadarResetLock(); }
	~BfmeDX8ScopedLock() { bfmeUnlock1179(); }
};

class TextureClass;

// Retail 0x012F7FE0: BaseHeightMapRenderObjClass *TheTerrainRenderObject
// (W3DDevice/GameClient/BaseHeightMap.h). Only getStaticDiffuse is needed, so
// the class stays opaque and the call is made through a cast at the one use.
class BaseHeightMapRenderObjClass;
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

class BfmeA1087
{
public:
	int getStaticDiffuse( int x, int y );
};

struct BfmeCellVKF;
class BfmeMapVKF
{
public:
	void bfmeGetVKF( int x, int y, BfmeCellVKF *out );
};

class Rva0074BD10Owner
{
public:
	bool rva0074BD10( int x, int y );
};

class Gen_0074B410
{
public:
	bool bfmeBitA( int x, int y ) const;
};

class Rva0074C350Owner
{
public:
	void rva0074C350( int x, int y, unsigned char *const alpha, void *unused );
};

class Rva0074CDD0
{
public:
	bool test( int x, int y );
};

// Zero Hour's TCliffInfo (WorldHeightMap.h): corner UVs, flip, mutant, tile.
struct TCliffInfo
{
	TCliffInfo()
	{
		u0 = 0.0f;
		v0 = 0.0f;
		u1 = 0.0f;
		v1 = 0.0f;
		u2 = 0.0f;
		v2 = 0.0f;
		u3 = 0.0f;
		v3 = 0.0f;
		flip = false;
		mutant = false;
		tileIndex = 0;
	}
	Real u0, v0;									// corner (i, j)
	Real u1, v1;									// corner (i+1, j)
	Real u2, v2;									// corner (i+1, j+1)
	Real u3, v3;									// corner (i, j+1)
	bool flip;
	bool mutant;
	short tileIndex;
};

class WorldHeightMap
{
public:
	virtual void Delete_This( void );

	Int getXExtent( void ) const { return m_width; }
	Int getYExtent( void ) const { return m_height; }
	Int getBorderSizeInline( void ) const { return m_borderSize; }
	UnsignedShort getHeight( Int x, Int y ) const
	{
		Int ndx = m_width * y + x;
		if (ndx < 0 || ndx >= m_dataSize || m_data == 0)
			return 0;
		return m_data[ndx];
	}
	bool isCliffCell( Int x, Int y ) const
	{
		Int ndx = (m_drawOriginY + y) * m_width + m_drawOriginX + x;
		if (ndx >= 0 && ndx < m_dataSize)
			return m_cliffInfoNdxes[ndx] != 0;
		return false;
	}

	Int m_refs;										// +0x04
	Int m_width;									// +0x08
	Int m_height;									// +0x0c
	Int m_borderSize;								// +0x10
	unsigned char m_pad14[0x20 - 0x14];
	Int m_dataSize;									// +0x20
	UnsignedShort *m_data;							// +0x24
	unsigned char m_pad28[0x94 - 0x28];
	Int *m_cliffInfoNdxes;							// +0x94
	unsigned char m_pad98[0x120e0 - 0x98];
	Int m_drawOriginX;								// +0x120e0
	Int m_drawOriginY;								// +0x120e4
};

#define MAP_XY_FACTOR 10.0f
#define MAP_HEIGHT_SCALE (MAP_XY_FACTOR/256.0f)

class W3DTerrainBackground
{
public:
	void doTesselatedUpdate( const IRegion2D &partialRange, WorldHeightMap *htMap, Bool doTextures );
	void doPartialUpdate( const IRegion2D &partialRange, WorldHeightMap *htMap, Bool doTextures, Bool option );

private:
	Int m_cullStatus;								// +0x00
	AABoxClass m_bounds;							// +0x04
	DX8VertexBufferClass *m_vertexTerrain;			// +0x1c
	Int m_vertexTerrainSize;						// +0x20
	DX8IndexBufferClass *m_indexTerrain;			// +0x24
	Int m_indexTerrainSize;							// +0x28
	TextureClass *m_terrainTexture;				// +0x2c
	TextureClass *m_terrainTexture2X;				// +0x30
	Int m_texMultiplier;							// +0x34
	Int m_curNumTerrainVertices;					// +0x38
	Int m_curNumTerrainIndices;						// +0x3c
	Int m_xOrigin;									// +0x40
	Int m_yOrigin;									// +0x44
	Int m_width;									// +0x48
	WorldHeightMap *m_map;							// +0x4c
	Bool m_initialized;								// +0x50
	Bool m_option51;								// +0x51
	Bool m_dirty52;									// +0x52
	unsigned char m_pad53[0x58 - 0x53];
	DX8VertexBufferClass *m_vertexCliff;			// +0x58
	Int m_vertexCliffSize;							// +0x5c
	DX8IndexBufferClass *m_indexCliff;				// +0x60
	Int m_indexCliffSize;							// +0x64
	Int m_curNumCliffVertices;						// +0x68
	Int m_curNumCliffIndices;						// +0x6c
};

void W3DTerrainBackground::doPartialUpdate( const IRegion2D &partialRange, WorldHeightMap *htMap, Bool doTextures, Bool option )
{
	if (m_map == NULL) return;
	m_option51 = option;
	if (htMap) {
		htMap->m_refs++;
		WorldHeightMap *old = m_map;
		if (old && --old->m_refs == 0)
			old->Delete_This();
		m_map = htMap;
	}
	if (!m_initialized) {
		return;
	}
	doTesselatedUpdate(partialRange, htMap, doTextures);

	Int minX = m_xOrigin;
	Int minY = m_yOrigin;
	Int maxX = m_xOrigin + m_width;
	Int maxY = m_yOrigin + m_width;
	Int limitX = m_map->getXExtent()-1;
	Int limitY = m_map->getYExtent()-1;
	if (maxX > limitX) maxX = limitX;
	if (maxY > limitY) maxY = limitY;

	if (partialRange.lo.x > maxX) return;
	if (partialRange.lo.y > maxY) return;
	if (partialRange.hi.x < minX) return;
	if (partialRange.hi.y < minY) return;

	Bool anyCliff = false;
	Int numCliff = 0;
	Int i, j;
	for (j=minY; j<=maxY; j++) {
		for (i=minX; i<=maxX; i++) {
			if (m_map->isCliffCell(i, j)) {
				anyCliff = true;
				numCliff++;
			}
		}
	}
	m_curNumCliffVertices = 0;
	m_curNumCliffIndices = 0;
	if (!anyCliff)
		return;

	BfmeDX8ScopedLock dx8Lock;

	Int requiredVertex = numCliff*4 + 6;
	if (m_vertexCliffSize<requiredVertex || m_vertexCliff==NULL) {
		m_vertexCliffSize = requiredVertex;
		REF_PTR_RELEASE(m_vertexCliff);
		m_vertexCliff=NEW_REF(DX8VertexBufferClass,(DX8_FVF_XYZDUV1,m_vertexCliffSize+4,DX8VertexBufferClass::USAGE_DEFAULT));
	}
	Int requiredIndex = numCliff*6 + 6;
	if (m_indexCliffSize<requiredIndex || m_indexCliff==NULL) {
		m_indexCliffSize = requiredIndex;
		REF_PTR_RELEASE(m_indexCliff);
		m_indexCliff=NEW_REF(DX8IndexBufferClass,((unsigned)(m_indexCliffSize+4),DX8IndexBufferClass::USAGE_DEFAULT));
	}

	DX8VertexBufferClass::WriteLockClass lockVtxBuffer(m_vertexCliff);
	VertexFormatXYZDUV1 *curVb = (VertexFormatXYZDUV1*)lockVtxBuffer.Get_Vertex_Array();
	MinMaxAABoxClass bounds;
	bounds.Init_Empty();
	DX8IndexBufferClass::WriteLockClass lockIdxBuffer(m_indexCliff);
	UnsignedShort *curIb = lockIdxBuffer.Get_Index_Array();
	m_curNumCliffIndices = 0;
	for (j=minY; j<=maxY; j++) {
		for (i=minX; i<=maxX; i++) {
			if (!m_map->isCliffCell(i, j))
				continue;
			TCliffInfo info;
			((BfmeMapVKF *)m_map)->bfmeGetVKF(i, j, (BfmeCellVKF *)&info);
			Int base = m_curNumCliffVertices;
			if (base + 4 >= m_vertexCliffSize)
				return;
			bool flip = false;
			unsigned char alpha[4];
			alpha[0] = 0xff;
			alpha[1] = 0xff;
			alpha[2] = 0xff;
			alpha[3] = 0xff;
			if (((Rva0074BD10Owner *)m_map)->rva0074BD10(i, j)) {
				flip = ((Gen_0074B410 *)m_map)->bfmeBitA(i, j);
				((Rva0074C350Owner *)m_map)->rva0074C350(i, j, alpha, &flip);
			}

			Vector3 pos;
			curVb->diffuse = (alpha[0] << 24) | ((BfmeA1087 *)TheTerrainRenderObject)->getStaticDiffuse(i, j);
			pos.Z = ((float)m_map->getHeight(i, j)*MAP_HEIGHT_SCALE);
			pos.X = i*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			pos.Y = j*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			curVb->u1 = info.u0;
			curVb->v1 = info.v0;
			curVb->x = pos.X;
			curVb->y = pos.Y;
			curVb->z = pos.Z;
			curVb++;
			m_curNumCliffVertices++;

			curVb->diffuse = (alpha[1] << 24) | ((BfmeA1087 *)TheTerrainRenderObject)->getStaticDiffuse(i + 1, j);
			pos.Z = ((float)m_map->getHeight(i + 1, j)*MAP_HEIGHT_SCALE);
			pos.X = (i + 1)*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			pos.Y = j*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			curVb->u1 = info.u1;
			curVb->v1 = info.v1;
			curVb->x = pos.X;
			curVb->y = pos.Y;
			curVb->z = pos.Z;
			curVb++;
			m_curNumCliffVertices++;

			curVb->diffuse = (alpha[3] << 24) | ((BfmeA1087 *)TheTerrainRenderObject)->getStaticDiffuse(i, j + 1);
			pos.Z = ((float)m_map->getHeight(i, j + 1)*MAP_HEIGHT_SCALE);
			pos.X = i*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			pos.Y = (j + 1)*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			curVb->u1 = info.u3;
			curVb->v1 = info.v3;
			curVb->x = pos.X;
			curVb->y = pos.Y;
			curVb->z = pos.Z;
			curVb++;
			m_curNumCliffVertices++;

			curVb->diffuse = (alpha[2] << 24) | ((BfmeA1087 *)TheTerrainRenderObject)->getStaticDiffuse(i + 1, j + 1);
			pos.Z = ((float)m_map->getHeight(i + 1, j + 1)*MAP_HEIGHT_SCALE);
			pos.X = (i + 1)*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			pos.Y = (j + 1)*MAP_XY_FACTOR - m_map->getBorderSizeInline()*MAP_XY_FACTOR;
			curVb->u1 = info.u2;
			curVb->v1 = info.v2;
			curVb->x = pos.X;
			curVb->y = pos.Y;
			curVb->z = pos.Z;
			curVb++;
			m_curNumCliffVertices++;

			if (!((Rva0074CDD0 *)m_map)->test(i, j)) {
				UnsignedShort *ib = curIb;
				*ib++ = base;
				*ib++ = base + 3;
				*ib++ = base + 2;
				*ib++ = base;
				*ib++ = base + 1;
				*ib++ = base + 3;
				curIb = ib;
				m_curNumCliffIndices += 6;
			} else {
				UnsignedShort *ib = curIb;
				*ib++ = base;
				*ib++ = base + 1;
				*ib++ = base + 2;
				*ib++ = base + 1;
				*ib++ = base + 3;
				*ib++ = base + 2;
				curIb = ib;
				m_curNumCliffIndices += 6;
			}
		}
	}
}
