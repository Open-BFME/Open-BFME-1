// cl: /DNDEBUG /MD
// Extends an open point list at both ends. The first and last points are moved
// so that each lies as far from its neighbour as that neighbour lies from the
// next point, on the line through the neighbour. The owner's name is not
// recovered, so it stays address-derived.
#include <math.h>

typedef float Real;
typedef int Int;

// class-gate: allow Coord3D the inlined set, sub, scale and copy constructor decide how retail copies the points; the canonical header has the fields only
struct Coord3D
{
	Real x, y, z;

	Coord3D() {}
	Coord3D(const Coord3D &other) { x = other.x; y = other.y; z = other.z; }

	Real length() const { return (Real)sqrt(x * x + y * y + z * z); }
	void normalize()
	{
		Real len = length();
		if (len != 0.0f)
		{
			Real inverse = 1.0f / len;
			x *= inverse;
			y *= inverse;
			z *= inverse;
		}
	}
	void set(const Coord3D *a) { x = a->x; y = a->y; z = a->z; }
	void sub(const Coord3D *a) { x -= a->x; y -= a->y; z -= a->z; }
	void scale(Real factor) { x *= factor; y *= factor; z *= factor; }
};

struct Rva003A1D00Element
{
	char pad00[0xa4];
	Coord3D point;
	char padb0[8];
};

struct Rva003A1D00Range
{
	Rva003A1D00Element *first;
	Rva003A1D00Element *last;
	Int size() const { return (Int)(last - first); }
	Rva003A1D00Element &operator[](Int index) { return first[index]; }
};

class Rva003A1D00Owner
{
public:
	void extrapolate();
	char pad00[0x2c];
	Rva003A1D00Range entries;
};

// ?extrapolate@Rva003A1D00Owner@@QAEXXZ
void Rva003A1D00Owner::extrapolate()
{
	Coord3D nearPoint;
	Coord3D direction;
	Real distance;

	nearPoint.set(&entries[1].point);
	{
		Coord3D farPoint;
		farPoint.set(&entries[2].point);
		direction.set(&nearPoint);
		direction.sub(&farPoint);
		distance = direction.length();
	}
	{
		Coord3D endPoint;
		endPoint.set(&entries[0].point);
		direction = nearPoint;
		direction.sub(&endPoint);
		direction.normalize();
		direction.scale(distance);
		nearPoint.sub(&direction);
		entries[0].point = nearPoint;
	}

	Int count = entries.size();
	nearPoint.set(&entries[count - 2].point);
	{
		Coord3D farPoint;
		farPoint.set(&entries[count - 3].point);
		direction = nearPoint;
		direction.sub(&farPoint);
		distance = direction.length();
	}
	{
		Coord3D endPoint;
		endPoint.set(&entries[count - 1].point);
		direction = nearPoint;
		direction.sub(&endPoint);
		direction.normalize();
		direction.scale(distance);
		nearPoint.sub(&direction);
		entries[count - 1].point = nearPoint;
	}
}
