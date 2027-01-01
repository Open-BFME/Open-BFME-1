// cl: -Igame/Libraries/Source/WWVegas/WWMath -Igame/GameEngine/Source/Common
#define MATH_COORD2D_WRITTEN_OUT
#include "region.h"
#include "icoord.h"

#include "debug.h"

Debug &operator<<(Debug &debug, const Coord2D &coord);
Debug &operator<<(Debug &debug, const ICoord2DBase &coord);

// The editor default-constructs a Coord2D from a shared .rdata dword rather
// than from an immediate zero: retail 0x00015E3E loads 0x10FE3B8 once per
// member. The dword is witnessed in targets/worldbuilder/reverse/data.csv and
// holds no zero in this image, so the body reaches it by address-derived name
// and claims nothing about its content.
extern float RvaCFE3B8;
extern int RvaCFE3B0;

Coord2D::Coord2D()
{
    x = RvaCFE3B8;
    y = RvaCFE3B8;
}

// The integer twin takes its dword from 0x10FE3B0 (0x0001AA54, four bytes
// each), the address 473 HIGHLOW sites address; it is witnessed by the data
// row ?RvaCFE3B0@@3HA for the same reason as the float one above.
ICoord2D::ICoord2D()
{
    x = RvaCFE3B0;
    y = RvaCFE3B0;
}

// Retail zeroes the four bounds out of the same shared dword, in member order
// (0x0001A380): four loads of 0x10FE3B8, each stored to the next bound.
Region2D::Region2D()
{
    x_min = RvaCFE3B8;
    y_min = RvaCFE3B8;
    x_max = RvaCFE3B8;
    y_max = RvaCFE3B8;
}

// The editor prints a Region2D's two halves through the Coord2D streamer
// instead of inlining the four coordinates the way the game build does, so
// its body is 47 bytes rather than the game row's 142. The cast spelling is
// the one game/.../WWMath/region.cpp already uses for the landed Region3D
// twin at 0x0001BFAC; the member view is unchanged.
Debug &operator<<(Debug &debug, const Region2D &region)
{
    debug << *(const Coord2D *)&region.x_min << " - " << *(const Coord2D *)&region.x_max;
    return debug;
}

// The integer twin prints the same two halves, and the editor's streamer for
// them is the ICoord2DBase overload: retail's two call sites (0x0001BE8B,
// 0x0001BEA3) both enter 0x000022ED, the export entry of
// ??6@YAAAVDebug@@AAV0@ABUICoord2DBase@@@Z.
Debug &operator<<(Debug &debug, const IRegion2D &region)
{
    debug << *(const ICoord2DBase *)&region.x_min << " - " << *(const ICoord2DBase *)&region.x_max;
    return debug;
}
