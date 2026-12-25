// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath
// stlport
#include <list>
#include <math.h>
#include <new>
#include "coord3d.h"
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}

// Matched normalize body (RVA 0x000FB930, 79 bytes), kept out of line but visible.
static const float zero_value = 0.0f;
static const float one = 1.0f;
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in AIAttackMeleeApproachState_computePath.cpp,
// AIAttackMeleeHordeApproachTargetState_computePath.cpp,
// AIFearState_onEnter.cpp,
// others.
inline __declspec(noinline) void Coord3D::normalize()
{
    float len = (float)sqrt(x * x + y * y + z * z);
    if (len != zero_value) {
        float scale = one / len;
        x *= scale;
        y *= scale;
        z *= scale;
    }
}

// Retail 0x00442DE0..0x00442F6D: complete thiscall body, ret 8, point passed by value.
// Address-qualified owner and method: no matched caller proves an InGameUI name.
// +0x1304 is a list of two-int points; +0x1308..+0x1314 are XY bounds.
// Mouse+0x10EC is witnessed m_dragTolerance (name_oracle).
// Coord3D inline bodies above agree with coord3d.cpp.
struct Rva00442DE0Point { int x, y; };
class Mouse;
extern Mouse *TheMouse;

class Rva00442DE0Owner {
    char opaque[0x1304];
    _STL::list<Rva00442DE0Point> points;
    int minX, minY, maxX, maxY;
public:
    void appendPointRva00442DE0(Rva00442DE0Point pos);
};

void Rva00442DE0Owner::appendPointRva00442DE0(Rva00442DE0Point pos)
{
    Rva00442DE0Point pt = pos;
    if (points.size() == 0) {
        minX = pt.x; maxX = pt.x;
        minY = pt.y; maxY = pt.y;
    } else {
        const Rva00442DE0Point &last = points.back();
        int lastX = last.x;
        int lastY = last.y;
        Rva00442DE0Point difference;
        difference.x = pt.x - lastX;
        Coord3D delta;
        // Both integer differences are complete before the first float store.
        delta.x = (difference.y = pt.y - lastY, (float)difference.x);
        delta.y = (float)difference.y;
        delta.z = 0;
        float distance = (float)sqrt(delta.x * delta.x + delta.y * delta.y);
        float tolerance = (float)(int)(*(unsigned int*)((char*)TheMouse + 0x10ec) / 3);
        if (distance < tolerance) return;
        if (distance > tolerance * 10.0f) {
            delta.normalize();
            float scale = tolerance * 9.9f;
            delta.x = scale * delta.x;
            delta.y = scale * delta.y;
            pt.x = (int)delta.x + lastX;
            pt.y = (int)delta.y + lastY;
        }
        if (pt.x < minX) minX = pt.x;
        else if (pt.x > maxX) maxX = pt.x;
        if (pt.y < minY) minY = pt.y;
        else if (pt.y > maxY) maxY = pt.y;
    }
    points.push_back(pt);
}


// ?forceCoord3DNormalize@@YAPAXXZ absent-from-retail
void *forceCoord3DNormalize()
{
	void (Coord3D::*function)() = &Coord3D::normalize;
	return *(void **)&function;
}
