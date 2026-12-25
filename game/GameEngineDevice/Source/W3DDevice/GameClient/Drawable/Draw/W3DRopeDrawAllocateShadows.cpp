// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
class W3DRopeDraw
{
public:
	virtual void allocateShadows();
};

// W3DRopeDraw's primary vtable slot points through ILT 0x0000C987 to
// 0x0075A570. Rope lines have no shadow resources to allocate.
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in W3DRopeDraw.cpp,
// W3DRopeDrawCtor.cpp.
inline __declspec(noinline) void W3DRopeDraw::allocateShadows()
{
}

// ?forceW3DRopeDrawAllocateShadows@@YAXPAVW3DRopeDraw@@@Z absent-from-retail
void forceW3DRopeDrawAllocateShadows(W3DRopeDraw *object)
{
	object->W3DRopeDraw::allocateShadows();
}
