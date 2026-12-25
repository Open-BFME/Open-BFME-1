// cl: /DNDEBUG /MD /EHs-c-
// BFME's out-of-line FXList::doFXObj(fx, primary, secondary) static wrapper.
// ZH inlines `if (fx) fx->doFXObj(...)`. Retail also consults a bool member
// through ILT 0x00011F77 (body 0x0042DAA0) and skips the play when it is set.

// stlport
#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include "FXListRetail.h"

struct Coord3D;
class Matrix3D;


// Static doFXObj is emitted and verified in PropagandaTowerBehavior_doScan.cpp.

// ?doFXPos@FXList@@SAXPBV1@PBUCoord3D@@PBVMatrix3D@@M1@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in FlammableUpdateTryToIgnite.cpp.
inline __declspec(noinline) void FXList::doFXPos(const FXList *fxList, const Coord3D *position,
	const Matrix3D *transform, float speed, const Coord3D *secondary)
{
	if (fxList)
	{
		FXList *self = const_cast<FXList *>(fxList);
		if (!self->bfmeIsBlocked())
			self->doFXPos(position, transform, speed, secondary);
	}
}

// ?forceFXListDoFXPos@@YAPAXXZ absent-from-retail
void *forceFXListDoFXPos()
{
	void (*function)(const FXList *fxList, const Coord3D *position,
	const Matrix3D *transform, float speed, const Coord3D *secondary) = &FXList::doFXPos;
	return *(void **)&function;
}
