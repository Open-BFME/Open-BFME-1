// cl: /Igame/GameEngine/Source/Common
#include "../WWVegas/WWMath/coord3d.h"

#include "debug.h"
#include <math.h>

// Coord3DBase::operator= (0x007E5960, 29 bytes) is an inline header member in
// retail: nine TUs emit it as a pick-any COMDAT.  An out-of-line copy here was
// an exclusive duplicate; its row lives with an inline emitter
// (Common/System/BuildAssistant_buildTiledLocations.cpp).  The same holds for
// eleven Coord3D members (operator*, operator-=, Add, GetLength,
// GetLengthSqrd2D, Normalize, normalize, Scale, both Sub, equals): each row
// lives with a retail-verified inline COMDAT emitter.  GetLength2D stays here
// as an inline definition (Normalize2D inlines it).
//
// operator+=(const Coord3DBase &) joins them: retail 0x00148730 (33 bytes) is
// the same three-add pick-any body that the inline definitions emit, and an
// exclusive out-of-line copy here made the link keep a strong definition ahead
// of three identical COMDATs (the `duplicates` blocker on
// AI/AIAttackApproachTargetState_updateInternal.cpp).  Its row now lives with
// that inline emitter; nothing here defines it.

Coord3D::Coord3D(const Coord2D &that)
{
    x = that.x;
    y = that.y;
    z = 0.0f;
}

// The inline __declspec(noinline) members of this file have pick-any copies
// with the same bytes in the files that see them as header inlines.
inline __declspec(noinline) Coord3D::Coord3D(const Coord3DBase &that)
{
    x = that.x;
    y = that.y;
    z = that.z;
}

Coord3D::Coord3D(int x, int y, int z)
{
    this->x = (float)x;
    this->y = (float)y;
    this->z = (float)z;
}

Coord3D &Coord3D::operator=(const Coord2D &that)
{
    x = that.x;
    y = that.y;
    z = 0.0f;
    return *this;
}

Coord3D &Coord3D::operator=(const Coord2DBase &that)
{
    x = that.x;
    y = that.y;
    z = 0.0f;
    return *this;
}

Coord3D &Coord3D::operator=(const Coord3DBase &that)
{
    x = that.x;
    y = that.y;
    z = that.z;
    return *this;
}

bool Coord3D::operator==(const Coord3D &that) const
{
    return x == that.x && y == that.y && z == that.z;
}

float Coord3D::operator*(const Coord2D &that) const
{
    return x * that.x + y * that.y;
}

inline __declspec(noinline) Coord3D &Coord3D::operator*=(float scale)
{
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
}

Coord3D &Coord3D::operator/=(float divisor)
{
    float scale = 1.0f / divisor;
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
}

