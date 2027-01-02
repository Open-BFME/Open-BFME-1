// cl: -Igame/Libraries/Source/WWVegas/WWMath -Igame/GameEngine/Source/Common
#define MATH_COLOR_WRITTEN_OUT
#include "color.h"

// The game build emits RGBColor's conversions from the donor BaseType.h
// inline, inside InGameUI.cpp; the editor has one out-of-line copy per
// conversion, and this is its setter (0x0001BC2D, 73 bytes).
//
// Retail keeps the reciprocal of 255 on the x87 stack for all three
// channels - one `fld dword [0x10DC8B4]` (RVA 0x00CDC8B4, the nearest float
// to 1/255) and then three `fild [ebp+8]`/`fmul st(1)` pairs - so the
// multiplier is written as a constant expression rather than a division,
// and the channel order is red, green, blue.
void RGBColor::setFromInt(int color)
{
    red = (float)((color >> 16) & 0xff) * (1.0f / 255.0f);
    green = (float)((color >> 8) & 0xff) * (1.0f / 255.0f);
    blue = (float)(color & 0xff) * (1.0f / 255.0f);
}
