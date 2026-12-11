// cl: -Igame/Libraries/Source/WWVegas/WWMath
#include "region.h"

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
