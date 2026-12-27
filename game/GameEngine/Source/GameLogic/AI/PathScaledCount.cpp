// cl: /MD
#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"

extern volatile const Real TheBfmeCountScaleA = 1.0f / 30.0f;
extern volatile const Real TheBfmeCountScaleB = 5.09295797f; // 16 / pi

int __stdcall bfmeScaledCount(Real first, Real second)
{
	double product = second;
	product *= TheBfmeCountScaleA;
	product *= first;
	product *= TheBfmeCountScaleB;
	second = (Real)ceil(product);

	// MSVC otherwise keeps this float-to-int conversion in SSE. The retail
	// function uses the two-instruction x87 conversion sequence.
	__asm
	{
		fld second
		fistp first
	}

	int count = *(int *)&first;
	if (count < 1)
		return 1;
	if (count > 0x80)
		return 0x80;
	return count;
}
