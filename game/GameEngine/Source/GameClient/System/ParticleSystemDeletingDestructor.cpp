// cl: /O2
// Open-BFME: ParticleSystem scalar-deleting destructor wrapper,
// retail 0x005CEAB0 (30 bytes).  The vtable at 0x0110FE48 routes through
// ILT 0x00427C14 to this wrapper; its destructor callee uses ILT 0x00407CBB.
// The destructor itself is matched in ParticleSystemDestructor.cpp.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@ParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?createParticle@ParticleSystem@@MAEPAVParticle@@PBVParticleInfo@@W4ParticlePriorityType@@_N@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@ParticleSystem@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005CE3A0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@ParticleSystem@@UAE_NH@Z")() throw(...);

class ParticleSystem
{
protected:
	virtual ~ParticleSystem();

private:
	// Forcer-only constructor: emits the vftable (and so this ??_G) here
	// without a second copy of the destructor.
	explicit ParticleSystem(int) {}
	friend void forceParticleSystemDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ParticleSystem, "?loadPostProcess@ParticleSystem@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ParticleSystem, "?name@Rva005CE3A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, ParticleSystem, "?DoXfer@ParticleSystem@@UAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, ParticleSystem, "?update@ParticleSystem@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot05, ParticleSystem, "?createParticle@ParticleSystem@@MAEPAVParticle@@PBVParticleInfo@@W4ParticlePriorityType@@_N@Z" )
};

void forceParticleSystemDeletingDestructor()
{
	ParticleSystem value(0);
}
