// cl: /DNDEBUG /MD /EHsc- /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
//
// RVA 0x001900A0, 268 bytes, reached through ILT 0x00014BD7.  Intersects a ray
// with the horizontal plane of a polygon trigger's first point and reports the
// hit when it lies inside the trigger.  The original name is not recovered; the
// receiver is a PolygonTrigger, because it is passed on unchanged to
// PolygonTrigger::pointInTrigger (0x0018F8A0, ILT 0x0004AB6F).
#include "vector3.h"

extern const float Rva0109BF40ZeroRange;

struct ICoord3D
{
	int x;
	int y;
	int z;
};

class PolygonTrigger
{
public:
	bool pointInTrigger(ICoord3D &point) const;
	bool intersectRayAt001900A0(const Vector3 *origin, const Vector3 *direction,
		Vector3 *result) const;

private:
	unsigned char m_unmodelled00[0x10];
	ICoord3D *m_points;
};

struct PlanePoint
{
	float x;
	float y;
	float z;
};

static __forceinline float dot(const PlanePoint &normal, const Vector3 *v)
{
	float sum = normal.y * v->Y;
	sum += normal.x * v->X;
	sum += normal.z * v->Z;
	return sum;
}

bool PolygonTrigger::intersectRayAt001900A0(const Vector3 *origin,
	const Vector3 *direction, Vector3 *result) const
{
	const PlanePoint normal = { 0.0f, 0.0f, 1.0f };
	const PlanePoint *start = (const PlanePoint *)origin;
	float denominator = dot(normal, direction);
	if (fabs(denominator) > Rva0109BF40ZeroRange)
	{
		// The double keeps the negated height directly behind its load.
		double height = dot(normal, origin);
		float numerator = height + (-(float)m_points[0].z);
		float t = -(numerator / denominator);

		PlanePoint hit = *(const PlanePoint *)direction;
		hit.x *= t;
		hit.y *= t;
		hit.z *= t;
		hit.x += start->x;
		hit.y += start->y;
		hit.z += start->z;

		ICoord3D point;
		point.x = (int)hit.x;
		point.y = (int)hit.y;
		point.z = (int)hit.z;
		if (pointInTrigger(point))
		{
			*(PlanePoint *)result = hit;
			return true;
		}
	}
	return false;
}
