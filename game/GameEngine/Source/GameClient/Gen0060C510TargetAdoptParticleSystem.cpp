// ?adoptParticleSystem@Gen0060C510Target@@QAEXPAVBfmeParticleSystemHandle@@@Z
// The Living World manager passes the newly created BFME particle handle to
// this target method at retail 0x00610D60. The target keeps its handle at
// +0x14 and caches the adopted system ID at +0x20.

typedef unsigned int ParticleSystemID;

class ParticleSystem
{
public:
	unsigned char m_beforeSystemID[0xac];
	ParticleSystemID m_systemID;

};

// The null-system accessor (ILT 0x00001B18 -> 0x005CFF50) is defined only as
// ?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ; its real name is unproven.
class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();

extern "C" void __cdecl __identifier("??4?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@QAEAAV0@ABV0@@Z")();
#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
};
}

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator bool() const
	{
		return m_obj != 0;
	}

	// 0x005C21D0 is ledgered as ??4?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@QAEAAV0@ABV0@@Z; call it by that defined name.
	ParticleSystemHandle &operator=(const ParticleSystemHandle &that) throw()
	{
		union { void (__cdecl *symbol)(); ParticleSystemHandle &(ParticleSystemHandle::*member)(const ParticleSystemHandle &); } c;
		c.symbol = &__identifier("??4?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@QAEAAV0@ABV0@@Z");
		return (this->*c.member)(that);
	}

	ParticleSystem *operator->() const
	{
		if (m_obj == 0)
			return (ParticleSystem *)bfmeNullSystemZA();
		return (ParticleSystem *)m_obj;
	}

};

class BfmeParticleSystemHandle : public ParticleSystemHandle
{
};

class Gen0060C510Target
{
public:
	void adoptParticleSystem(BfmeParticleSystemHandle *handle);

private:
	unsigned char m_beforeParticleSystem[0x14];
	ParticleSystemHandle m_particleSystem;
	ParticleSystemID m_particleSystemID;
};

void Gen0060C510Target::adoptParticleSystem(BfmeParticleSystemHandle *handle)
{
	if (*handle)
	{
		m_particleSystem = *handle;
		m_particleSystemID = m_particleSystem->m_systemID;
	}
}
