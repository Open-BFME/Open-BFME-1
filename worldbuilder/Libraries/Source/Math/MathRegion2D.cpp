// cl: -Igame/Libraries/Source/WWVegas/WWMath -Igame/GameEngine/Source/Common
#include "region.h"

#include "debug.h"

Debug &operator<<(Debug &debug, const Coord2D &coord);

Debug &operator<<(Debug &debug, const Region2D &region)
{
    debug << *(const Coord2D *)&region.x_min << " - " << *(const Coord2D *)&region.x_max;
    return debug;
}
