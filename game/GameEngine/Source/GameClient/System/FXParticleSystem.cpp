// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc
// stlport

// The pointer that the particle systems' users hold, and the list of them that the manager keeps.
// WorldBuilder names this file. That these functions come from it is this repo's choice: they are templates,
// so any source that uses them can have given retail its copy.
// See targets/game/reverse/identity_evidence/templates-trackingptr.md.

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

#include <list>
#include <vector>

#include "../../../Include/Common/Enums/ParticleSystemID.h"

class ParticleSystemTemplate;

// The constructor's row still names the class and its types without their namespace. The thunk table confirms
// them in FXParticleSystem, with a template that is not const.
class ParticleSystem
{
public:
	ParticleSystem( const ParticleSystemTemplate *sysTemplate, ParticleSystemID id, bool createSlaves );
	virtual ~ParticleSystem();

	unsigned char m_unreconstructed04[ 0x1DC ];
};

class ParticleSystemZA;
ParticleSystemZA *bfmeNullSystemZA();

namespace FXParticleSystem
{

enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemTemplate;

class ParticleSystem
{
public:
	static TrackingPtr<ParticleSystem> Create( ParticleSystemTemplate *sysTemplate, ParticleSystemID id, bool createSlaves );

	TrackingPtr<ParticleSystem> getSlave();
	ParticleSystemID getSystemID() const { return m_systemID; }

	unsigned char m_unreconstructed00[ 0x98 ];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;
	unsigned char m_unreconstructedA0[ 0x0C ];
	ParticleSystemID m_systemID;
	unsigned char m_unreconstructedB0[ 0xB0 ];
	TrackingPtr<ParticleSystem> m_slaveSystem;
	unsigned char m_unreconstructed16C[ 0x74 ];
};

TrackingPtr<ParticleSystem> ParticleSystem::Create( ParticleSystemTemplate *sysTemplate, ParticleSystemID id, bool createSlaves )
{
	return reinterpret_cast<ParticleSystem *>( new ::ParticleSystem(
		reinterpret_cast<const ::ParticleSystemTemplate *>( sysTemplate ), (::ParticleSystemID)id, createSlaves ) );
}

TrackingPtr<ParticleSystem> ParticleSystem::getSlave()
{
	return m_slaveSystem;
}

}

// The template only declares this operator. The function that supplies the object for a null pointer is
// known by its address, 0x005CFF50; its name here is this repo's.
template <> inline FXParticleSystem::ParticleSystem *TrackingPtr<FXParticleSystem::ParticleSystem>::operator->() const
{
	return m_obj ? m_obj : reinterpret_cast<FXParticleSystem::ParticleSystem *>( bfmeNullSystemZA() );
}

namespace FXParticleSystem
{

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves );
	TrackingPtr<ParticleSystem> findParticleSystem( ParticleSystemID id );

private:
	typedef std::list< TrackingPtr<ParticleSystem> > ParticleSystemList;

	unsigned char m_unreconstructed00[ 0x7C ];
	int m_uniqueSystemID;
	ParticleSystemList m_allParticleSystemList;
};

TrackingPtr<ParticleSystem> ParticleSystemManager::createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves )
{
	if( sysTemplate == 0 )
		return TrackingPtr<ParticleSystem>();

	return ParticleSystem::Create( sysTemplate, (ParticleSystemID)++m_uniqueSystemID, createSlaves );
}

TrackingPtr<ParticleSystem> ParticleSystemManager::findParticleSystem( ParticleSystemID id )
{
	if( id == INVALID_PARTICLE_SYSTEM_ID )
		return TrackingPtr<ParticleSystem>();

	for( ParticleSystemList::iterator it = m_allParticleSystemList.begin(); it != m_allParticleSystemList.end(); ++it )
	{
		if( it->m_obj && (*it)->getSystemID() == id )
			return *it;
	}

	return TrackingPtr<ParticleSystem>();
}

}

template class TrackingPtr<FXParticleSystem::ParticleSystem>;

typedef TrackingPtr<FXParticleSystem::ParticleSystem> ParticleSystemPtr;

template void _STL::_List_base< ParticleSystemPtr, _STL::allocator< ParticleSystemPtr > >::clear();

template ParticleSystemPtr *_STL::__copy<ParticleSystemPtr *, ParticleSystemPtr *, int>(
	ParticleSystemPtr *, ParticleSystemPtr *, ParticleSystemPtr *, const _STL::random_access_iterator_tag &, int * );
template void _STL::__destroy_aux<ParticleSystemPtr *>( ParticleSystemPtr *, ParticleSystemPtr *, const _STL::__false_type & );
