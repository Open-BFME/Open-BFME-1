// cl: /DNDEBUG /MD /EHsc
//
// ?rva004005D0@Path@@QAEXPAVObject@@PAVPathNode@@1PBUCoord3D@@M@Z @ 0x004005D0
//
// Turns around at a node: bends the path there into an arc with the next node
// moved to a corner, halfway between the reversed heading and the direction to
// that node and two radii to the side the turn opens to. The next node is then
// put back and a second arc leads off to the other side.
//
// Donor: BFME 2's Path::rva00365B8A (open-bfme-2, PathRva00365B8A.cpp).

#include <math.h>

class Object;

// class-gate: allow Coord3D the corner arithmetic needs constructors and helpers that inline here and the shared struct has neither
struct Coord3D
{
	float x, y, z;

	Coord3D() {}
	Coord3D(float a, float b, float c) : x(a), y(b), z(c) {}
	Coord3D(const Coord3D &that) : x(that.x), y(that.y), z(that.z) {}

	void scale(float s)
	{
		x *= s;
		y *= s;
		z *= s;
	}
	void add(const Coord3D &that)
	{
		x += that.x;
		y += that.y;
		z += that.z;
	}
	void subtract(const Coord3D &that)
	{
		x -= that.x;
		y -= that.y;
		z -= that.z;
	}
	float length() const { return (float)sqrt(x * x + y * y + z * z); }
	void normalize()
	{
		float len = length();
		if (len != 0.0f)
			scale(1.0f / len);
	}
};

class PathNode
{
public:
	unsigned char m_pad00[0x0C];
	Coord3D m_pos;
};

struct BfmeArcFlags
{
	bool useChecks;
	bool flip;
	float maxRadius;
	bool skipNewNode;
};

class Path
{
public:
	void rva004005D0(Object *obj, PathNode *start, PathNode *end,
		const Coord3D *input, float radius);
	// 0x003FFB50, BFME 2's Path::rva00365309: bends the path at a node into an arc.
	bool bfmeBuildTurnArc(Object *obj, PathNode *node, const Coord3D *input,
		BfmeArcFlags *options, int surfaces, float maxAngle, int blocked);
};

void Path::rva004005D0(Object *obj, PathNode *start, PathNode *end,
	const Coord3D *input, float radius)
{
	Coord3D reverse(*input);
	reverse.scale(-1.0f);

	Coord3D direction(end->m_pos);
	direction.subtract(start->m_pos);
	direction.normalize();

	BfmeArcFlags options;
	options.useChecks = false;
	options.flip = false;
	options.maxRadius = radius;
	options.skipNewNode = true;

	const float angle = 3.14159265358979323846f;
	bool positive = reverse.x * direction.y - direction.x * reverse.y > 0.0f;

	Coord3D middle(reverse);
	middle.add(direction);
	middle.scale(radius * 0.5f);

	Coord3D side(-direction.y - reverse.y, direction.x + reverse.x, 0.0f);
	side.normalize();
	if (positive)
		side.scale(-1.0f);
	side.scale(radius * 2.0f);

	Coord3D saved(end->m_pos);
	Coord3D target(start->m_pos);
	target.add(side);
	target.add(middle);

	end->m_pos = target;
	bfmeBuildTurnArc(obj, start, &reverse, &options, 0xffff, angle, 0);

	end->m_pos = saved;
	side.scale(-1.0f);
	bfmeBuildTurnArc(obj, start, &side, &options, 0xffff, angle, 0);
}
