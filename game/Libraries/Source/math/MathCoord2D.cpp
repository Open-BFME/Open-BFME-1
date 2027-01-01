#define MATH_COORD2D_WRITTEN_OUT
#include "MathCoord2D.h"
#include "../debug/debug_debug.h"
#include "MathCoord3D.h"
#include "../../Include/Lib/trig.h"

#include <math.h>

// Clients taking either assignment's address emit an identical inline copy.
// Export the library copies as pick-any COMDATs so both can coexist.
inline Coord2DBase &Coord2DBase::operator=(const Coord2DBase &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

// Select-any COMDAT for the same reason: LivingWorldEyeTowerDoXfer.cpp needs its
// inline copy, which compiles to the retail bytes at 0x0005BD70.
inline __declspec(noinline) Coord2D::Coord2D(const Coord2D &that)
{
    x = that.x;
    y = that.y;
}

Coord2D::Coord2D(const Coord2DBase &that)
{
    x = that.x;
    y = that.y;
}

Coord2D::Coord2D(const Coord3DBase &that)
{
    x = that.x;
    y = that.y;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in PolygonTriggerClipSegment0018FBF0.cpp,
// Rva004B0D40.cpp.
inline __declspec(noinline) Coord2D::Coord2D(float x, float y)
{
    this->x = x;
    this->y = y;
}

Coord2D::Coord2D(int x, int y)
{
    this->x = (float)x;
    this->y = (float)y;
}

inline Coord2D &Coord2D::operator=(const Coord2D &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

Coord2D &Coord2D::operator=(const Coord2DBase &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

Coord2D &Coord2D::operator=(const Coord3DBase &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

float Coord2D::operator*(const Coord2D &that) const
{
    return x * that.x + y * that.y;
}

float Coord2D::operator*(const Coord3DBase &that) const
{
    return x * that.x + y * that.y;
}

Coord2D &Coord2D::operator*=(float scale)
{
    x *= scale;
    y *= scale;
    return *this;
}

Coord2D &Coord2D::operator/=(float divisor)
{
    float scale = 1.0f / divisor;
    x *= scale;
    y *= scale;
    return *this;
}

Coord2D &Coord2D::operator+=(const Coord2D &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord2D &Coord2D::operator+=(const Coord3DBase &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord2D &Coord2D::operator-=(const Coord2D &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Coord2D &Coord2D::operator-=(const Coord3DBase &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Coord2D &Coord2D::Add(const Coord2D &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord2D &Coord2D::Add(const Coord3DBase &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

float Coord2D::GetLength() const
{
    float x_value = x;
    float y_value = y;

    return (float)sqrt(x_value * x_value + y_value * y_value);
}

float Coord2D::GetLengthSqrd() const
{
    float x_value = x;
    float y_value = y;

    return x_value * x_value + y_value * y_value;
}

bool Coord2D::IsExactlyEqualTo(const Coord2D &that) const
{
    return x == that.x && y == that.y;
}

inline float Coord2D::length() const
{
    return (float)sqrt(x * x + y * y);
}

Coord2D &Coord2D::Negate()
{
    x = -x;
    y = -y;
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in AIGroupMoveInfantry00156C60.cpp,
// AIGroupMoveVehicles00158A40.cpp,
// AIPathfind.cpp,
// others.
inline __declspec(noinline) void Coord2D::normalize()
{
    float len = (float)sqrt(x * x + y * y);
    if (len != 0.0f) {
        float scale = 1.0f / len;
        x *= scale;
        y *= scale;
    }
}

float Coord2D::Normalize()
{
    // The locals preserve retail's x87 load order.
    float x_value = x;
    float y_value = y;
    float len = (float)sqrt(x_value * x_value + y_value * y_value);
    float scale = 1.0f / len;
    x *= scale;
    y *= scale;
    return len;
}

float Coord2D::GetLengthEstimate() const
{
    float ax = fabs(x);
    float ay = fabs(y);
    if (ax > ay) {
        return ax + 0.25f * ay;
    }
    return ay + 0.25f * ax;
}

Coord2D &Coord2D::Rotate(float sine, float cosine)
{
    float new_x = cosine * x - sine * y;

    y = cosine * y + sine * x;
    x = new_x;
    return *this;
}

Coord2D &Coord2D::Rotate(Coord2D &coord, float sine, float cosine)
{
    x = cosine * coord.x - sine * coord.y;
    y = cosine * coord.y + sine * coord.x;
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// Zero Hour inline copies that InGameUI.cpp, TerrainLogic.cpp,
// W3DBridgeBuffer.cpp and others emit from BaseType.h.
inline __declspec(noinline) float Coord2D::toAngle() const
{
    const float len = length();
    if (len == 0.0f)
        return 0.0f;

    const float c = x / len;
    // bound it in case of numerical error
    const float bounded = c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c);

    return y < 0.0f ? -ACos(bounded) : ACos(bounded);
}

Coord2D &Coord2D::Rotate(float angle)
{
    struct TrigValues
    {
        float cosine;
        float sine;
    } trig;

    trig.sine = sin(angle);
    trig.cosine = cos(angle);
    __asm {
        fld angle
        fsincos
        fstp trig.cosine
        fstp trig.sine
    }

    float new_x = trig.cosine * x - trig.sine * y;
    float new_y = trig.cosine * y;
    new_y += trig.sine * x;
    y = new_y;
    x = new_x;
    return *this;
}

Coord2D &Coord2D::Rotate(const Coord2D &source, float angle)
{
    float sine;
    float cosine;
    __asm {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }

    x = cosine * source.x - sine * source.y;
    y = cosine * source.y + sine * source.x;
    return *this;
}

Coord2D &Coord2D::Scale(float scale)
{
    x *= scale;
    y *= scale;
    return *this;
}

Coord2D &Coord2D::Set(float x, float y)
{
    this->x = x;
    this->y = y;
    return *this;
}

Coord2D &Coord2D::SetMaxVect()
{
    y = 3.4028234663852886e38f;
    x = 3.4028234663852886e38f;
    return *this;
}

Coord2D &Coord2D::SetMinVect()
{
    y = -3.4028234663852886e38f;
    x = -3.4028234663852886e38f;
    return *this;
}

Coord2D &Coord2D::SetXAxis()
{
    x = 1.0f;
    y = 0.0f;
    return *this;
}

Coord2D &Coord2D::SetYAxis()
{
    x = 0.0f;
    y = 1.0f;
    return *this;
}

Coord2D &Coord2D::SetZero()
{
    y = 0.0f;
    x = 0.0f;
    return *this;
}

Coord2D &Coord2D::Sub(const Coord2D &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Coord2D &Coord2D::Sub(const Coord3DBase &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Debug &operator<<(Debug &debug, const Coord2D &coord)
{
    debug << "(" << coord.x << ", " << coord.y << ")";
    return debug;
}

// ?forceCoord2DToAngle@@YAPAXXZ absent-from-retail
void *forceCoord2DToAngle()
{
	float (Coord2D::*function)() const = &Coord2D::toAngle;
	return *(void **)&function;
}

// ?forceCoord2DNormalize@@YAPAXXZ absent-from-retail
void *forceCoord2DNormalize()
{
	void (Coord2D::*function)() = &Coord2D::normalize;
	return *(void **)&function;
}

struct ForceCoord2DCoord2DTag {};
inline void *operator new(unsigned int, void *memory, ForceCoord2DCoord2DTag *)
{
	return memory;
}

// ?forceCoord2DCoord2D@@YAXPAXMM@Z absent-from-retail
void forceCoord2DCoord2D(void *memory, float x, float y)
{
	new (memory, (ForceCoord2DCoord2DTag *)0) Coord2D(x, y);
}

// ?forceCoord2DCopy@@YAXPAXABVCoord2D@@@Z absent-from-retail
void forceCoord2DCopy(void *memory, const Coord2D &that)
{
	new (memory, (ForceCoord2DCoord2DTag *)0) Coord2D(that);
}
