// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x005C33E0 creates a particle system and returns an intrusive handle.
// The manager method at 0x005C3A30 calls this helper through ILT 0x000209DC.

class ParticleSystemTemplate;
class ParticleSystemHandle;

#include "../../../../Include/Common/Enums/ParticleSystemID.h"




class ParticleSystem
{
public:
	ParticleSystem(const ParticleSystemTemplate *systemTemplate, ParticleSystemID id,
		bool createSlaves);
	virtual ~ParticleSystem();

	unsigned char m_bfmeHead[0x94];
	ParticleSystemHandle *m_firstHandle;
	ParticleSystemHandle *m_lastHandle;
	unsigned char m_bfmeTail[0x1e0 - 0xa0];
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

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	ParticleSystemHandle( ParticleSystem *obj ) : TrackingPtr<FXParticleSystem::ParticleSystem>( (FXParticleSystem::ParticleSystem *)obj ) {}
};

ParticleSystemHandle makeParticleSystemHandle005C33E0(
	const ParticleSystemTemplate *systemTemplate,
	ParticleSystemID id, bool createSlaves)
{
	return ParticleSystemHandle(new ParticleSystem(systemTemplate, id, createSlaves));
}
