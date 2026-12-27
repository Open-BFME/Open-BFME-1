// cl: /DNDEBUG /MD /EHsc
// Bridge::isCellOnSide, retail 0x001A26D0.

#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"


#include "../../../../Libraries/Include/Lib/Coord2D.h"

struct Region2D
{
	Coord2D lo;
	Coord2D hi;
};

struct Coord3D
{
	Real x;
	Real y;
	Real z;

	Coord3D(void) {}

	Real length(void) const { return (Real)sqrt(x * x + y * y + z * z); }

	void normalize(void)
	{
		Real len = length();
		if (len != 0)
		{
			x /= len;
			y /= len;
			z /= len;
		}
	}
};

// The side test copies only the planar coordinates used below.
static __forceinline void copyPlanarCoord(Coord3D *result, const Coord3D *source)
{
	result->x = source->x;
	result->y = source->y;
}

struct BridgeInfo
{
	unsigned char m_pad[0x24];
	Coord3D fromLeft;
	Coord3D fromRight;
	Coord3D toLeft;
	Coord3D toRight;
};

// Retail's calls leave this TU through the incremental-link thunk at 0x1FFE1,
// so the reference is made directly to the thunk, not to a stand-in name.
extern "C" void __identifier("?LineInRegion@@YA_NPBUCoord2D@@0PBURegion2D@@@Z")();

static __forceinline Bool lineInRegionThunk(const Coord2D *p1,
	const Coord2D *p2, const Region2D *clipRegion)
{
	typedef Bool (__cdecl *Fn)(const Coord2D *, const Coord2D *,
		const Region2D *);
	return ((Fn)(void *)__identifier("?LineInRegion@@YA_NPBUCoord2D@@0PBURegion2D@@@Z"))(p1, p2, clipRegion);
}

// Retail reads the scale from the constant pool at 0x0109C344, which stores
// exactly this float.
#define BRIDGE_SIDE_SCALE 5.1f

class Bridge
{
public:
	Bool isCellOnSide(const Region2D *cell);

private:
	unsigned char m_pad[0x04];
	BridgeInfo m_bridgeInfo;
};

Bool Bridge::isCellOnSide(const Region2D *cell)
{
	Coord3D endVector;
	endVector.x = m_bridgeInfo.fromRight.x - m_bridgeInfo.fromLeft.x;
	endVector.y = m_bridgeInfo.fromRight.y - m_bridgeInfo.fromLeft.y;
	endVector.z = m_bridgeInfo.fromRight.z - m_bridgeInfo.fromLeft.z;
	endVector.normalize();
	endVector.x *= BRIDGE_SIDE_SCALE;
	endVector.y *= BRIDGE_SIDE_SCALE;

	Coord3D fromLeft;
	copyPlanarCoord(&fromLeft, &m_bridgeInfo.fromLeft);
	fromLeft.x -= endVector.x;
	fromLeft.y -= endVector.y;

	Coord3D fromRight;
	copyPlanarCoord(&fromRight, &m_bridgeInfo.fromRight);
	fromRight.x += endVector.x;
	fromRight.y += endVector.y;

	Coord3D toLeft;
	copyPlanarCoord(&toLeft, &m_bridgeInfo.toLeft);
	toLeft.x -= endVector.x;
	toLeft.y -= endVector.y;

	Coord3D toRight;
	copyPlanarCoord(&toRight, &m_bridgeInfo.toRight);
	toRight.x += endVector.x;
	toRight.y += endVector.y;

	Coord2D sideStart, sideEnd;
	sideStart.x = fromLeft.x;
	sideStart.y = fromLeft.y;
	sideEnd.x = toLeft.x;
	sideEnd.y = toLeft.y;
	if (lineInRegionThunk(&sideStart, &sideEnd, cell))
		return true;

	sideStart.x = fromRight.x;
	sideStart.y = fromRight.y;
	sideEnd.x = toRight.x;
	sideEnd.y = toRight.y;
	if (lineInRegionThunk(&sideStart, &sideEnd, cell))
		return true;

	fromLeft.x -= endVector.x;
	fromLeft.y -= endVector.y;
	fromRight.x += endVector.x;
	fromRight.y += endVector.y;
	toLeft.x -= endVector.x;
	toLeft.y -= endVector.y;
	toRight.x += endVector.x;
	toRight.y += endVector.y;

	sideStart.x = fromLeft.x;
	sideStart.y = fromLeft.y;
	sideEnd.x = toLeft.x;
	sideEnd.y = toLeft.y;
	if (lineInRegionThunk(&sideStart, &sideEnd, cell))
		return true;

	sideStart.x = fromRight.x;
	sideStart.y = fromRight.y;
	sideEnd.x = toRight.x;
	sideEnd.y = toRight.y;
	if (lineInRegionThunk(&sideStart, &sideEnd, cell))
		return true;

	return false;
}
