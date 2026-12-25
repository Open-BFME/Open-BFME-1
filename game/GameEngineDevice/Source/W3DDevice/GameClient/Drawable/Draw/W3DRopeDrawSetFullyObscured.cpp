// cl: /DNDEBUG /MD /EHsc

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
class W3DRopeDraw
{
public:
	virtual void setFullyObscuredByShroud(Bool fullyObscured);
};

// W3DRopeDraw's primary vtable slot points through ILT 0x00013D1D to
// 0x0074FFC0. Rope rendering does not retain a separate shroud state.
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in W3DRopeDraw.cpp,
// W3DRopeDrawCtor.cpp.
inline __declspec(noinline) void W3DRopeDraw::setFullyObscuredByShroud(Bool fullyObscured)
{
}

// ?forceW3DRopeDrawSetFullyObscuredByShroud@@YAXPAVW3DRopeDraw@@_N@Z absent-from-retail
void forceW3DRopeDrawSetFullyObscuredByShroud(W3DRopeDraw *object, Bool fullyObscured)
{
	object->W3DRopeDraw::setFullyObscuredByShroud(fullyObscured);
}
