#pragma once

#include "MathCoord3D.h"
#include "icoord.h"
#include <math.h>

// WorldBuilder reports math.h lines 376-383 and 442 in these methods.
// icoord.cpp emits the exported copies for clients that call them out of line.
inline bool ICoord2D::operator==(const ICoord2DBase &that) const
{
    return x == that.x && y == that.y;
}

inline bool ICoord2D::operator!=(const ICoord2DBase &that) const
{
    return x != that.x || y != that.y;
}

inline int ICoord3D::length() const
{
    return (int)sqrt((double)(x * x + y * y + z * z));
}

// WorldBuilder names this header in the width and height assertions for
// IRegion2D, Region2D and Region3D. The scalar bounds retain the game layout.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct RealRange {
    RealRange &operator=(const RealRange &that);
    void combine(RealRange &that);

    float min;
    float max;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct IRegion2D {
    bool operator==(const IRegion2D &that) const;
    bool operator!=(const IRegion2D &that) const;

    IRegion2D &operator=(const IRegion2D &that);
    void expandBy(const ICoord2D &point);
    int width() const { return x_max - x_min; }
    int height() const { return y_max - y_min; }

    int x_min;
    int y_min;
    int x_max;
    int y_max;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct IRegion3D {
    IRegion3D();
    IRegion3D &operator=(const IRegion3D &that);

    void expandBy(const ICoord3D &point);
    int width() const;
    int height() const;
    int depth() const;

    int x_min;
    int y_min;
    int z_min;
    int x_max;
    int y_max;
    int z_max;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Region2D {
    Region2D();
    Region2D(const Region2D &that);
    Region2D(const Coord2D &lower_left, const Coord2D &upper_right);
    ~Region2D();

    Region2D &operator=(const Region2D &that);
    bool IsExactlyEqualTo(const Region2D &that) const;
    void expandBy(const Coord2D &point);
    bool isInside(const Coord2D &point) const;
    float width() const { return x_max - x_min; }
    float height() const { return y_max - y_min; }

    float x_min;
    float y_min;
    float x_max;
    float y_max;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Region3D {
    Region3D();
    Region3D(const Region3D &that);
    ~Region3D();

    Region3D &operator=(const Region3D &that);
    float width() const { return x_max - x_min; }
    float height() const { return y_max - y_min; }
    float depth() const;
    void expandBy(const Coord3D &point);
    bool isInRegionNoZ(const Coord3D *point) const;
    bool isInRegionWithZ(const Coord3D *point) const;
    void zero();

    float x_min;
    float y_min;
    float z_min;
    float x_max;
    float y_max;
    float z_max;
};

#ifndef MATH_REGION_WRITTEN_OUT
inline IRegion2D &IRegion2D::operator=(const IRegion2D &that)
{
    struct BoundsWords { int x_min, y_min, x_max, y_max; };
    *(BoundsWords *)this = *(const BoundsWords *)&that;
    return *this;
}

inline Region3D::Region3D()
{
}

inline Region3D::Region3D(const Region3D &that)
{
    x_min = that.x_min;
    y_min = that.y_min;
    z_min = that.z_min;
    x_max = that.x_max;
    y_max = that.y_max;
    z_max = that.z_max;
}

inline Region3D::~Region3D()
{
}

inline void Region3D::zero()
{
    x_min = 0.0f;
    y_min = 0.0f;
    z_min = 0.0f;
    x_max = 0.0f;
    y_max = 0.0f;
    z_max = 0.0f;
}
#endif
