// ?test@Rva0074CDD0@@QAE_NHH@Z
// cl: /DNDEBUG /MD /EHsc
// Terrain cell diagonal choice, retail 0x0074CDD0 (271 bytes). The receiver is
// the height map; WorldHeightMap::getTerrainTexture and its neighbours call it
// to fill the cell flip bits. It computes the flip from the heights, unlike
// Zero Hour's getFlipState, which reads a cached bit.
// Structure from Open BFME 2 (Rva000AF841CellFlip.cpp).

#include <stdlib.h>

float g_Va012BB2D4 = 0.00390625f;	// height scale, 1/256
float g_Va012BB2D0 = 0.5f;			// smallest corner span that needs a choice

class Rva0074BD10Owner
{
public:
	bool rva0074BD10(int x, int y);
};

class Rva0074CDD0
{
public:
	bool test(int x, int y);

private:
	bool isCliffMappedTexture(int x, int y)
	{
		int index = (m_originY + y) * m_width + m_originX + x;
		if (index < 0 || index >= m_dataSize)
			return false;
		return m_cliffInfo[index] != 0;
	}

	unsigned char beforeWidth[8];
	int m_width;					// +0x08
	unsigned char beforeCount[0x14];
	int m_dataSize;					// +0x20
	unsigned short *m_data;			// +0x24
	unsigned char beforeCliff[0x6c];
	void **m_cliffInfo;				// +0x94
	unsigned char beforeOrigin[0x12048];
	int m_originX, m_originY;		// +0x120E0
};

bool Rva0074CDD0::test(int x, int y)
{
	bool flip;
	const int stride = m_width;

	// Retail returns the flag without ever writing it on this path.
	if (isCliffMappedTexture(x, y) && reinterpret_cast<Rva0074BD10Owner *>(this)->rva0074BD10(x, y))
		return flip;

	int ndx = y * stride + x;
	if (ndx < 0 || ndx >= m_dataSize || !m_data || ndx >= m_dataSize - stride - 1)
		return false;

	int p0 = m_data[ndx];
	int p1 = m_data[ndx + 1];
	int p2 = m_data[ndx + m_width + 1];
	int p3 = m_data[ndx + m_width];
	int minH, maxH;
	minH = maxH = p0;
	if (minH > p1)
		minH = p1;
	if (maxH < p1)
		maxH = p1;
	if (minH > p2)
		minH = p2;
	if (maxH < p2)
		maxH = p2;
	if (minH > p3)
		minH = p3;
	if (maxH < p3)
		maxH = p3;

	if ((float)(maxH - minH) * g_Va012BB2D4 > g_Va012BB2D0)
	{
		int dz1 = abs(p0 - p2);
		int dz2 = abs(p1 - p3);
		return dz1 > dz2;
	}
	return false;
}
