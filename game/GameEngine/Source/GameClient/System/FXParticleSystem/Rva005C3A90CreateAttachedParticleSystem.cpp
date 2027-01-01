// cl: /DNDEBUG /MD /EHsc
// Retail 0x005C3A90, 119 bytes through RET 12. The thunk table confirms the
// name in FXParticleSystem; see identity_evidence/templates-trackingptr.md. It does not
// use the manager that it is called on.
// Factory ABI and nullable handle: W3DTankDrawCreateEmitters.cpp (0x0077EC40).
// System ID +0xAC: ParticleSystemDestructor.cpp and ParticleSystemSetMaster.cpp.
// Object +0x74 and attached-object ID +0xB8: BFME layout witnesses.

class ParticleSystemTemplate;

class Object
{
public:
	unsigned char m_beforeID[0x74];
	unsigned int m_id;
};

class ParticleSystem
{
public:
	unsigned char m_beforeSystemID[0xAC];
	unsigned int m_systemID;
	unsigned char m_beforeAttachedObject[8];
	unsigned int m_attachedToObjectID;
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	BfmeParticleSystemHandle(const BfmeParticleSystemHandle &that);
	operator bool() const { return m_obj != 0; }
	ParticleSystem *operator->() const
	{
		if (!m_obj)
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

};

namespace FXParticleSystem
{
class ParticleSystemTemplate;

enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemManager
{
public:
	ParticleSystemID createAttachedParticleSystemID( ParticleSystemTemplate *sysTemplate, Object *attachTo, bool createSlaves );
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves ) throw();
};
}

class ParticleSystemManager
{
public:
};

extern ParticleSystemManager *TheParticleSystemManager;

FXParticleSystem::ParticleSystemID FXParticleSystem::ParticleSystemManager::createAttachedParticleSystemID(
	ParticleSystemTemplate *sysTemplate, Object *attachTo, bool createSlaves )
{
	TrackingPtr<FXParticleSystem::ParticleSystem> created = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( sysTemplate, createSlaves );
	BfmeParticleSystemHandle &system = (BfmeParticleSystemHandle &)created;
	unsigned int result;
	if (system)
	{
		if (attachTo)
			system->m_attachedToObjectID = attachTo->m_id;
		result = system->m_systemID;
	}
	else
		result = 0;
	return (ParticleSystemID)result;
}
