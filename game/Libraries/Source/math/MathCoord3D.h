#pragma once

#include "MathCoord2D.h"

// Retail exports this class. BridgeBehaviorHandleObjectsOnDie.cpp defines the macro as
// dllexport, which emits every member, those the compiler generates included.
#ifndef MATH_COORD3D_EXPORT
#define MATH_COORD3D_EXPORT
#endif

struct MATH_COORD3D_EXPORT Coord3DBase {
#ifdef MATH_COORD3D_WRITTEN_OUT
    Coord3DBase &operator=(const Coord3DBase &that);

#endif
    float x;
    float y;
    float z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
class MATH_COORD3D_EXPORT Coord3D : public Coord3DBase {
public:
#ifdef MATH_COORD3D_WRITTEN_OUT
    // WorldBuilder's constructor fills in a marker that isInitialized tests. Its source writes
    // out the copies, because its verifier needs a source line for every body.
    Coord3D();
    Coord3D(const Coord3D &that);
    Coord3D(float x, float y, float z);
    Coord3D &operator=(const Coord3D &that);
#else
    Coord3D() {}
    Coord3D(const Coord3D &that) { x = that.x; y = that.y; z = that.z; }
    Coord3D(float X, float Y, float Z) { x = X; y = Y; z = Z; }
#endif
    Coord3D(const Coord2D &that);
    Coord3D(const Coord3DBase &that);
    Coord3D(int x, int y, int z);
    ~Coord3D() {}

    Coord3D &operator=(const Coord2D &that);
    Coord3D &operator=(const Coord2DBase &that);
    Coord3D &operator=(const Coord3DBase &that);
    bool operator==(const Coord3D &that) const;
    float operator*(const Coord2D &that) const;
    float operator*(const Coord3DBase &that) const;
    Coord3D &operator*=(float scale);
    Coord3D &operator/=(float divisor);
    Coord3D &operator+=(const Coord2D &that);
    Coord3D &operator+=(const Coord3DBase &that);
    Coord3D &operator-=(const Coord2D &that);
    Coord3D &operator-=(const Coord3DBase &that);

