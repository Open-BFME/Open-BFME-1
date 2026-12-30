// cl: /Igame/GameEngine/Source/Common
#include "../WWVegas/WWMath/icoord.h"

#include "debug.h"
#include <math.h>

ICoord2DBase &ICoord2DBase::operator=(const ICoord2DBase &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

// ICoord2D::ICoord2D() (0x00083360, 3 bytes) is an inline header ctor in
// retail: eight TUs emit it as a pick-any COMDAT.  An out-of-line copy here
// was an exclusive duplicate; its row lives with an inline emitter
// (W3DDevice/GameClient/GUI/Gadget/W3DGadgetTextEntryDraw.cpp).

// Pick-any like the copy that Rva005B5E50Translate.cpp compiles for its own use.
inline __declspec(noinline) ICoord2D::ICoord2D(const ICoord2DBase &that)
{
    x = that.x;
    y = that.y;
}

ICoord2D::ICoord2D(int x, int y)
{
    this->x = x;
    this->y = y;
}

ICoord2D &ICoord2D::operator=(const ICoord2D &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

inline __declspec(noinline) ICoord2D &ICoord2D::operator=(const ICoord2DBase &that)
{
    x = that.x;
    y = that.y;
    return *this;
}

bool ICoord2D::operator==(const ICoord2DBase &that) const
{
    return x == that.x && y == that.y;
}

bool ICoord2D::operator!=(const ICoord2DBase &that) const
{
    return x != that.x || y != that.y;
}

ICoord3D::ICoord3D()
{
}

ICoord3D::ICoord3D(int x, int y, int z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

ICoord3D &ICoord3D::operator=(const ICoord3D &that)
{
    struct Raw {
        int x;
        int y;
        int z;
    };
    *(Raw *)this = *(const Raw *)&that;
    return *this;
}

int ICoord3D::length() const
{
    return (int)sqrt((double)(x * x + y * y + z * z));
}

void ICoord3D::zero()
{
    x = 0;
    y = 0;
    z = 0;
}

Debug &operator<<(Debug &debug, const ICoord2DBase &coord)
{
    debug << "(" << coord.x << ", " << coord.y << ")";
    return debug;
}

Debug &operator<<(Debug &debug, const ICoord3D &coord)
{
    debug << "(" << coord.x << ", " << coord.y << ", " << coord.z << ")";
    return debug;
}

// ?forceICoord2DFromBase@@YAXAAUICoord2D@@ABUICoord2DBase@@@Z absent-from-retail
// Emits the two pick-any bodies above for the link.
void forceICoord2DFromBase(ICoord2D &out, const ICoord2DBase &that)
{
    ICoord2D copy(that);
    out = that;
}
