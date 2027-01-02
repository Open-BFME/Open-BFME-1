// cl:
#define MATH_COORD2D_WRITTEN_OUT
#include "../../../../game/Libraries/Source/math/icoord.h"

// WorldBuilder initializes every component from the same marker, unlike
// the game's empty constructors. The editor data row ?RvaCFE3B0@@3HA
// witnesses each load at 0x0001AA54 (2D) and 0x0001B050 (3D).
extern int RvaCFE3B0;

ICoord2D::ICoord2D()
{
    x = RvaCFE3B0;
    y = RvaCFE3B0;
}

ICoord3D::ICoord3D()
{
    x = RvaCFE3B0;
    y = RvaCFE3B0;
    z = RvaCFE3B0;
}