    Coord3D &Add(const Coord2D &that);
    Coord3D &Add(const Coord2D &left, const Coord3DBase &right);
    Coord3D &Add(const Coord3DBase &that);
    Coord3D &Add(const Coord3DBase &left, const Coord2D &right);
    Coord3D &Add(const Coord3DBase &left, const Coord3DBase &right);
    Coord3D &Add2D(const Coord3DBase &that);
    Coord3D &Add2D(const Coord3DBase &left, const Coord3DBase &right);
    bool equals(const Coord3DBase &that) const;
    float GetLength() const;
    float GetLength2D() const;
    float GetLengthEstimate() const;
    float GetLengthEstimate2D() const;
    float GetLengthSqrd() const;
    float GetLengthSqrd2D() const;
    bool IsExactlyEqualTo(const Coord3D &that) const;
    float length() const;
    float lengthEstimate() const;
    float lengthSqr() const;
    Coord3D &Negate();
    void normalize();
    float Normalize();
    float Normalize2D();
    Coord3D &Scale(float scale);
    Coord3D &Scale(const Coord3DBase &that, float scale);
    Coord3D &Scale2D(float scale);
    Coord3D &Scale2D(const Coord3DBase &that, float scale);
    Coord3D &Set(float x, float y, float z);
    Coord3D &Set2D(float x, float y);
    Coord3D &SetMaxVect();
    Coord3D &SetMinVect();
    Coord3D &SetXAxis();
    Coord3D &SetYAxis();
    Coord3D &SetZAxis();
    void zero();
    void add(const Coord3DBase *that);
    void scale(float scale);
    void set(float x, float y, float z);
    void set(const Coord3DBase *that);
    void sub(const Coord3DBase *that);
    static void crossProduct(const Coord3D *left, const Coord3D *right, Coord3D *result);
    Coord3D &CrossProduct(const Coord3DBase &left, const Coord3DBase &right);
    Coord3D &SetZero();
    Coord3D &Sub(const Coord2D &that);
    Coord3D &Sub(const Coord2D &left, const Coord3DBase &right);
    Coord3D &Sub(const Coord3DBase &that);
    Coord3D &Sub(const Coord3DBase &left, const Coord2D &right);
    Coord3D &Sub(const Coord3DBase &left, const Coord3DBase &right);
    Coord3D &Sub2D(const Coord3DBase &that);
    Coord3D &Sub2D(const Coord3DBase &left, const Coord3DBase &right);
};

// The editor writes its members out and calls its checked length() at 0x15066.
// Some game sources include this class inside a local type or use a
// conflicting single-precision C declaration of sqrt.
#if !defined(MATH_COORD3D_WRITTEN_OUT) && !defined(MATH_COORD3D_DECLARATIONS_ONLY)
// Declaring only sqrt avoids changing overload resolution for unrelated CRT calls.
extern "C" double __cdecl sqrt(double);

// WorldBuilder's uninitialized-coordinate checks name MathCoord3D.h.
// Keep the two length expressions in their respective retail x87 orders.
inline __declspec(noinline) float Coord3D::length() const
{
    return (float)sqrt(x * x + y * y + z * z);
}

inline float Coord3D::lengthSqr() const
{
    return z * z + y * y + x * x;
}

inline void Coord3D::add(const Coord3DBase *that)
{
    x += that->x;
    y += that->y;
    z += that->z;
}

inline void Coord3D::scale(float scale)
{
    x *= scale;
    y *= scale;
    z *= scale;
}

inline bool Coord3D::equals(const Coord3DBase &that) const
{
    return x == that.x && y == that.y && z == that.z;
}

inline float Coord3D::GetLength() const
{
    float xv = x;
    float yv = y;
    float zv = z;
    return (float)sqrt(xv * xv + yv * yv + zv * zv);
}

inline float Coord3D::GetLengthSqrd2D() const
{
    float xv = x;
    float yv = y;
    return xv * xv + yv * yv;
}

inline Coord3D &Coord3D::operator+=(const Coord3DBase &that)
{
    x += that.x;
    y += that.y;
    z += that.z;
    return *this;
}

#ifdef MATH_COORD3D_FORCE_SUB_ASSIGN
__forceinline
#else
inline
#endif
Coord3D &Coord3D::operator-=(const Coord3DBase &that)
{
    x -= that.x;
    y -= that.y;
    z -= that.z;
    return *this;
}

inline float Coord3D::operator*(const Coord3DBase &that) const
{
    return x * that.x + y * that.y + z * that.z;
}

inline Coord3D &Coord3D::Add(const Coord3DBase &that)
{
    x += that.x;
    y += that.y;
    z += that.z;
    return *this;
}

inline Coord3D &Coord3D::Sub(const Coord3DBase &that)
{
    x -= that.x;
    y -= that.y;
    z -= that.z;
    return *this;
}

inline Coord3D &Coord3D::Sub(const Coord3DBase &left, const Coord3DBase &right)
{
    x = left.x - right.x;
    y = left.y - right.y;
    z = left.z - right.z;
    return *this;
}

inline Coord3D &Coord3D::Scale(float scale)
{
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
}

inline float Coord3D::Normalize()
{
    float len = GetLength();
    float factor = 1.0f / len;
    x *= factor;
    y *= factor;
    z *= factor;
    return len;
}

inline Coord3D &Coord3D::Sub2D(const Coord3DBase &that)
{
    x -= that.x;
    y -= that.y;
    return *this;
}

inline void Coord3D::zero()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}

// The game computes the length here. The editor calls its checked length().
#ifdef MATH_COORD3D_FORCE_NORMALIZE
__forceinline
#else
inline __declspec(noinline)
#endif
void Coord3D::normalize()
{
    float len = (float)sqrt(x * x + y * y + z * z);
    if (len != 0.0f) {
        float scale = 1.0f / len;
        x *= scale;
        y *= scale;
        z *= scale;
    }
}
#endif
