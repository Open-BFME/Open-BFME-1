// cl: /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common
#include "coord3d.h"

#include <float.h>

// The WorldBuilder editor links the engine statically and its Coord3D setters
// keep the float-literal shape: retail stores the constants with the x87
// immediate loads fld1/fldz (0x00019803 SetXAxis, 0x0001986C SetZero), while the
// BFME 1 game target's coord3d.cpp stores the same values through integer
// aliases and matches its own image only. This divergence is real, so the
// editor implementation lives here instead of changing the game's source.

Coord3D &Coord3D::SetXAxis()
{
    x = 1.0f;
    y = 0.0f;
    z = 0.0f;
    return *this;
}

// Retail stores z, then y, then x (0x0001986C), the reverse of the member
// order, so the assignments are written in that order.
Coord3D &Coord3D::SetZero()
{
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
    return *this;
}

// Retail loads the shared +-FLT_MAX pool entry once and stores it to z, y and
// x (0x00019842 SetMinVect, 0x00019857 SetMaxVect); the data rows in
// targets/worldbuilder/reverse/data.csv carry those two .rdata dwords.
Coord3D &Coord3D::SetMinVect()
{
    z = -FLT_MAX;
    y = -FLT_MAX;
    x = -FLT_MAX;
    return *this;
}

Coord3D &Coord3D::SetMaxVect()
{
    z = FLT_MAX;
    y = FLT_MAX;
    x = FLT_MAX;
    return *this;
}

// Retail copies the twelve bytes as three movsd at 0x00015DDD, the compiler's
// own block copy rather than three separate stores; naming the block keeps that
// shape.
struct Coord3DBlock {
    float value[3];
};

Coord3D &Coord3D::operator=(const Coord3D &that)
{
    *(Coord3DBlock *)this = *(const Coord3DBlock *)&that;
    return *this;
}

// The base struct's own copy assignment (0x00014F3B) is the same twelve-byte
// block copy.
Coord3DBase &Coord3DBase::operator=(const Coord3DBase &that)
{
    *(Coord3DBlock *)this = *(const Coord3DBlock *)&that;
    return *this;
}


// Retail stores the three zeros in member order (0x000156C9): fldz/fstp to
// +0, +4 and +8, the forward order SetZero above does not use.
void Coord3D::zero()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}

// The two constructors are emitted here as well: the game rows live with the
// inline emitters that instantiate them (ActionManagerCanDoSpecialPower.cpp and
// ParticleSystemComputeParticleVelocity.cpp), while the editor's copies are the
// same three member copies.
Coord3D::Coord3D(const Coord3D &that)
{
    x = that.x;
    y = that.y;
    z = that.z;
}

Coord3D::Coord3D(float x, float y, float z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}
