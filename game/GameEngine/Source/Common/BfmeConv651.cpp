// These are the existing vftable definitions at the two retail addresses:
// CategoryModuleInfo<3> is explicitly instantiated in fx_particle_system.cpp,
// and V3NodeHead is emitted by RenderObjectDrawModuleDestructor.cpp (also used
// by BfmeConv2062.cpp).
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@")[ ];
extern "C" void *__identifier("??_7V3NodeHead@@6B@")[ ];

// The tail call at this+4 goes through the thunk 0x00013994 to the destructor of EA's TrackingPtr.
#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct BfmeSecondCUF
{
	void *m_bfmeVft;
};

struct BfmeThingCUF
{
	void *m_bfmeVftB;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_bfmeBase;
	unsigned char m_bfmeGap[0x4];
	BfmeSecondCUF m_bfmeSecond;
};

void __fastcall bfmeGoCUF(BfmeThingCUF *p)
{
	BfmeSecondCUF *s = p ? &p->m_bfmeSecond : 0;
	s->m_bfmeVft = __identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
	p->m_bfmeVftB = __identifier("??_7V3NodeHead@@6B@");
	p->m_bfmeBase.~TrackingPtr();
}
