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
