// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc
// stlport

// The pointer that the particle systems' users hold, and the list of them that the manager keeps.
// WorldBuilder names this file. That these functions come from it is this repo's choice: they are templates,
// so any source that uses them can have given retail its copy.
// See targets/game/reverse/identity_evidence/templates-trackingptr.md.

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

#include <list>
#include <vector>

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

template class TrackingPtr<FXParticleSystem::ParticleSystem>;

typedef TrackingPtr<FXParticleSystem::ParticleSystem> ParticleSystemPtr;

template void _STL::_List_base< ParticleSystemPtr, _STL::allocator< ParticleSystemPtr > >::clear();

template ParticleSystemPtr *_STL::__copy<ParticleSystemPtr *, ParticleSystemPtr *, int>(
	ParticleSystemPtr *, ParticleSystemPtr *, ParticleSystemPtr *, const _STL::random_access_iterator_tag &, int * );
template void _STL::__destroy_aux<ParticleSystemPtr *>( ParticleSystemPtr *, ParticleSystemPtr *, const _STL::__false_type & );
