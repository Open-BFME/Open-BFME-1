// cl: /Igame/GameEngine/Source/Common
#include "../WWVegas/WWMath/region.h"

#include "debug.h"
#include "../WWVegas/WWMath/icoord.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

Debug &operator<<(Debug &debug, const Coord3D &coord);
Debug &operator<<(Debug &debug, const ICoord3D &coord);

RealRange &RealRange::operator=(const RealRange &that)
{
    min = that.min;
    max = that.max;
    return *this;
}

void RealRange::combine(RealRange &that)
{
    const float *minimum = min < that.min ? &min : &that.min;
    min = *minimum;
    _ReadWriteBarrier();

    const float *maximum = max > that.max ? &max : &that.max;
    max = *maximum;
}

bool IRegion2D::operator==(const IRegion2D &that) const
{
    return x_min == that.x_min &&
        y_min == that.y_min &&
        x_max == that.x_max &&
        y_max == that.y_max;
}

bool IRegion2D::operator!=(const IRegion2D &that) const
{
    return !(*this == that);
}

void IRegion2D::expandBy(const ICoord2D &point)
{
    if (point.x < x_min) {
        x_min = point.x;
    } else if (point.x > x_max) {
        x_max = point.x;
    }

    if (point.y < y_min) {
        y_min = point.y;
    } else if (point.y > y_max) {
        y_max = point.y;
    }
}

IRegion3D::IRegion3D()
{
}

IRegion3D &IRegion3D::operator=(const IRegion3D &that)
{
    struct IRegion3DBase {
        int x_min, y_min, z_min, x_max, y_max, z_max;
    };
    IRegion3DBase *base = (IRegion3DBase *)this;
    *base = *(IRegion3DBase *)&that;
    return *this;
}

void IRegion3D::expandBy(const ICoord3D &point)
{
    if (point.x < x_min) {
        x_min = point.x;
    } else if (point.x > x_max) {
        x_max = point.x;
    }

    if (point.y < y_min) {
        y_min = point.y;
    } else if (point.y > y_max) {
        y_max = point.y;
    }

    if (point.z < z_min) {
        z_min = point.z;
    } else if (point.z > z_max) {
        z_max = point.z;
    }
}

int IRegion3D::width() const
{
    return x_max - x_min;
}

int IRegion3D::height() const
{
    return y_max - y_min;
}

int IRegion3D::depth() const
{
    return z_max - z_min;
}

// Pick-any like the copy that Rva005B5E50Translate.cpp compiles for its own use.
inline __declspec(noinline) Region2D::Region2D()
{
}

Region2D::Region2D(const Region2D &that)
{
    x_min = that.x_min;
    y_min = that.y_min;
    x_max = that.x_max;
    y_max = that.y_max;
}

Region2D::Region2D(const Coord2D &lower_left, const Coord2D &upper_right)
{
    x_min = lower_left.x;
    y_min = lower_left.y;
    x_max = upper_right.x;
    y_max = upper_right.y;
}

inline __declspec(noinline) Region2D::~Region2D()
{
}

Region2D &Region2D::operator=(const Region2D &that)
{
    struct Region2DBase {
        float x_min, y_min, x_max, y_max;
    };
    Region2DBase *base = (Region2DBase *)this;
    *base = *(Region2DBase *)&that;
    return *this;
}

bool Region2D::IsExactlyEqualTo(const Region2D &that) const
{
    return that.x_min == x_min &&
        that.y_min == y_min &&
        that.x_max == x_max &&
        that.y_max == y_max;
}

void Region2D::expandBy(const Coord2D &point)
{
    float x = point.x;

    if (x < x_min) {
        x_min = x;
    } else if (x > x_max) {
        x_max = x;
    }

    float y = point.y;

    if (y < y_min) {
        y_min = y;
    } else if (y > y_max) {
        y_max = y;
    }
}

bool Region2D::isInside(const Coord2D &point) const
{
    return point.x > x_min &&
        point.x < x_max &&
        point.y > y_min &&
        point.y < y_max;
}

Region3D &Region3D::operator=(const Region3D &that)
{
    struct Region3DBase {
        float x_min, y_min, z_min, x_max, y_max, z_max;
    };
    Region3DBase *base = (Region3DBase *)this;
    *base = *(Region3DBase *)&that;
    return *this;
}

float Region3D::depth() const
{
    return z_max - z_min;
}

void Region3D::expandBy(const Coord3D &point)
{
    float x = point.x;

    if (x < x_min) {
        x_min = x;
    } else if (x > x_max) {
        x_max = x;
    }

    float y = point.y;

    if (y < y_min) {
        y_min = y;
    } else if (y > y_max) {
        y_max = y;
    }

    float z = point.z;

    if (z < z_min) {
        z_min = z;
    } else if (z > z_max) {
        z_max = z;
    }
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in BuildAssistant_isLocationLegalToBuild.cpp.
inline __declspec(noinline) bool Region3D::isInRegionNoZ(const Coord3D *point) const
{
    return x_min < point->x &&
        point->x < x_max &&
        y_min < point->y &&
        point->y < y_max;
}

bool Region3D::isInRegionWithZ(const Coord3D *point) const
{
    return x_min < point->x &&
        point->x < x_max &&
        y_min < point->y &&
        point->y < y_max &&
        z_min < point->z &&
        point->z < z_max;
}

Debug &operator<<(Debug &debug, const Region3D &region)
{
    debug << *(const Coord3D *)&region.x_min << " - " << *(const Coord3D *)&region.x_max;
    return debug;
}

Debug &operator<<(Debug &debug, const IRegion3D &region)
{
    debug << *(const ICoord3D *)&region.x_min << " - " << *(const ICoord3D *)&region.x_max;
    return debug;
}

class Debug;

Debug &operator<<(Debug &debug, const Region2D &region)
{
    debug << "(" << region.x_min << ", " << region.y_min << ")";
    debug << " - " << "(" << region.x_max << ", " << region.y_max << ")";
    return debug;
}

class Debug;

Debug &operator<<(Debug &debug, const IRegion2D &region)
{
    debug << "(" << region.x_min << ", " << region.y_min << ")";
    debug << " - " << "(" << region.x_max << ", " << region.y_max << ")";
    return debug;
}

class Debug;

Debug &operator<<(Debug &debug, const RealRange &range)
{
    debug << "[" << range.min << ", " << range.max << "]";
    return debug;
}

// ?forceRegion2DDefault@@YAXXZ absent-from-retail
// Emits the pick-any constructor and destructor above for the link.
void forceRegion2DDefault() { Region2D region; }

// ?forceRegion3DIsInRegionNoZ@@YAPAXXZ absent-from-retail
void *forceRegion3DIsInRegionNoZ()
{
	bool (Region3D::*function)(const Coord3D *point) const = &Region3D::isInRegionNoZ;
	return *(void **)&function;
}
