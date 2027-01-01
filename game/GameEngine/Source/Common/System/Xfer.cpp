// cl: /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "ascii_string.h"
#include "unicode_string.h"
#include "snapshot.h"
#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../../Libraries/Source/math/MathCoord2D.h"
#include "icoord.h"
#include "region.h"
#include "color.h"

Xfer::Xfer()
{
}

Xfer::~Xfer()
{
}

bool Xfer::IsLoading() const
{
    return false;
}

bool Xfer::IsStoring() const
{
    return false;
}

bool Xfer::IsCRC() const
{
    return false;
}

bool Xfer::IsLightCRC() const
{
    return false;
}

void Xfer::SkipBadBlock(Snapshot &snapshot, unsigned int size)
{
}

Xfer &Xfer::operator==(char &c)
{
    xferSlot37((const char *)0x62797465, &c, 1);
    return *this;
}

Xfer &Xfer::operator==(unsigned char &c)
{
    xferSlot37((const char *)0x75627974, &c, 1);
    return *this;
}

Xfer &Xfer::operator==(short &s)
{
    xferSlot37((const char *)0x73687274, &s, 2);
    return *this;
}

Xfer &Xfer::operator==(unsigned short &s)
{
    xferSlot37((const char *)0x75736874, &s, 2);
    return *this;
}

Xfer &Xfer::operator==(int &i)
{
    xferSlot37((const char *)'int', &i, 4);
    return *this;
}

Xfer &Xfer::operator==(unsigned int &i)
{
    xferSlot37((const char *)0x75696e74, &i, 4);
    return *this;
}

Xfer &Xfer::operator==(float &f)
{
    xferSlot37((const char *)0x7265616c, &f, 4);
    return *this;
}

Xfer &Xfer::operator==(__int64 &i)
{
    xferSlot37((const char *)'i64', &i, 8);
    return *this;
}

Xfer &Xfer::operator==(bool &b)
{
    xferSlot37((const char *)0x626f6f6c, &b, 1);
    return *this;
}

Xfer &Xfer::operator==(Snapshot &snapshot)
{
    snapshot.DoXfer(*this);
    return *this;
}

Xfer &Xfer::operator==(Coord3DBase& v)
{
    xferSlot37((const char *)'c3d', 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(ICoord3D& v)
{
    xferSlot37((const char *)0x69633364, 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(Region3D& v)
{
    xferSlot37((const char *)'r3d', 0, 0);
    xferSlot37(0, &v.x_min, 12);
    xferSlot37(0, &v.x_max, 12);
    return *this;
}

Xfer &Xfer::operator==(IRegion3D& v)
{
    xferSlot37((const char *)0x69723364, 0, 0);
    xferSlot37(0, &v.x_min, 12);
    xferSlot37(0, &v.x_max, 12);
    return *this;
}

Xfer &Xfer::operator==(Coord2D& v)
{
    xferSlot37((const char *)'c2d', 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(ICoord2D& v)
{
    xferSlot37((const char *)0x69633264, 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(Region2D& v)
{
    xferSlot37((const char *)'r2d', 0, 0);
    xferSlot37(0, &v.x_min, 8);
    xferSlot37(0, &v.x_max, 8);
    return *this;
}

Xfer &Xfer::operator==(IRegion2D& v)
{
    xferSlot37((const char *)0x69723264, 0, 0);
    xferSlot37(0, &v.x_min, 8);
    xferSlot37(0, &v.x_max, 8);
    return *this;
}

Xfer &Xfer::operator==(RealRange& v)
{
    xferSlot37((const char *)0x726e6765, 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(RGBColor& v)
{
    xferSlot37((const char *)'rgb', 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(RGBAColorReal& v)
{
    xferSlot37((const char *)0x72676272, 0, 0);
    xferSlot37(0, &v, 16);
    return *this;
}

Xfer &Xfer::operator==(RGBAColorInt& v)
{
    xferSlot37((const char *)0x72676269, 0, 0);
    xferSlot37(0, &v, 16);
    return *this;
}

void Xfer::Version1()
{
    Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    *this == v;
}
