// was ??_7BfmeHolderCU@@6B@
extern "C" unsigned char __identifier("??_7V3Vt0110F97C@@6B@")[];
extern "C" unsigned char __identifier("??_7Rva005DD320MultiTailDtor@@6B@")[];

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct BfmeSecondCUA
{
	void *m_bfmeVft;
};

struct BfmeThingCUA
{
	void *m_bfmeVftB;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_bfmeBase;
	unsigned char m_bfmeGap[0x4];
	BfmeSecondCUA m_bfmeSecond;
};

void __fastcall bfmeGoCUA(BfmeThingCUA *p)
{
	BfmeSecondCUA *s = p ? &p->m_bfmeSecond : 0;
	s->m_bfmeVft = __identifier("??_7V3Vt0110F97C@@6B@");
	p->m_bfmeVftB = __identifier("??_7Rva005DD320MultiTailDtor@@6B@");
	p->m_bfmeBase.~TrackingPtr();
}
