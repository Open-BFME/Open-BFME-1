// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// BFME's distance table at retail 0x00EDBD60 selects this function for the
// boundary-3D case.  BFME passes a position, a partition candidate, and an
// unused integer to the procedure.

extern "C" double __cdecl sqrt(double value);
#pragma intrinsic(sqrt)

extern const float g_rva01075350;

#include "../../../../Libraries/Include/Lib/Coord3D.h"


class GeometryInfo
{
public:
	float getZDeltaToCenterPosition(void) const;

	char m_prefix[0x14];
	float m_boundingSphereRadius;
};

class Object
{
public:
	virtual GeometryInfo *getGeometry(void) const = 0;
	virtual Coord3D *getPosition(void) const = 0;
};

// ?distCalcProc_BoundaryAndBoundary_3D@@YAMPBUCoord3D@@PBVObject@@H@Z
float distCalcProc_BoundaryAndBoundary_3D(
	const Coord3D *position,
	const Object *candidate,
	int unused)
{
	Coord3D *candidatePosition = candidate->getPosition();
	Coord3D delta;
	delta.x = candidatePosition->x;
	delta.y = candidatePosition->y;
	delta.z = candidatePosition->z;
	delta.x -= position->x;
	delta.y -= position->y;
	delta.z -= position->z;

	GeometryInfo *geometry = candidate->getGeometry();
	delta.z += geometry->getZDeltaToCenterPosition();

	GeometryInfo *geometry2 = candidate->getGeometry();
	float distanceSquared = delta.y * delta.y + delta.x * delta.x;
	distanceSquared += delta.z * delta.z;
	float distance = static_cast<float>(sqrt(distanceSquared));
	distance -= geometry2->m_boundingSphereRadius;
	if (distance < g_rva01075350)
		return -distance * distance;
	return distance * distance;
}