Coord3D &Coord3D::operator+=(const Coord2D &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord3D &Coord3D::operator-=(const Coord2D &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Coord3D &Coord3D::Add(const Coord2D &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord3D &Coord3D::Add(const Coord2D &left, const Coord3DBase &right)
{
    x = left.x + right.x;
    y = left.y + right.y;
    z = right.z;
    return *this;
}

Coord3D &Coord3D::Add(const Coord3DBase &left, const Coord2D &right)
{
    x = left.x + right.x;
    y = left.y + right.y;
    z = left.z;
    return *this;
}

Coord3D &Coord3D::Add(const Coord3DBase &left, const Coord3DBase &right)
{
    x = left.x + right.x;
    y = left.y + right.y;
    z = left.z + right.z;
    return *this;
}

Coord3D &Coord3D::Add2D(const Coord3DBase &that)
{
    x += that.x;
    y += that.y;
    return *this;
}

Coord3D &Coord3D::Add2D(const Coord3DBase &left, const Coord3DBase &right)
{
    x = left.x + right.x;
    y = left.y + right.y;
    return *this;
}

// Inline here so Normalize2D inlines it as retail does; the row stays here
// as a pick-any COMDAT, which this TU still emits.
inline float Coord3D::GetLength2D() const
{
    float x_value = x;
    float y_value = y;

    return (float)sqrt(x_value * x_value + y_value * y_value);
}

static const float length_estimate_factor = 0.25f;
static const float one = 1.0f;
static const float zero_value = 0.0f;

float Coord3D::Normalize2D()
{
    float len = GetLength2D();
    float scale = one / len;
    x *= scale;
    y *= scale;
    return len;
}

inline __declspec(noinline) float Coord3D::GetLengthEstimate2D() const
{
    float ax = fabs(x);
    float ay = fabs(y);
    if (ax > ay) {
        return ax + 0.25f * ay;
    }
    return ay + 0.25f * ax;
}

static __forceinline float estimateLength2D(float a, float b)
{
    if (a > b)
        return a + length_estimate_factor * b;
    return b + length_estimate_factor * a;
}

static __forceinline float estimateLength3D(const Coord3D &coord)
{
    float ax = fabs(coord.x);
    float ay = fabs(coord.y);
    float xy = estimateLength2D(ax, ay);
    float az = fabs(coord.z);
    if (xy > az)
        return estimateLength2D(ax, ay) + length_estimate_factor * az;
    return az + length_estimate_factor * estimateLength2D(ax, ay);
}

inline __declspec(noinline) float Coord3D::GetLengthEstimate() const
{
    return estimateLength3D(*this);
}

float Coord3D::lengthEstimate() const
{
    return estimateLength3D(*this);
}

float Coord3D::GetLengthSqrd() const
{
    float x_value = x;
    float y_value = y;
    float z_value = z;

    return x_value * x_value + y_value * y_value + z_value * z_value;
}

bool Coord3D::IsExactlyEqualTo(const Coord3D &that) const
{
    return x == that.x && y == that.y && z == that.z;
}

Coord3D &Coord3D::Negate()
{
    x = -x;
    y = -y;
    z = -z;
    return *this;
}

Coord3D &Coord3D::Scale(const Coord3DBase &that, float scale)
{
    x = that.x * scale;
    y = that.y * scale;
    z = that.z * scale;
    return *this;
}

Coord3D &Coord3D::Scale2D(float scale)
{
    x *= scale;
    y *= scale;
    return *this;
}

Coord3D &Coord3D::Scale2D(const Coord3DBase &that, float scale)
{
    x = that.x * scale;
    y = that.y * scale;
    return *this;
}

Coord3D &Coord3D::Set(float x, float y, float z)
{
    this->x = x;
    this->y = y;
    this->z = z;
    return *this;
}

Coord3D &Coord3D::Set2D(float x, float y)
{
    this->x = x;
    this->y = y;
    return *this;
}

Coord3D &Coord3D::SetMaxVect()
{
    ((unsigned int *)this)[2] = 0x7f7fffff;
    ((unsigned int *)this)[1] = 0x7f7fffff;
    ((unsigned int *)this)[0] = 0x7f7fffff;
    return *this;
}

Coord3D &Coord3D::SetMinVect()
{
    ((unsigned int *)this)[2] = 0xff7fffff;
    ((unsigned int *)this)[1] = 0xff7fffff;
    ((unsigned int *)this)[0] = 0xff7fffff;
    return *this;
}

Coord3D &Coord3D::SetXAxis()
{
    unsigned int zero = 0;

    ((unsigned int *)this)[0] = 0x3f800000;
    ((unsigned int *)this)[1] = zero;
    ((unsigned int *)this)[2] = zero;
    return *this;
}

Coord3D &Coord3D::SetYAxis()
{
    x = 0.0f;
    y = 1.0f;
    z = 0.0f;
    return *this;
}

Coord3D &Coord3D::SetZAxis()
{
    x = 0.0f;
    y = 0.0f;
    z = 1.0f;
    return *this;
}

// inline: the files that see the header's in-class set() emit the same 23
// bytes as a pick-any copy, and a strong definition here would collide.
inline __declspec(noinline) void Coord3D::set(float x, float y, float z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}


void Coord3D::set(const Coord3DBase *that)
{
    x = that->x;
    y = that->y;
    z = that->z;
}

inline __declspec(noinline) void Coord3D::sub(const Coord3DBase *that)
{
    x -= that->x;
    y -= that->y;
    z -= that->z;
}

void Coord3D::crossProduct(const Coord3D *left, const Coord3D *right, Coord3D *result)
{
    result->x = left->y * right->z - left->z * right->y;
    result->y = left->z * right->x - left->x * right->z;
    result->z = left->x * right->y - left->y * right->x;
}

Coord3D &Coord3D::CrossProduct(const Coord3DBase &left, const Coord3DBase &right)
{
    // Preserve the original x87 load order for the two shared operands.
    x = left.y * right.z - left.z * *(const volatile float *)&right.y;
    y = left.z * *(const volatile float *)&right.x - left.x * right.z;
    z = left.x * right.y - left.y * right.x;
    return *this;
}

Coord3D &Coord3D::SetZero()
{
    ((unsigned int *)this)[2] = 0;
    ((unsigned int *)this)[1] = 0;
    ((unsigned int *)this)[0] = 0;
    return *this;
}

Coord3D &Coord3D::Sub(const Coord2D &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

Coord3D &Coord3D::Sub(const Coord2D &left, const Coord3DBase &right)
{
    x = left.x - right.x;
    y = left.y - right.y;
    z = -right.z;
    return *this;
}

Coord3D &Coord3D::Sub(const Coord3DBase &left, const Coord2D &right)
{
    x = left.x - right.x;
    y = left.y - right.y;
    z = left.z;
    return *this;
}

// Coord3D::Sub2D(const Coord3DBase &) (0x007E5E10, 24 bytes) is a header inline in
// retail, emitted as a pick-any COMDAT; an out-of-line copy here was an
// exclusive duplicate. Its row lives with an inline emitter
// (GameLogic/AI/AIAttackMeleeApproachState_computePath.cpp).

Coord3D &Coord3D::Sub2D(const Coord3DBase &left, const Coord3DBase &right)
{
    x = left.x - right.x;
    y = left.y - right.y;
    return *this;
}

Debug &operator<<(Debug &debug, const Coord3D &coord)
{
    debug << "(" << coord.x << ", " << coord.y << ", " << coord.z << ")";
    return debug;
}

// These emit the pick-any copies above that nothing else in this file needs.
// ?forceCoord3DSetXYZ@@YAPAXXZ absent-from-retail
void *forceCoord3DSetXYZ()
{
    void (Coord3D::*function)(float, float, float) = &Coord3D::set;
    return *(void **)&function;
}
// ?forceCoord3DSub@@YAPAXXZ absent-from-retail
void *forceCoord3DSub()
{
    void (Coord3D::*function)(const Coord3DBase *) = &Coord3D::sub;
    return *(void **)&function;
}
// ?forceCoord3DScale@@YAPAXXZ absent-from-retail
void *forceCoord3DScale()
{
    Coord3D &(Coord3D::*function)(float) = &Coord3D::operator*=;
    return *(void **)&function;
}
// ?forceCoord3DLengthEstimate@@YAPAXXZ absent-from-retail
void *forceCoord3DLengthEstimate()
{
    float (Coord3D::*function)() const = &Coord3D::GetLengthEstimate;
    return *(void **)&function;
}
// ?forceCoord3DLengthEstimate2D@@YAPAXXZ absent-from-retail
void *forceCoord3DLengthEstimate2D()
{
    float (Coord3D::*function)() const = &Coord3D::GetLengthEstimate2D;
    return *(void **)&function;
}
// ?forceCoord3DFromBase@@YAXPAUCoord3D@@ABUCoord3DBase@@@Z absent-from-retail
void forceCoord3DFromBase(Coord3D *out, const Coord3DBase &that)
{
    *out = Coord3D(that);
}
