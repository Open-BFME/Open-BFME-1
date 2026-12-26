// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c- /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// ?rva0072B580@W3DTerrainBackground@@IAEXPAGHHHH0AAH@Z
//
// Retail 0x0072B580, 3775 bytes, ret 0x1C: the BFME form of Zero Hour's
// W3DTerrainBackground::fillVBRecursive. It walks the terrain tile as a
// quadtree. A square whose centre is not flagged in the map's bit plane is
// written as one triangle fan around its edge vertices; a flagged one splits
// into quarters. The same pass counts (ib == 0) and fills the index buffer.
// When the second argument is set it is a height record buffer, and every
// triangle is also handed to getTriangleIntersection.
//
// Ported from the BFME 2 donor W3DTerrainBackground.cpp (0x00113DE0). BFME 1
// passes a separate height to advanceLeft and advanceRight.
//
// The helpers below have their own rows. Their bodies are visible here, as in
// the original translation unit: VC7.1 turns the last recursive call into a
// loop only when it can see that no callee keeps the address of a local, and
// it reuses minY across the bit test only when it can see that the test
// writes nothing.
#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

typedef int Int;
typedef unsigned short UnsignedShort;
typedef float Real;
typedef bool Bool;
typedef unsigned char Byte;

struct ICoord2D;

const Real MAP_HEIGHT_SCALE = 0.0390625f;
const Real MAP_XY_FACTOR = 10.0f;

struct Rva00729300Bytes
{
	Byte *m_begin;
	Byte *m_end;

	unsigned size() const { return (unsigned)(m_end - m_begin); }
	Byte operator[]( int index ) const { return m_begin[index]; }
};

class Rva00729300BitPlane
{
public:
	bool test( int x, int y ) const;

	Byte m_opaque00[0x08];
	int m_width;
	int m_height;
	Byte m_opaque10[0x24];
	int m_stride;
	Byte m_opaque38[0x0c];
	Rva00729300Bytes m_bits;
};

class Rva00729370BitPlane
{
public:
	bool test( int x, int y ) const;

	Byte m_opaque00[0x08];
	int m_width;
	int m_height;
	Byte m_opaque10[0x24];
	int m_stride;
	Byte m_opaque38[0x18];
	Rva00729300Bytes m_bits;
};

class Rva00729570Terrain
{
public:
	bool advanceRight( ICoord2D &right, int xOffset, int yOffset, int width, int height );

private:
	Byte m_opaque00[0x40];
	int m_xOrigin;
	int m_yOrigin;
	int m_width;
	Rva00729300BitPlane *m_map;
};

class Rva00729D30Terrain
{
public:
	void checkEdges( int xOffset, int yOffset, int width,
		bool *top, bool *right, bool *bottom, bool *left );
	void rva0072B1C0( int arg0, int arg1, int xOffset, int yOffset, int width,
		bool *flag0, bool *flag1, bool *flag2, bool *flag3, int arg9, int arg10 );
};

class Rva0074CDD0 { public: bool test( int x, int y ); };
class Rva007497A0 { public: void setBit( int x, int y, bool value ); };

class Rva006BE030LookupWord
{
public:
	unsigned short lookup( int offset, int row )
	{
		int index = m_stride * row + offset;
		if( index < 0 || index >= m_limit || m_values == 0 )
			return 0;
		return m_values[index];
	}

protected:
	Byte m_opaque00[0x08];
	int m_stride;
	int m_rows;
	int m_borderSize;
	Byte m_opaque14[0x0c];
	int m_limit;
	unsigned short *m_values;
};

class WorldHeightMap : public Rva006BE030LookupWord
{
public:
	Int getXExtent() { return m_stride; }
	Int getYExtent() { return m_rows; }
	Int getBorderSize() { return m_borderSize; }
	Bool isCellPresent( Int x, Int y ) { return ((Rva00729370BitPlane *)this)->test( x, y ); }
	Bool getFlipState( Int x, Int y ) { return ((Rva0074CDD0 *)this)->test( x, y ); }
};

