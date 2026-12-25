// cl: /DNDEBUG /MD /EHsc
// The setFlipRecursive overload with an error tolerance, retail
// 0x007282A0, 821 bytes.
//
// Zero Hour's setFlipRecursive walks a terrain square and marks its corners when
// the square is flat. BFME adds this overload, which lets the heights differ from
// the two triangles over the corners by up to `tolerance`, and which never merges
// cells with a cliff texture. A square that fails is split into quarters.
//
// The corner at (m_xOrigin + xOffset, m_yOrigin + yOffset) is spelled both ways,
// through minX/minY and through the members: that decides which of them VC7.1
// keeps in registers.
//
// The thunk table contradicts the name setFlipRecursive for this class, so the
// method keeps its address; see identity_evidence/007282a0-terrain-flip.md.
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

const Real MAP_HEIGHT_SCALE = 0.0390625f;

class BfmeMaskAX
{
public:
	void bfmeMarkAX(int x, int y, unsigned char value);
};

// This unit's WorldHeightMap view emits an inline setFlipState that differs from
// the retail copies; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define setFlipState setFlipState_LocalView
class WorldHeightMap
{
public:
	Int getXExtent() { return m_width; }
	Int getYExtent() { return m_height; }

	UnsignedShort getHeight(Int xIndex, Int yIndex)
	{
		Int ndx = (yIndex * m_width) + xIndex;
		if (ndx < 0 || ndx >= m_dataSize || !m_data)
			return 0;
		return m_data[ndx];
	}

	Bool isCliffMappedTexture(Int xIndex, Int yIndex)
	{
		Int ndx = (yIndex + m_drawOriginY) * m_width + (xIndex + m_drawOriginX);
		if (ndx < 0 || ndx >= m_dataSize)
			return false;
		return m_cliffInfoNdxes[ndx] != 0;
	}

	void setFlipState(Int xIndex, Int yIndex, Bool value)
	{
		((BfmeMaskAX *)this)->bfmeMarkAX(xIndex, yIndex, value);
	}

private:
	UnsignedByte m_pad00[0x08];
	Int m_width;
	Int m_height;
	UnsignedByte m_pad10[0x10];
	Int m_dataSize;
	UnsignedShort *m_data;
	UnsignedByte m_pad28[0x94 - 0x28];
	Int *m_cliffInfoNdxes;
	UnsignedByte m_pad98[0x120e0 - 0x98];
	Int m_drawOriginX;
	Int m_drawOriginY;
};

class W3DTerrainBackground
{
protected:
	void rva007282A0(Int xOffset, Int yOffset, Int width, Real tolerance);

private:
	UnsignedByte m_pad00[0x40];
	Int m_xOrigin;
	Int m_yOrigin;
	Int m_width;
	WorldHeightMap *m_map;
};

// ?rva007282A0@W3DTerrainBackground@@IAEXHHHM@Z
void W3DTerrainBackground::rva007282A0(Int xOffset, Int yOffset, Int width, Real tolerance)
{
	Int limitX = m_map->getXExtent() - 1;
	Int limitY = m_map->getYExtent() - 1;
	Bool match = true;
	Int minX = m_xOrigin + xOffset;
	Int minY = m_yOrigin + yOffset;
	Int i, j;

	Int maxX = m_xOrigin + xOffset + width;
	if (maxX >= limitX)
		maxX = limitX;
	Int maxY = m_yOrigin + yOffset + width;
	if (maxY >= limitY)
		maxY = limitY;

	Int height00 = m_map->getHeight(minX, m_yOrigin + yOffset);
	Int height10 = m_map->getHeight(maxX, m_yOrigin + yOffset);
	Int height11 = m_map->getHeight(maxX, maxY);
	Int height01 = m_map->getHeight(minX, maxY);

	for (i = 0; i <= width; i++) {
		for (j = 0; j <= width; j++) {
			Int k = i + minX;
			k = k < limitX ? k : limitX;
			Int l = minY + j;
			if (l >= limitY)
				l = limitY;

			if (m_map->isCliffMappedTexture(k, l)) {
				match = false;
				break;
			}

			Real u = (Real)i / (Real)width;
			Real v = (Real)j / (Real)width;
			Real predicted;
			if (v > 1.0f - u)
				predicted = ((height10 - height11) * (1.0f - v) + (height01 - height11) * (1.0f - u) + height11) * MAP_HEIGHT_SCALE;
			else
				predicted = ((height01 - height00) * v + (height10 - height00) * u + height00) * MAP_HEIGHT_SCALE;

			Real delta = predicted - m_map->getHeight(k, l) * MAP_HEIGHT_SCALE;
			if (delta < 0.0f)
				delta = -delta;
			if (delta > tolerance) {
				match = false;
				break;
			}
		}
	}

	if (width == 1 || match) {
		Int cornerMaxX = minX + width;
		cornerMaxX = cornerMaxX < limitX ? cornerMaxX : limitX;
		Int cornerMaxY = minY + width;
		cornerMaxY = cornerMaxY < limitY ? cornerMaxY : limitY;
		m_map->setFlipState(minX, minY, true);
		m_map->setFlipState(cornerMaxX, minY, true);
		m_map->setFlipState(cornerMaxX, cornerMaxY, true);
		m_map->setFlipState(minX, cornerMaxY, true);
		return;
	}

	Int halfWidth = width / 2;
	rva007282A0(xOffset, yOffset, halfWidth, tolerance);
	rva007282A0(xOffset, yOffset + halfWidth, halfWidth, tolerance);
	rva007282A0(xOffset + halfWidth, yOffset, halfWidth, tolerance);
	rva007282A0(xOffset + halfWidth, yOffset + halfWidth, halfWidth, tolerance);
}
