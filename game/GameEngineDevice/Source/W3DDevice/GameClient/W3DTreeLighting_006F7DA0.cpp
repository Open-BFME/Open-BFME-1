// cl: /Igame/Libraries/Source/WWVegas/WWLib
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"



#define Rva006F7DA0ZeroRange 0.0f
#define Rva006F7DA0One 1.0f
#define Rva006F7DA0Uint32Scale 4294967296.0f
#define Rva006F7DA0OneOver255 (1.0f / 255.0f)
#define Rva006F7DA0OneDouble 1.0
#define Rva006F7DA0Scale255 255.0f

class Vector3;




#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"

namespace GlobalData {
struct TerrainLighting {
    struct RGBColor {
        Real red;
        Real green;
        Real blue;
    } ambient;
    RGBColor diffuse;
    struct Coord3D {
        Real x;
        Real y;
        Real z;
    } lightPos;
};
}

static Real Rva006F7DA0Fabs(Real value)
{
    union {
        Real realValue;
        UnsignedInt bits;
    } converted;

    converted.realValue = value;
    converted.bits &= 0x7FFFFFFF;
    return converted.realValue;
}

// W3DFloor::doLighting: a member that never reads `this`.  The name is confirmed
// by the retail ILT order (tools/ilt_oracle.py), and the caller at 0x006F83F0
// keeps the receiver in ECX at the call.
class W3DFloor {
protected:
    UnsignedInt doLighting(const GlobalData::TerrainLighting *objectLighting,
                                             const Vector3 *emissive,
                                             UnsignedInt vertDiffuse,
                                             Real scale,
                                             UnsignedInt alpha);
};

// ?doLighting@W3DFloor@@IAEIPBUTerrainLighting@GlobalData@@PBVVector3@@IMI@Z
UnsignedInt W3DFloor::doLighting(
    const GlobalData::TerrainLighting *objectLighting,
    const Vector3 *emissive,
    UnsignedInt vertDiffuse,
    Real scale,
    UnsignedInt alpha)
{
    Real shadeR;
    Real shadeG;
    Real shadeB;
    Real shade;
    Int i;

    shadeR = objectLighting[0].ambient.red + emissive->X;
    shadeG = objectLighting[0].ambient.green + emissive->Y;
    shadeB = objectLighting[0].ambient.blue + emissive->Z;

    for (i = 0; i < 3; ++i) {
        Vector3 lightDirection(objectLighting[i].lightPos.x,
                               objectLighting[i].lightPos.y,
                               objectLighting[i].lightPos.z);
        lightDirection.Normalize();
        shade = Rva006F7DA0Fabs(-lightDirection.Z);

        if (shade > 1.0f) {
            shade = 1.0f;
        }

        shadeR += shade * objectLighting[i].diffuse.red;
        shadeG += shade * objectLighting[i].diffuse.green;
        shadeB += shade * objectLighting[i].diffuse.blue;
    }

    if (vertDiffuse != 0xFFFFFFFF) {
        shade = (Real)(vertDiffuse & 0xFF);
        shadeB *= shade / 255.0f;
        shade = (Real)((vertDiffuse >> 8) & 0xFF);
        shadeG *= shade / 255.0f;
        shade = (Real)((vertDiffuse >> 16) & 0xFF);
        shadeR *= shade / 255.0f;
    }

    shadeR *= scale;
    shadeG *= scale;
    shadeB *= scale;

    if (shadeR > 1.0) shadeR = 1.0;
    if (shadeR < 0.0f) shadeR = 0.0f;
    if (shadeG > 1.0) shadeG = 1.0;
    if (shadeG < 0.0f) shadeG = 0.0f;
    if (shadeB > 1.0) shadeB = 1.0;
    if (shadeB < 0.0f) shadeB = 0.0f;

    return (UnsignedInt)(shadeB * Rva006F7DA0Scale255)
        | ((UnsignedInt)(shadeG * Rva006F7DA0Scale255) << 8)
        | ((UnsignedInt)(shadeR * Rva006F7DA0Scale255) << 16)
        | (alpha << 24);
}