class W3DTerrainBackground
{
public:
	void getTriangleIntersection( float *records, int xOrigin, int yOrigin, int outerEnd, int innerEnd,
		const Vector3 *first, const Vector3 *second, const Vector3 *third );

protected:
	void rva0072B580( UnsignedShort *ib, Int heights, Int xOffset, Int yOffset, Int width,
		UnsignedShort *ndx, Int &curIndex );
	Bool advanceLeft( ICoord2D &left, int xOffset, int yOffset, int width, int height );
	Bool advanceRight( ICoord2D &right, int xOffset, int yOffset, int width, int height )
	{
		return ((Rva00729570Terrain *)this)->advanceRight( right, xOffset, yOffset, width, height );
	}
	void splitEdges( UnsignedShort *ib, Int heights, Int xOffset, Int yOffset, Int width,
		Bool *done0, Bool *done1, Bool *done2, Bool *done3, UnsignedShort *ndx, Int &curIndex )
	{
		((Rva00729D30Terrain *)this)->rva0072B1C0( (int)ib, heights, xOffset, yOffset, width,
			done0, done1, done2, done3, (int)ndx, (int)&curIndex );
	}

	Byte m_opaque00[0x40];
	Int m_xOrigin;
	Int m_yOrigin;
	Int m_width;
	WorldHeightMap *m_map;
	Byte m_opaque50[0x28];
	Int m_baseDivisor;
};

inline bool Rva00729300BitPlane::test( int x, int y ) const
{
	register const Rva00729300BitPlane *self = this;
	if( x < 0 || y < 0 || y >= self->m_height || x >= self->m_width )
	{
		return false;
	}

	const int index = self->m_stride * y + (x >> 3);
	if( (unsigned)index >= self->m_bits.size() )
	{
		return false;
	}

	int mask = 1;
	mask <<= x & 7;
	Byte value = self->m_bits[index];
	bool result = (value & mask) != 0;
	return result;
}

inline bool Rva00729370BitPlane::test( int x, int y ) const
{
	register const Rva00729370BitPlane *self = this;
	if( x < 0 || y < 0 || y >= self->m_height || x >= self->m_width )
	{
		return false;
	}

	const int index = self->m_stride * y + (x >> 3);
	if( (unsigned)index >= self->m_bits.size() )
	{
		return false;
	}

	int mask = 1;
	mask <<= x & 7;
	Byte value = self->m_bits[index];
	bool result = (value & mask) != 0;
	return result;
}

inline __declspec(noinline) bool Rva00729570Terrain::advanceRight( ICoord2D &right, int xOffset,
	int yOffset, int width, int height )
{
	Rva00729300BitPlane *map = m_map;
	int mapWidth = map->m_width;
	int mapHeight = map->m_height;
	int yOrigin = m_yOrigin;
	int limitX = mapWidth - m_xOrigin;
	int limitY = mapHeight - yOrigin;
	limitX--;
	limitY--;
	while( right.x < width + xOffset && right.x < limitX )
	{
		right.x++;
		if( m_map->test( right.x + m_xOrigin, right.y + m_yOrigin ) )
			return true;
	}
	while( right.y < yOffset + height - 1 && right.y < limitY - 1 )
	{
		right.y++;
		if( m_map->test( right.x + m_xOrigin, right.y + m_yOrigin ) )
			return true;
	}
	return false;
}

inline __declspec(noinline) Bool W3DTerrainBackground::advanceLeft( ICoord2D &left, int xOffset,
	int yOffset, int width, int height )
{
	Rva00729300BitPlane *map = (Rva00729300BitPlane *)m_map;
	int mapHeight = map->m_height;
	int yOrigin = m_yOrigin;
	int mapWidth = map->m_width;
	int xOrigin = m_xOrigin;
	int limitX = mapWidth - xOrigin;
	int limitY = mapHeight - yOrigin;
	limitX--;
	limitY--;
	while( left.y < yOffset + height && left.y < limitY )
	{
		left.y++;
		if( ((Rva00729300BitPlane *)m_map)->test( left.x + m_xOrigin, left.y + m_yOrigin ) )
			return true;
	}
	while( left.x < xOffset + width - 1 && left.x < limitX - 1 )
	{
		left.x++;
		if( ((Rva00729300BitPlane *)m_map)->test( left.x + m_xOrigin, left.y + m_yOrigin ) )
			return true;
	}
	return false;
}

