// cl: /O2
// Open-BFME: SubsystemInterface::postProcessLoad, retail 0x00067930
// (1 byte).  This inherited no-op occupies slot 3 in the BFME subsystem
// vtables, including ParticleSystemManager and W3DParticleSystemManager.

class SubsystemInterface
{
public:
	virtual void postProcessLoad();
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in ActionManager.cpp,
// Anim2D.cpp,
// Armor.cpp,
// others.
inline __declspec(noinline) void SubsystemInterface::postProcessLoad()
{
}

// ?forceSubsystemInterfacePostProcessLoad@@YAXPAVSubsystemInterface@@@Z absent-from-retail
void forceSubsystemInterfacePostProcessLoad(SubsystemInterface *object)
{
	object->SubsystemInterface::postProcessLoad();
}
