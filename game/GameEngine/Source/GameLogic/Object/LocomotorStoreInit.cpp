// cl: /O2

// The LocomotorStore vtable identifies this one-byte init slot at retail
// 0x005D2CC0. The Zero Hour header declares init inline, so this TU gives the
// BFME body a concrete source owner without changing the shared header.
class LocomotorStore
{
public:
	virtual void init(void);
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Locomotor.cpp.
inline __declspec(noinline) void LocomotorStore::init(void)
{
}

// ?forceLocomotorStoreInit@@YAXPAVLocomotorStore@@@Z absent-from-retail
void forceLocomotorStoreInit(LocomotorStore *object)
{
	object->LocomotorStore::init();
}
