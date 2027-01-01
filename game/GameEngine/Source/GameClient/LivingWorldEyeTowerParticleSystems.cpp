// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

class ParticleSystem;
// The null-system accessor (ILT 0x00001B18 -> 0x005CFF50) is defined only as
// ?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ; its real name is unproven.
class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();
#include "../../Include/Common/ScalarTypes.h"

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	TrackingPtr<ParticleSystem> getSlave();
};
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator Bool() const
	{
		return m_obj != 0;
	}

	ParticleSystem *operator->() const
	{
		if( !m_obj )
			return (ParticleSystem *)bfmeNullSystemZA();
		return (ParticleSystem *)m_obj;
	}

};

class ParticleSystem : public FXParticleSystem::ParticleSystem
{
public:
	void start();
	void stop();
};

class LivingWorldEyeTower
{
public:
	void startParticleSystems();
	void stopParticleSystems();

private:
	unsigned char m_unmodelled00[ 0x14 ];
	ParticleSystemHandle m_particleSystem;
};

// ?startParticleSystems@LivingWorldEyeTower@@QAEXXZ
void LivingWorldEyeTower::startParticleSystems()
{
	if( m_particleSystem )
	{
		m_particleSystem->start();
		if( (const ParticleSystemHandle &)m_particleSystem->getSlave() )
			( (const ParticleSystemHandle &)m_particleSystem->getSlave() )->start();
	}
}

// ?stopParticleSystems@LivingWorldEyeTower@@QAEXXZ
void LivingWorldEyeTower::stopParticleSystems()
{
	if( m_particleSystem )
	{
		if( (const ParticleSystemHandle &)m_particleSystem->getSlave() )
			( (const ParticleSystemHandle &)m_particleSystem->getSlave() )->stop();
		m_particleSystem->stop();
	}
}

