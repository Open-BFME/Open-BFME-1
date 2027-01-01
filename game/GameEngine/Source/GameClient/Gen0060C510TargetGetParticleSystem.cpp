class ParticleSystemHandle;
class ParticleSystem
{
public:
	char m_pad[0x98];
	ParticleSystemHandle *m_firstHandle;
	ParticleSystemHandle *m_lastHandle;
};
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

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
};
// ??0ParticleSystemHandle@@QAE@ABV0@@Z absent-from-retail
// The copy helper is emitted to keep the by-value getter's member-copy ABI;
// retail contains the helper inline in this body and has no separate claim.
class Gen0060C510Target {
public: ParticleSystemHandle getParticleSystem();
private: char m_pad[0x14]; ParticleSystemHandle m_particleSystem;
};
ParticleSystemHandle Gen0060C510Target::getParticleSystem() { return m_particleSystem; }
