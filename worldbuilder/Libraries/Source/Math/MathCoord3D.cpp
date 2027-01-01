// cl: /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common
#define MATH_COORD3D_WRITTEN_OUT
#include "../../../../game/Libraries/Source/math/MathCoord3D.h"
#include "icoord.h"

#include <float.h>

// The editor default-constructs a Coord3D out of the shared .rdata dword
// 0x10FE3B8 rather than out of an immediate zero: retail 0x0014FC5 loads it
// once per member, in member order. The dword is witnessed in
// targets/worldbuilder/reverse/data.csv and holds no zero in this image, so
// the body reaches it by address-derived name and claims nothing about its
// content.
extern float RvaCFE3B8;

// The integer twin reads the shared dword 0x10FE3B0 instead (retail
// 0x0001B050, three loads, one per int member); ?RvaCFE3B0@@3HA witnesses it
// with the same no-claim-about-content contract as its float neighbour.
extern int RvaCFE3B0;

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

Coord3D::Coord3D()
{
    x = RvaCFE3B8;
    y = RvaCFE3B8;
    z = RvaCFE3B8;
}

ICoord3D::ICoord3D()
{
    x = RvaCFE3B0;
    y = RvaCFE3B0;
    z = RvaCFE3B0;
}

// The editor's normalize (0x00015481, 55 bytes) is the donor's own spelling:
// the length is taken out of line, a zero length returns early through a
// separate `fstp st(0); pop esi; ret` tail that sits *after* the main path's
// RET, and the non-zero path multiplies by 1/len. The extent is therefore 55
// bytes and not the 51 a first-RET linear sweep reports: the early-out branch
// targets 0x000154B4, past the main RET at 0x000154B3.
void Coord3D::normalize()
{
    float len = length();
    if (len != 0.0f) {
        float scale = 1.0f / len;
        x *= scale;
        y *= scale;
        z *= scale;
    }
}
