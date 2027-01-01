// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeStartERU@BfmeThingERU@@QAEXXZ=?j_00013075@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeStopERU@BfmeThingERU@@QAEXXZ=?destroy@ParticleSystem@@QAEXXZ")
// Retail's global at 0x012F64BC is ParticleSystemManager *TheParticleSystemManager;
// EA's class is the one in FXParticleSystem, so the pointer is cast to it at the use.
class ParticleSystemManager;

class BfmeThingERU
{
public:
	void bfmeStartERU();
	void bfmeStopERU();
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline BfmeThingERU * bfmeDefaultERU()
{
    typedef BfmeThingERU * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

class BfmeHandleERU
{
public:
	~BfmeHandleERU() throw();

	BfmeThingERU *m_bfmePtrERU;
	unsigned char m_bfmeTailERU[8];
};

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

namespace FXParticleSystem
{
enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> findParticleSystem( ParticleSystemID id );
};
}

extern ParticleSystemManager *TheParticleSystemManager;

class BfmeHostERU
{
public:
	void bfmeClearERU();

	unsigned char m_bfmeHeadERU[4];
	int m_bfmeIdERU;
	char m_bfmeActiveERU;
};

void BfmeHostERU::bfmeClearERU()
{
	int id = m_bfmeIdERU;

	if (id != 0 && m_bfmeActiveERU != 0)
	{
		TrackingPtr<FXParticleSystem::ParticleSystem> found = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)id );
		BfmeHandleERU &handle = (BfmeHandleERU &)found;

		if (handle.m_bfmePtrERU != 0)
		{
			handle.m_bfmePtrERU->bfmeStartERU();

			BfmeThingERU *thing = handle.m_bfmePtrERU;

			if (thing == 0)
				thing = bfmeDefaultERU();

			thing->bfmeStopERU();
		}
	}

	m_bfmeIdERU = 0;
}
