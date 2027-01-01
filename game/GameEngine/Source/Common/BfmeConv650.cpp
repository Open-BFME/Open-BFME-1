extern "C" unsigned char __identifier("??_7V3Vt0110F9CC@@6B@")[];
extern "C" unsigned char __identifier("??_7V3NodeHead@@6B@")[];

// The tail call at this+4 goes through the thunk 0x00013994 to the destructor of EA's TrackingPtr.
#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct BfmeSecondCUE
{
	void *m_bfmeVft;
};

struct BfmeThingCUE
{
	void *m_bfmeVftB;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_bfmeBase;
	unsigned char m_bfmeGap[0x4];
	BfmeSecondCUE m_bfmeSecond;
};

void __fastcall bfmeGoCUE(BfmeThingCUE *p)
{
	BfmeSecondCUE *s = p ? &p->m_bfmeSecond : 0;
	s->m_bfmeVft = __identifier("??_7V3Vt0110F9CC@@6B@");
	p->m_bfmeVftB = __identifier("??_7V3NodeHead@@6B@");
	p->m_bfmeBase.~TrackingPtr();
}
