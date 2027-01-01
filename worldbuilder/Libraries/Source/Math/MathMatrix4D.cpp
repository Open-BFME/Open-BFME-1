// cl: /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
#include "../../../../game/Libraries/Source/math/MathMatrix4D.h"

// The WorldBuilder editor links the engine statically and its Matrix4D bodies
// keep the float-literal shape: retail stores the identity entries through the
// x87 immediates fld1/fldz followed by fstp into each of the sixteen slots
// (0x00019884 is `fld1 / fstp [eax] ... fstp [eax+0x3c]`, 82 bytes). The
// BFME 1 game target's MathMatrix4D.cpp writes the same two values
// through integer aliases and matches its own image only, so the editor
// implementation lives here instead of changing the game's source.

Matrix4D &Matrix4D::SetIdentity()
{
    values[0] = 1.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    values[4] = 0.0f;
    values[5] = 1.0f;
    values[6] = 0.0f;
    values[7] = 0.0f;
    values[8] = 0.0f;
    values[9] = 0.0f;
    values[10] = 1.0f;
    values[11] = 0.0f;
    values[12] = 0.0f;
    values[13] = 0.0f;
    values[14] = 0.0f;
    values[15] = 1.0f;
    return *this;
}

// Retail 0x0001996C expands the identity inline instead of calling it, then
// copies the three Coord3D components straight into slots 3, 7 and 11
// (`mov edx, [ecx] / mov [eax+0xc], edx` for each), so the sixteen stores are
// written here rather than reached through SetIdentity().
Matrix4D &Matrix4D::Set(const Coord3D &translation)
{
    values[0] = 1.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    values[4] = 0.0f;
    values[5] = 1.0f;
    values[6] = 0.0f;
    values[7] = 0.0f;
    values[8] = 0.0f;
    values[9] = 0.0f;
    values[10] = 1.0f;
    values[11] = 0.0f;
    values[12] = 0.0f;
    values[13] = 0.0f;
    values[14] = 0.0f;
    values[15] = 1.0f;

    values[3] = translation.x;
    values[7] = translation.y;
    values[11] = translation.z;
    return *this;
}

// Retail 0x0001D4BB tests the flag first (`cmp byte [esp+4], 0`), keeps the
// this pointer, and expands the identity inline only on the true branch, so
// the false case leaves the sixteen slots untouched.
Matrix4D::Matrix4D(bool identity)
{
    if (identity) {
        values[0] = 1.0f;
        values[1] = 0.0f;
        values[2] = 0.0f;
        values[3] = 0.0f;
        values[4] = 0.0f;
        values[5] = 1.0f;
        values[6] = 0.0f;
        values[7] = 0.0f;
        values[8] = 0.0f;
        values[9] = 0.0f;
        values[10] = 1.0f;
        values[11] = 0.0f;
        values[12] = 0.0f;
        values[13] = 0.0f;
        values[14] = 0.0f;
        values[15] = 1.0f;
    }
}

// Retail 0x0001D5B1 expands the identity inline and then copies the three
// Coord3D components into slots 3, 7 and 11, the same shape as Set(Coord3D)
// at 0x0001996C but with a RET 4 epilogue.
Matrix4D::Matrix4D(const Coord3D &translation)
{
        values[0] = 1.0f;
        values[1] = 0.0f;
        values[2] = 0.0f;
        values[3] = 0.0f;
        values[4] = 0.0f;
        values[5] = 1.0f;
        values[6] = 0.0f;
        values[7] = 0.0f;
        values[8] = 0.0f;
        values[9] = 0.0f;
        values[10] = 1.0f;
        values[11] = 0.0f;
        values[12] = 0.0f;
        values[13] = 0.0f;
        values[14] = 0.0f;
        values[15] = 1.0f;

    values[3] = translation.x;
    values[7] = translation.y;
    values[11] = translation.z;
}
