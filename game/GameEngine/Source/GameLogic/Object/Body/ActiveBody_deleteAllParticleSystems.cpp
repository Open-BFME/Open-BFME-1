// cl: /DNDEBUG /MD /EHsc
// Readable conversion of ActiveBody::deleteAllParticleSystems.
// The body owns a singly-linked BodyParticleSystem list at this+0xA8.  Each
// lookup returns BFME's intrusive 12-byte particle-system handle by value;
// the handle is released at the end of every iteration.



#include "../../../../Include/Common/Enums/ParticleSystemID.h"




class ParticleSystem
{
public:
	void destroy(void);                         // ILT 0x0000E525

	unsigned char m_pad[0x98];
	class BfmeParticleSystemHandle *m_firstHandle;
	class BfmeParticleSystemHandle *m_lastHandle;
};

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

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

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	BfmeParticleSystemHandle(ParticleSystem *system = 0) : TrackingPtr<FXParticleSystem::ParticleSystem>( (FXParticleSystem::ParticleSystem *)system ) {}
	BfmeParticleSystemHandle(const BfmeParticleSystemHandle &that);
	operator bool() const { return m_obj != 0; }
};

// MemoryPoolObject::deleteInstance ultimately dispatches the virtual
// deleting destructor of the concrete BodyParticleSystem.  Only that ABI
// operation and the two list fields are relevant to this body.
class BodyParticleSystem;

class ActiveBody
{
protected:
	void deleteAllParticleSystems(void);

private:
	unsigned char m_bodyFields[0xA8];
	BodyParticleSystem *m_particleSystems;
};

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

class ParticleSystemManager
{
	friend void ActiveBody::deleteAllParticleSystems(void);

private:
};

extern ParticleSystemManager *TheParticleSystemManager;

class BodyParticleSystem
{
public:
	virtual ~BodyParticleSystem();

	ParticleSystemID m_particleSystemID;
	BodyParticleSystem *m_next;

	void deleteInstance()
	{
		delete this;
	}
};
void ActiveBody::deleteAllParticleSystems(void)
{
	BodyParticleSystem *nextBodySystem;
	ParticleSystem *particleSystem;

	while (m_particleSystems)
	{
		TrackingPtr<FXParticleSystem::ParticleSystem> found = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)m_particleSystems->m_particleSystemID );
		BfmeParticleSystemHandle &system = (BfmeParticleSystemHandle &)found;
		if (((ParticleSystem *)system.m_obj))
			((ParticleSystem *)system.m_obj)->destroy();

		nextBodySystem = m_particleSystems->m_next;
		m_particleSystems->deleteInstance();
		m_particleSystems = nextBodySystem;
	}
}
