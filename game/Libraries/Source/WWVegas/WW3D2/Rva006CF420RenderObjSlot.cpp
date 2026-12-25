// cl: /O2 /DNDEBUG /MD

// RenderObjClass slot 40 is an empty virtual method in the BFME vtable.
// Keep this body in a focused TU because rendobj.h already defines the slot
// inline for the shared class implementation.
class RenderObjClass
{
public:
    virtual void _bfme_ro_v40(void);
};

// ?_bfme_ro_v40@RenderObjClass@@UAEXXZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in Animatable3DObjClassCopyConstructorThunk.cpp,
// FlatHeightMap.cpp,
// HLodDestructorNothrow.cpp,
// others.
inline __declspec(noinline) void RenderObjClass::_bfme_ro_v40(void)
{
}

// ?forceRenderObjClass_bfme_ro_v40@@YAXPAVRenderObjClass@@@Z absent-from-retail
void forceRenderObjClass_bfme_ro_v40(RenderObjClass *object)
{
	object->RenderObjClass::_bfme_ro_v40();
}
