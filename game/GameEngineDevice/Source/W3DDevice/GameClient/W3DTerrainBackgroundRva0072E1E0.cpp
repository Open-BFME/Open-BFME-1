// cl: /DNDEBUG /MD /EHsc
// stlport
// Retail 0x0072E1E0, W3DTerrainBackground, RET12. Blends the vertex
// heights of a terrain tile between the current and the next level of detail.
// A call with param 0 first rebuilds the height table and reports the largest
// height difference. The field offsets are the constructor's (0x00729AE0). The
// BFME 2 twin is calcBlendHeight; retail's thunk table contradicts that name
// with this signature, so the method keeps an address-derived name.
#include <string.h>
#include <math.h>
#define _STLP_NO_EXCEPTIONS 1
#include <vector>

typedef bool Bool;
typedef int Int;
typedef float Real;
typedef unsigned short UnsignedShort;

#define MAP_XY_FACTOR 10.0f
#define MAP_HEIGHT_SCALE (MAP_XY_FACTOR/256.0f)

class Gen_007498B0
{
public:
	void bfmeClearBits( void );
};

class WorldHeightMap
{
public:
	virtual void Delete_This( void );

	Int getXExtent( void ) const { return m_width; }
	Int getYExtent( void ) const { return m_height; }
	UnsignedShort getHeight( Int x, Int y ) const
	{
		Int ndx = m_width * y + x;
		if (ndx < 0 || ndx >= m_dataSize || m_data == 0)
			return 0;
		return m_data[ndx];
	}

	Int m_refs;										// +0x04
	Int m_width;									// +0x08
	Int m_height;									// +0x0c
	Int m_borderSize;								// +0x10
	unsigned char m_pad14[0x20 - 0x14];
	Int m_dataSize;									// +0x20
	UnsignedShort *m_data;							// +0x24
	unsigned char m_pad28[0x34 - 0x28];
	Int m_flipStride;								// +0x34
	unsigned char m_pad38[0x44 - 0x38];
	_STL::vector<unsigned char> m_flipBits;		// +0x44
};

static inline void clearFlipStates( WorldHeightMap *map )
{
	reinterpret_cast<Gen_007498B0 *>(map)->bfmeClearBits();
}

// Both terrain loops inline the bounds check and read the vector at +0x44.
// Keep this layout-specific access local to the loop's translation unit.
static inline bool getFlipState( const WorldHeightMap *map, Int x, Int y )
{
	if (x < 0 || y < 0 || y >= map->m_height || x >= map->m_width)
		return false;
	unsigned ndx = map->m_flipStride * y + (x >> 3);
	if (ndx >= map->m_flipBits.size())
		return false;
	return (map->m_flipBits[ndx] & (1 << (x & 7))) != 0;
}

// Heights of one grid vertex: this level, the next level and the blend.
struct Rva0072E1E0Heights
{
	Real m_current;
	Real m_next;
	Real m_blended;
};

class W3DTerrainBackground
{
public:
	void rva0072E1E0( Real param, Int mode, Real *maxDelta );
	void rva0072E150( int value );

protected:
	void setInMeshRecursive( Int xOffset, Int yOffset, Int width );
	void rva0072B580( UnsignedShort *ib, Int a, Int b, Int c, Int width, UnsignedShort *ndx, Int &count );

private:
	unsigned char m_pad00[0x40];
	Int m_xOrigin;									// +0x40
	Int m_yOrigin;									// +0x44
	Int m_width;									// +0x48
	WorldHeightMap *m_map;							// +0x4c
	unsigned char m_pad50[0x78 - 0x50];
	Int m_step;										// +0x78
	Int m_savedStep;								// +0x7c
	Int m_unknown80;								// +0x80
	Int m_nextStep;									// +0x84
	unsigned char m_pad88[0xb8 - 0x88];
	Int m_mode;										// +0xb8
	Real m_blend;									// +0xbc
	Rva0072E1E0Heights *m_heights;					// +0xc0
};

void W3DTerrainBackground::rva0072E1E0( Real param, Int mode, Real *maxDelta )
{
	Int minX = m_xOrigin;
	Int minY = m_yOrigin;
	Int maxX = m_xOrigin + m_width;
	Int maxY = m_yOrigin + m_width;
	Int limitX = m_map->getXExtent()-1;
	Int limitY = m_map->getYExtent()-1;
	if (maxX > limitX) maxX = limitX;
	if (maxY > limitY) maxY = limitY;

	Int i, j;
	if (param == 0.0f) {
		if (m_heights) {
			delete [] m_heights;
			m_heights = NULL;
		}
		Int count = (m_width+1)*(m_width+1);
		m_heights = new Rva0072E1E0Heights[count];
		for (j=minY; j<=maxY; j++) {
			for (i=minX; i<=maxX; i++) {
				Int k = i<limitX?i:limitX;
				Int l = j<limitY?j:limitY;
				Int ndx = i-minX + (m_width+1)*(j-minY);
				m_heights[ndx].m_current = (float)m_map->getHeight(k,l)*MAP_HEIGHT_SCALE;
				m_heights[ndx].m_blended = m_heights[ndx].m_current;
				m_heights[ndx].m_next = m_heights[ndx].m_blended;
			}
		}

		if (m_mode == 2) {
			m_savedStep = m_step;
			m_step = m_nextStep;
		}
		clearFlipStates(m_map);
		setInMeshRecursive(0, 0, m_width);

		Int numVertices = 0;
		UnsignedShort *ndx = new UnsignedShort[count];
		memset(ndx, 0, count*sizeof(UnsignedShort));
		for (j=minY; j<=maxY; j+=m_step) {
			for (i=minX; i<=maxX; i+=m_step) {
				if (getFlipState(m_map, i, j)) {
					Int ndxNdx = i-minX + (m_width+1)*(j-minY);
					ndx[ndxNdx] = numVertices;
					numVertices++;
				}
			}
		}
		Int numIndices = 0;
		rva0072B580(NULL, (Int)m_heights, 0, 0, m_width, ndx, numIndices);
		delete [] ndx;

		if (mode == 2) {
			m_step = m_savedStep;
		} else if (mode == 1) {
			rva0072E150(m_nextStep);
		}
	}

	clearFlipStates(m_map);
	setInMeshRecursive(0, 0, m_width);

	Real largest = 0.0f;
	for (j=minY; j<=maxY; j+=m_step) {
		for (i=minX; i<=maxX; i+=m_step) {
			if (getFlipState(m_map, i, j)) {
				Int ndx = i-minX + (m_width+1)*(j-minY);
				m_heights[ndx].m_blended = (1.0f - m_blend)*m_heights[ndx].m_current + m_heights[ndx].m_next*m_blend;
				Real delta = fabs(m_heights[ndx].m_next - m_heights[ndx].m_current);
				largest = largest > delta ? largest : delta;
				Int dx = i - minX;
				Int dy = j - minY;
				if (dx == 0 || dy == 0 || dx == m_width || dy == m_width) {
					if (mode == 1)
						m_heights[ndx].m_blended = m_heights[ndx].m_next;
					else if (mode == 2)
						m_heights[ndx].m_blended = m_heights[ndx].m_current;
				}
			}
		}
	}
	if (param == 0.0f)
		*maxDelta = largest;
}
