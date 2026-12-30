// Computes squared separation from this object's 3D bounding sphere to two
// supplied positions, accounting for the geometry's vertical center offset.

extern "C" double __cdecl sqrt(double value);
#pragma intrinsic(sqrt)

struct BfmeBoundaryPoint3D
{
	float x;
	float y;
	float z;
};

class GeometryInfo
{
public:
	float getZDeltaToCenterPosition(void) const;

private:
	char m_prefix[0x14];
	float m_boundingSphereRadius;

	friend class BfmeBoundaryObject3D;
};

class BfmeBoundaryObject3D
{
public:
	float bfmeBoundaryDistanceSquared3D(
		const BfmeBoundaryPoint3D *first,
		const BfmeBoundaryPoint3D *second) const;
	float rva0018CF10(const BfmeBoundaryPoint3D *other) const;

private:
	char m_prefix[0x38];
	BfmeBoundaryPoint3D m_point;
	char m_mid[0x68];
	GeometryInfo m_geometry;
};

// ?bfmeBoundaryDistanceSquared3D@BfmeBoundaryObject3D@@QBEMPBUBfmeBoundaryPoint3D@@0@Z
float BfmeBoundaryObject3D::bfmeBoundaryDistanceSquared3D(
	const BfmeBoundaryPoint3D *first,
	const BfmeBoundaryPoint3D *second) const
{
	float radius = m_geometry.m_boundingSphereRadius;
	float zOffset = m_geometry.getZDeltaToCenterPosition();
	float dx = first->x - second->x;
	float dy = first->y - second->y;
	float dz = first->z + zOffset - second->z;
	float distance = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz));
	distance -= radius;
	if (distance < 0.0f)
		return 0.0f;
	return distance * distance;
}

