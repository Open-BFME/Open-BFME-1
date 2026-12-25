// ?setInMeshRecursive@W3DTerrainBackground@@IAEXHHH@Z
// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x00729700, 792 bytes. Zero Hour's W3DTerrainBackground::setFlipRecursive,
// named setInMeshRecursive in retail's thunk table,
// with BFME's additions: a tile is only merged when it has no cliff texture and
// the same cliff state throughout, and only corners that line up with the
// neighbouring tile edge are marked. The last of the four quarter calls is a
// loop back to the top. Rva00729370BitPlane::test (0x00729370) and isEdgeAligned
// (0x007288B0) are matched in their own files; their bodies are visible here
// because retail's register use depends on what they leave untouched.
typedef int Int; typedef bool Bool; typedef float Real; typedef unsigned short UnsignedShort;
struct Bytes { unsigned char *m_begin; unsigned char *m_end; unsigned size() const { return (unsigned)(m_end-m_begin); } unsigned char operator[](int i) const { return m_begin[i]; } };
class Rva00729370BitPlane
{
public:
	bool test( int x, int y ) const;
	__forceinline bool testInline( int x, int y ) const
	{
		register const Rva00729370BitPlane *self = this;
		if( x < 0 || y < 0 || y >= self->m_height || x >= self->m_width ) return false;
		const int index = self->m_stride * y + (x >> 3);
		if( (unsigned)index >= self->m_bits.size() ) return false;
		int mask = 1;
		mask <<= x & 7;
		unsigned char value = self->m_bits[index];
		bool result = (value & mask) != 0;
		return result;
	}
	char m_p0[8]; int m_width; int m_height; char m_p1[0x24]; int m_stride; char m_p2[0x18]; Bytes m_bits;
};

inline __declspec(noinline) bool Rva00729370BitPlane::test( int x, int y ) const { return testInline(x, y); }
class BfmeMaskAX { public: void bfmeMarkAX( int x, int y, unsigned char value ); };
class WorldHeightMap
{
public:
	Int getXExtent() { return m_width; }
	Int getYExtent() { return m_height; }
	UnsignedShort getHeight(Int xIndex, Int yIndex)
	{
		Int ndx = (yIndex*m_width)+xIndex;
		if (ndx<0 || ndx>=m_dataSize || !m_data) return 0; return m_data[ndx];
	}
	Bool isCliffMappedTexture(Int xIndex, Int yIndex)
	{
		Int ndx = (yIndex + m_drawOriginY)*m_width + m_drawOriginX + xIndex;
		if (ndx<0 || ndx>=m_dataSize) return false; return m_cliff[ndx] != 0;
	}
	Bool getCliffState(Int x, Int y) { return ((Rva00729370BitPlane *)this)->test(x, y); }
	Bool getCliffInline(Int x, Int y) { return ((Rva00729370BitPlane *)this)->testInline(x, y); }
	void setTessellationState(Int x, Int y, Bool value) { ((BfmeMaskAX *)this)->bfmeMarkAX(x, y, value); }
	Int pad00[2];
	Int m_width; Int m_height; Int m_borderSize; Int pad14[3];
	Int m_dataSize; UnsignedShort *m_data; char pad28[0x94-0x28];
	Int *m_cliff; char pad98[0x120e0-0x98]; Int m_drawOriginX; Int m_drawOriginY;
};
class W3DTerrainBackground
{
public: Bool isEdgeAligned(int x, int y, int requested);
protected:
	void setInMeshRecursive(Int xOffset, Int yOffset, Int width);
	char pad00[0x40]; Int m_xOrigin; Int m_yOrigin; Int m_width; WorldHeightMap *m_map;
	char pad50[0x28]; int m_78; char pad7c[0x1c]; int m_98; int m_9c; int m_a0; int m_a4; int m_a8; int m_ac; int m_b0; int m_b4; int m_b8;
};
inline __declspec(noinline) Bool W3DTerrainBackground::isEdgeAligned(int x, int y, int requested)
{
	int yValue = y;
	WorldHeightMap *map = m_map;
	int limitY = map->m_height - 1;
	if (yValue != 0)
		goto afterMapRightEdge;
	{
		int limitX = map->m_width - 1;
		if (m_xOrigin + x == limitX)
			goto resultTrue;
	}

afterMapRightEdge:
	if (x != 0)
		goto afterMapBottomEdge;
	if (m_yOrigin + yValue == limitY)
		goto resultTrue;
	if (yValue == 0)
		goto resultTrue;

afterMapBottomEdge:
	{
		int width = m_width;
		if (x == width)
		{
			if (yValue == width)
				goto resultTrue;
		}
		if (x == 0)
		{
			if (yValue == width)
				goto resultTrue;
		}
		if (x == width)
		{
			if (yValue == 0)
				goto resultTrue;
		}
	}

	int divisor;
	if (x == 0)
	{
		int feature = m_98;
		if (feature == 0)
		{
			divisor = m_78;
			goto divideY;
		}
		int enabled = m_b8;
		if (enabled != 0)
		{
			divisor = m_9c;
			goto divideY;
		}
		divisor = feature;
		goto divideY;
	}
	if (yValue == 0)
	{
		int feature = m_b0;
		if (feature == 0)
		{
			divisor = m_78;
			goto divideX;
		}
		int enabled = m_b8;
		if (enabled != 0)
		{
			divisor = m_b4;
			goto divideX;
		}
		divisor = feature;
		goto divideX;
	}
	if (x == m_width)
	{
		int feature = m_a8;
		if (feature == 0)
		{
			divisor = m_78;
			goto divideY;
		}
		int enabled = m_b8;
		if (enabled != 0)
		{
			divisor = m_ac;
			goto divideY;
		}
		divisor = feature;
		goto divideY;
	}
	if (yValue == m_width)
	{
		int feature = m_a0;
		if (feature == 0)
		{
			divisor = m_78;
			goto divideX;
		}
		int enabled = m_b8;
		if (enabled != 0)
		{
			divisor = m_a4;
			goto divideX;
		}
		divisor = feature;
		goto divideX;
	}
	goto resultTrue;

divideY:
	if (requested >= divisor)
		goto resultTrue;
	if (yValue % divisor == 0)
		goto resultTrue;
	return 0;

divideX:
	if (requested >= divisor)
		goto resultTrue;
	if (x % divisor == 0)
		goto resultTrue;
	return 0;

resultTrue:
	return 1;
}

