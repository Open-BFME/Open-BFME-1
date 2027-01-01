// cl: -Igame/Libraries/Source/WWVegas/WWMath
#define MATH_REGION_WRITTEN_OUT
#include "region.h"

// Retail zeroes the six bounds in member order (0x0001B48E): six fldz/fstp
// pairs to +0 .. +0x14.
void Region3D::zero()
{
    x_min = 0.0f;
    y_min = 0.0f;
    z_min = 0.0f;
    x_max = 0.0f;
    y_max = 0.0f;
    z_max = 0.0f;
}

// IRegion2D's copy assignment is the compiler's sixteen-byte block copy - four
// movsd, ret 4 at 0x0001B039 - the same shape as the landed Coord3D operator=.
struct IRegion2DBlock {
    int value[4];
};

IRegion2D &IRegion2D::operator=(const IRegion2D &that)
{
    *(IRegion2DBlock *)this = *(const IRegion2DBlock *)&that;
    return *this;
}

// The game row for this body lives in taintmanager_impl.cpp, the TU that
// instantiates the inline copy constructor; the editor's own copy is here.
Region3D::Region3D(const Region3D &that)
{
    x_min = that.x_min;
    y_min = that.y_min;
    z_min = that.z_min;
    x_max = that.x_max;
    y_max = that.y_max;
    z_max = that.z_max;
}
