// cl: /O2 /G6 /DNDEBUG /MD /EHsc-
//
// PolygonTrigger member at retail 0x0018FBF0 (951 bytes, ret 0x10): clips a
// move to the area outline. A target inside the area is accepted as it is and
// a start outside it is refused. Otherwise the first outline edge that the
// move crosses gives the stopping point, pushed 0.1 back into the area. With
// `slide` set, the rest of the move is continued along that edge at 0.4 of its
// remaining length when that point is still inside.
//
// The structure comes from BFME 2's PolygonTrigger clip at 0x002E3AA8. The
// method's real name is not proven, so it keeps the address token.

// class-gate: allow Coord2D the inline constructor decides the x87 operand order; aggregate initialisation differs
// class-gate: allow Coord3D the inline constructor and scale decide the x87 operand order; aggregate initialisation differs
#include <math.h>

struct Coord2D
{
	float x;
	float y;

	Coord2D() {}
	Coord2D(float ax, float ay) { x = ax; y = ay; }
	float length() const { return (float)sqrt(x * x + y * y); }
	void normalize()
	{
		float len = length();
		if (len != 0)
		{
			x /= len;
			y /= len;
		}
	}
	void scale(float s) { x *= s; y *= s; }
};

struct Coord3D
{
	float x;
	float y;
	float z;

	Coord3D() {}
	Coord3D(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float length() const { return (float)sqrt(x * x + y * y + z * z); }
	void normalize();
	void scale(float s) { x *= s; y *= s; z *= s; }
	void sub(const Coord3D *that) { x -= that->x; y -= that->y; z -= that->z; }
};

struct ICoord3D
{
	int x;
	int y;
	int z;
};

bool IntersectLine2D(const Coord2D *a, const Coord2D *b, const Coord2D *c,
	const Coord2D *d, Coord2D *intersection);

// The visible body tells the compiler which registers the call keeps.
__declspec(noinline) inline void Coord3D::normalize()
{
	float len = length();
	if (len != 0.0f)
	{
		float scale = 1.0f / len;
		x *= scale;
		y *= scale;
		z *= scale;
	}
}

class PolygonTrigger
{
	unsigned char m_unmodelled00[0x10];
	ICoord3D *m_points;
	int m_numPoints;

public:
	bool bfmeContainsPointAt0018FA20(Coord3D &point) const;
	bool bfmeClipSegmentAt0018FBF0(Coord3D *from, Coord3D *to,
		Coord3D *clipped, bool slide) const;
};

// ?bfmeClipSegmentAt0018FBF0@PolygonTrigger@@QBE_NPAUCoord3D@@00_N@Z
bool PolygonTrigger::bfmeClipSegmentAt0018FBF0(Coord3D *from, Coord3D *to,
	Coord3D *clipped, bool slide) const
{
	Coord2D start(from->x, from->y), end(to->x, to->y);
	Coord2D delta(end.x - start.x, end.y - start.y);
	if (bfmeContainsPointAt0018FA20(*to))
	{
		*clipped = *to;
		return true;
	}
	if (!bfmeContainsPointAt0018FA20(*from))
	{
		*clipped = *from;
		return false;
	}

	for (int i = 0; i < m_numPoints; ++i)
	{
		ICoord3D pt1 = m_points[i];
		ICoord3D pt2 = i ? m_points[i - 1] : m_points[m_numPoints - 1];
		Coord2D a((float)pt1.x, (float)pt1.y), b((float)pt2.x, (float)pt2.y);
		Coord2D hit;
		if (IntersectLine2D(&a, &b, &start, &end, &hit))
		{
			float side = (from->y - pt1.y) * (pt2.x - pt1.x)
				- (from->x - pt1.x) * (pt2.y - pt1.y);
			Coord2D normal((float)(pt2.y - pt1.y), (float)(pt1.x - pt2.x));
			normal.normalize();
			if (side > 0.0f)
				normal.scale(-1.0f);
			normal.scale(0.1f);
			Coord3D result(hit.x + normal.x, hit.y + normal.y, 0.0f);
			if (!bfmeContainsPointAt0018FA20(result))
			{
				*clipped = *from;
				return false;
			}

			if (slide)
			{
				Coord3D along((float)pt2.x, (float)pt2.y, 0.0f);
				Coord3D current((float)pt1.x, (float)pt1.y, 0.0f);
				along.sub(&current);
				if (along.x * delta.x + along.y * delta.y < 0.0f)
					along.scale(-1.0f);
				Coord3D moved(result.x - from->x, result.y - from->y, -from->z);
				float remaining = delta.length() - moved.length();
				if (remaining > 0.1f)
				{
					remaining *= 0.4f;
					along.normalize();
					along.scale(remaining);
					Coord3D next;
					next.x = result.x + along.x;
					next.y = result.y + along.y;
					next.z = along.z;
					if (bfmeContainsPointAt0018FA20(next))
						result = next;
				}
			}
			*clipped = result;
			return true;
		}
	}
	return false;
}