// Keep this visible split identical to Rva0072B1C0TerrainEdgeSplit.cpp.
// All twelve fan calls use the retail thiscall ILT entry at 0x0000FB00,
// which jumps to Rva0072A3D0TerrainEdgeFan.cpp at RVA 0x0072A3D0.
extern void j_0000fb00();
typedef void (Rva00729D30Terrain::*Rva0072A3D0Fn)( int, int, int, int, int, int, int, int );

inline __declspec(noinline) void Rva00729D30Terrain::rva0072B1C0( int arg0, int arg1, int xOffset, int yOffset, int width,
	bool *flag0, bool *flag1, bool *flag2, bool *flag3, int arg9, int arg10 )
{
	union { void (*fn)(); Rva0072A3D0Fn call; } rva0072A3D0 = { j_0000fb00 };
	*flag0 = *flag1 = *flag2 = *flag3 = false;
	bool top, right, bottom, left;
	checkEdges( xOffset, yOffset, width, &top, &right, &bottom, &left );
	int half = width / 2;
	if( right )
	{
		if( top )
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, half, width, arg9, arg10 );
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset + half, width, half, arg9, arg10 );
			*flag3 = true;
		}
		else if( bottom )
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset + half, width, half, arg9, arg10 );
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset + half, yOffset, half, width, arg9, arg10 );
			*flag2 = true;
		}
		else
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset + half, width, half, arg9, arg10 );
			*flag3 = true;
			*flag2 = true;
		}
	}
	else if( left )
	{
		if( top )
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, half, width, arg9, arg10 );
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, width, half, arg9, arg10 );
			*flag1 = true;
		}
		else if( bottom )
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, width, half, arg9, arg10 );
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset + half, yOffset, half, width, arg9, arg10 );
			*flag0 = true;
		}
		else
		{
			(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, width, half, arg9, arg10 );
			*flag1 = true;
			*flag0 = true;
		}
	}
	else if( top )
	{
		*flag3 = true;
		*flag1 = true;
		(this->*rva0072A3D0.call)( arg0, arg1, xOffset, yOffset, half, width, arg9, arg10 );
	}
	else if( bottom )
	{
		*flag2 = true;
		*flag0 = true;
		(this->*rva0072A3D0.call)( arg0, arg1, xOffset + half, yOffset, half, width, arg9, arg10 );
	}
	else
	{
		*flag3 = true;
		*flag2 = true;
		*flag1 = true;
		*flag0 = true;
	}
}

