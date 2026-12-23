// ?rva003A50F0@Rva003A50F0Element@@QAEXXZ
// cl: /O2 /Igame/Libraries/Include
//
// Moves the current position at +0x0C one step towards the target at +0x14.
// The step length comes from 0x003A40A0.  Once less than one unit is left, the
// state update at 0x003A4FD0 receives the remaining offset.

#include "Lib/Coord2D.h"

extern "C" double sqrt(double x);
#pragma intrinsic(sqrt)

class Rva003A40A0Host { public: float limit(); };
class Rva003A4FD0State { public: void update(void *delta); };

static inline float length(const Coord2D &vector)
{
	return (float)sqrt(vector.x * vector.x + vector.y * vector.y);
}

static inline void set(Coord2D &vector, float x, float y)
{
	vector.x = x;
	vector.y = y;
}

static inline void normalize(Coord2D &vector)
{
	float inverse = 1.0f / length(vector);
	vector.x *= inverse;
	vector.y *= inverse;
}

static inline void scale(Coord2D &vector, float factor)
{
	vector.x *= factor;
	vector.y *= factor;
}

static inline void add(Coord2D &vector, const Coord2D &other)
{
	vector.x += other.x;
	vector.y += other.y;
}

static inline void sub(Coord2D &vector, const Coord2D &other)
{
	vector.x -= other.x;
	vector.y -= other.y;
}

class Rva003A50F0Element
{
public:
	void rva003A50F0();

private:
	char m_beforeCurrent[0x0c];
	Coord2D m_current;
	Coord2D m_target;
};

void Rva003A50F0Element::rva003A50F0()
{
	Coord2D dir;
	dir = m_target;
	sub(dir, m_current);
	normalize(dir);
	scale(dir, reinterpret_cast<Rva003A40A0Host *>(this)->limit());
	add(m_current, dir);

	Coord2D remaining;
	set(remaining, m_target.x, m_target.y);
	sub(remaining, m_current);
	if (length(remaining) < 1.0)
		reinterpret_cast<Rva003A4FD0State *>(this)->update(&remaining);
}
