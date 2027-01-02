#pragma once

#ifndef MATH_ICOORD_EXPORT
#define MATH_ICOORD_EXPORT
#endif

struct ICoord2DBase {
    ICoord2DBase &operator=(const ICoord2DBase &that);

    int x;
    int y;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct ICoord2D : public ICoord2DBase {
#ifdef MATH_COORD2D_WRITTEN_OUT
    ICoord2D();
#else
    ICoord2D() {}
#endif
    ICoord2D(const ICoord2DBase &that);
    ICoord2D(int x, int y);

    ICoord2D &operator=(const ICoord2D &that);
    ICoord2D &operator=(const ICoord2DBase &that);
    MATH_ICOORD_EXPORT bool operator==(const ICoord2DBase &that) const;
    MATH_ICOORD_EXPORT bool operator!=(const ICoord2DBase &that) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct ICoord3D {
    ICoord3D();
    ICoord3D(int x, int y, int z);

    ICoord3D &operator=(const ICoord3D &that);

    MATH_ICOORD_EXPORT int length() const;
    void zero();

    int x;
    int y;
    int z;
};