void W3DTerrainBackground::rva0072B580(UnsignedShort *ib, Int heights, Int xOffset, Int yOffset,
	Int width, UnsignedShort *ndx, Int &curIndex)
{
	Int limitX = m_map->getXExtent() - 1;
	Int limitY = m_map->getYExtent() - 1;
	Bool match = true;
	Int minX = m_xOrigin + xOffset;
	Int minY = m_yOrigin + yOffset;
	Int maxX = xOffset + width;
	if (maxX + m_xOrigin > limitX)
		maxX = limitX - m_xOrigin;
	Int maxY = yOffset + width;
	if (maxY + m_yOrigin > limitY)
		maxY = limitY - m_yOrigin;
	Int bottomLeftNdx = ndx[(m_width + 1) * yOffset + xOffset];
	Int topRightNdx = ndx[(m_width + 1) * maxY + maxX];
	if (width > 1) {
		match = !((const Rva00729300BitPlane *)m_map)->test(xOffset + m_xOrigin + width / 2, yOffset + m_yOrigin + width / 2);
	}
	if (match) {
		if (m_xOrigin + xOffset >= limitX || m_yOrigin + yOffset >= limitY)
			return;
	}
	if (width == m_baseDivisor) {
		match = true;
		if (!m_map->isCellPresent(minX, minY))
			return;
		Bool flip = m_map->getFlipState(minX, minY);
		((Rva007497A0 *)m_map)->setBit( minX, minY, flip );
		if (!flip) {
			Int bottomRightNdx = ndx[(m_width + 1) * yOffset + maxX];
			Int topLeftNdx = ndx[(m_width + 1) * maxY + xOffset];
			if (ib)
				ib[curIndex] = bottomLeftNdx;
			curIndex++;
			if (ib)
				ib[curIndex] = topRightNdx;
			curIndex++;
			if (ib)
				ib[curIndex] = topLeftNdx;
			curIndex++;
			if (ib)
				ib[curIndex] = bottomLeftNdx;
			curIndex++;
			if (ib)
				ib[curIndex] = bottomRightNdx;
			curIndex++;
			if (ib)
				ib[curIndex] = topRightNdx;
			curIndex++;
			if (heights) {
				Vector3 v1, v2, v3;
				v1.X = minX * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v1.Y = minY * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v1.Z = (Real)(m_map->lookup(minX, minY) * MAP_HEIGHT_SCALE);
				v2.X = (minX + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v2.Y = (minY + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v2.Z = (Real)(m_map->lookup(minX + width, minY + width) * MAP_HEIGHT_SCALE);
				v3.X = minX * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v3.Y = (minY + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v3.Z = (Real)(m_map->lookup(minX, minY + width) * MAP_HEIGHT_SCALE);
				getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
				v2.X = (minX + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v2.Y = minY * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v2.Z = (Real)(m_map->lookup(minX + width, minY) * MAP_HEIGHT_SCALE);
				v3.X = (minX + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v3.Y = (minY + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
				v3.Z = (Real)(m_map->lookup(minX + width, minY + width) * MAP_HEIGHT_SCALE);
				getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
			}
			return;
		}
	}
	if (match) {
		if (!m_map->isCellPresent(minX, minY))
			return;
		ICoord2D left;
		left.x = xOffset;
		left.y = yOffset;
		ICoord2D right;
		right.x = xOffset;
		right.y = yOffset;
		advanceLeft(left, xOffset, yOffset, width, width);
		advanceRight(right, xOffset, yOffset, width, width);

		if (ib)
			ib[curIndex] = bottomLeftNdx;
		curIndex++;
		UnsignedShort prevNdxRight = ndx[(m_width + 1) * right.y + right.x];
		if (ib)
			ib[curIndex] = prevNdxRight;
		curIndex++;
		UnsignedShort prevNdxLeft = ndx[(m_width + 1) * left.y + left.x];
		if (ib)
			ib[curIndex] = prevNdxLeft;
		curIndex++;
		if (heights) {
			Vector3 v1, v2, v3;
			v1.X = minX * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v1.Y = minY * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v1.Z = (Real)(m_map->lookup(minX, minY) * MAP_HEIGHT_SCALE);
			v2.X = (m_xOrigin + right.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v2.Y = (m_yOrigin + right.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v2.Z = (Real)(m_map->lookup(m_xOrigin + right.x, m_yOrigin + right.y) * MAP_HEIGHT_SCALE);
			v3.X = (m_xOrigin + left.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v3.Y = (m_yOrigin + left.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v3.Z = (Real)(m_map->lookup(m_xOrigin + left.x, m_yOrigin + left.y) * MAP_HEIGHT_SCALE);
			getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
		}
		Bool didLeft = true;
		Bool didRight = true;
		while (didLeft || didRight) {
			ICoord2D prevLeft = left;
			didLeft = advanceLeft(left, xOffset, yOffset, width, width);
			if (didLeft) {
				if (ib)
					ib[curIndex] = prevNdxLeft;
				curIndex++;
				if (ib)
					ib[curIndex] = prevNdxRight;
				curIndex++;
				prevNdxLeft = ndx[(m_width + 1) * left.y + left.x];
				if (ib)
					ib[curIndex] = prevNdxLeft;
				curIndex++;
				if (heights) {
					Vector3 v1, v2, v3;
					v1.X = (m_xOrigin + prevLeft.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v1.Y = (m_yOrigin + prevLeft.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v1.Z = (Real)(m_map->lookup(m_xOrigin + prevLeft.x, m_yOrigin + prevLeft.y) * MAP_HEIGHT_SCALE);
					v2.X = (m_xOrigin + right.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v2.Y = (m_yOrigin + right.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v2.Z = (Real)(m_map->lookup(m_xOrigin + right.x, m_yOrigin + right.y) * MAP_HEIGHT_SCALE);
					v3.X = (m_xOrigin + left.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v3.Y = (m_yOrigin + left.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v3.Z = (Real)(m_map->lookup(m_xOrigin + left.x, m_yOrigin + left.y) * MAP_HEIGHT_SCALE);
					getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
				}
			}
			ICoord2D prevRight = right;
			didRight = advanceRight(right, xOffset, yOffset, width, width);
			if (didRight) {
				if (ib)
					ib[curIndex] = prevNdxLeft;
				curIndex++;
				if (ib)
					ib[curIndex] = prevNdxRight;
				curIndex++;
				prevNdxRight = ndx[(m_width + 1) * right.y + right.x];
				if (ib)
					ib[curIndex] = prevNdxRight;
				curIndex++;
				if (heights) {
					Vector3 v1, v2, v3;
					v1.X = (m_xOrigin + left.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v1.Y = (m_yOrigin + left.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v1.Z = (Real)(m_map->lookup(m_xOrigin + left.x, m_yOrigin + left.y) * MAP_HEIGHT_SCALE);
					v2.X = (m_xOrigin + prevRight.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v2.Y = (m_yOrigin + prevRight.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v2.Z = (Real)(m_map->lookup(m_xOrigin + prevRight.x, m_yOrigin + prevRight.y) * MAP_HEIGHT_SCALE);
					v3.X = (m_xOrigin + right.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v3.Y = (m_yOrigin + right.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
					v3.Z = (Real)(m_map->lookup(m_xOrigin + right.x, m_yOrigin + right.y) * MAP_HEIGHT_SCALE);
					getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
				}
			}
		}
		if (ib)
			ib[curIndex] = prevNdxLeft;
		curIndex++;
		if (ib)
			ib[curIndex] = prevNdxRight;
		curIndex++;
		if (ib)
			ib[curIndex] = topRightNdx;
		curIndex++;
		if (heights) {
			Vector3 v1, v2, v3;
			v1.X = (m_xOrigin + left.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v1.Y = (m_yOrigin + left.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v1.Z = (Real)(m_map->lookup(m_xOrigin + left.x, m_yOrigin + left.y) * MAP_HEIGHT_SCALE);
			v2.X = (m_xOrigin + right.x) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v2.Y = (m_yOrigin + right.y) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v2.Z = (Real)(m_map->lookup(m_xOrigin + right.x, m_yOrigin + right.y) * MAP_HEIGHT_SCALE);
			v3.X = (minX + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v3.Y = (minY + width) * MAP_XY_FACTOR - m_map->getBorderSize() * MAP_XY_FACTOR;
			v3.Z = (Real)(m_map->lookup(minX + width, minY + width) * MAP_HEIGHT_SCALE);
			getTriangleIntersection((float *)heights, xOffset, yOffset, width, width, &v1, &v2, &v3);
		}
		return;
	}
	Int halfWidth = width / 2;
	Bool done0, done1, done2, done3;
	splitEdges(ib, heights, xOffset, yOffset, width, &done0, &done1, &done2, &done3, ndx, curIndex);
	if (done2)
		rva0072B580(ib, heights, xOffset, yOffset, halfWidth, ndx, curIndex);
	if (done0)
		rva0072B580(ib, heights, xOffset, yOffset + halfWidth, halfWidth, ndx, curIndex);
	if (done3)
		rva0072B580(ib, heights, xOffset + halfWidth, yOffset, halfWidth, ndx, curIndex);
	if (done1)
		rva0072B580(ib, heights, xOffset + halfWidth, yOffset + halfWidth, halfWidth, ndx, curIndex);
}