void W3DTerrainBackground::setInMeshRecursive(Int xOffset, Int yOffset, Int width)
{
	Int limitX = m_map->getXExtent() - 1;
	Int limitY = m_map->getYExtent() - 1;
	Bool match = true;
	Int minX = m_xOrigin + xOffset;
	Int minY = m_yOrigin + yOffset;
	Int cornerHeight = m_map->getHeight(minX, minY);
	Bool cornerCliff = m_map->getCliffState(minX, minY);
	WorldHeightMap *map = m_map;

	// Emits no code; the extra use keeps the owner in EBX as in retail.
	Int unused;
	if (this)
		unused = 1;
	else
		unused = 1;

	Int i, j;
	for (i = 0; i <= width; i += m_78) {
		for (j = 0; j <= width; j += m_78) {
			Int k = minX + i;
			k = k < limitX ? k : limitX;
			Int l = minY + j;
			l = l < limitY ? l : limitY;
			if (cornerHeight != map->getHeight(k, l) || m_map->isCliffMappedTexture(k, l)
				|| (i < width && j < width && m_map->getCliffInline(k, l) != cornerCliff)) {
				match = false;
				break;
			}
		}
	}
	if (width == m_78)
		match = true;
	if (match) {
		Int maxX = minX + width;
		maxX = maxX < limitX ? maxX : limitX;
		Int maxY = minY + width;
		maxY = maxY < limitY ? maxY : limitY;
		Bool c01 = isEdgeAligned(minX - m_xOrigin, maxY - m_yOrigin, width);
		Bool c11 = isEdgeAligned(maxX - m_xOrigin, maxY - m_yOrigin, width);
		Bool c10 = isEdgeAligned(maxX - m_xOrigin, minY - m_yOrigin, width);
		Bool c00 = isEdgeAligned(minX - m_xOrigin, minY - m_yOrigin, width);
		if (c00) m_map->setTessellationState(minX, minY, true);
		if (c10) m_map->setTessellationState(maxX, minY, true);
		if (c11) m_map->setTessellationState(maxX, maxY, true);
		if (c01) m_map->setTessellationState(minX, maxY, true);
		return;
	}
	Int halfWidth = width / 2;
	setInMeshRecursive(xOffset, yOffset, halfWidth);
	setInMeshRecursive(xOffset, yOffset + halfWidth, halfWidth);
	setInMeshRecursive(xOffset + halfWidth, yOffset, halfWidth);
	setInMeshRecursive(xOffset + halfWidth, yOffset + halfWidth, halfWidth);
}
