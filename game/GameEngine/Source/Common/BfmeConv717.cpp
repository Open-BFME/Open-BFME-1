// Existing vftables at VA 01073744, 0110F9E8, 0111089C and 0111126C,
// respectively, as recorded in dir32_addresses.csv.
extern "C" unsigned char __identifier("??_7Snapshot@@6B@")[];
extern "C" unsigned char __identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@")[];
extern "C" unsigned char __identifier("??_7Rva005D4F40Poly@@6B@")[];
extern "C" unsigned char __identifier("??_7V3NodeHead@@6B@")[];

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct BfmeSub1DJF
{
	void *m_bfmeVft;
};

struct BfmeSub2DJF
{
	void *m_bfmeVft;
};

struct BfmeSub3DJF
{
	void *m_bfmeVft;
};

struct BfmeThingDJF
{
	void *m_bfmeVft;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_bfmeBase;
	unsigned char m_bfmeGap[0x4];
	BfmeSub3DJF m_bfme3;
	BfmeSub2DJF m_bfme2;
	BfmeSub1DJF m_bfme1;
};

void __fastcall bfmeGoDJF(BfmeThingDJF *p)
{
	BfmeSub1DJF *a = p ? &p->m_bfme1 : 0;
	a->m_bfmeVft = __identifier("??_7Snapshot@@6B@");
	BfmeSub2DJF *b = p ? &p->m_bfme2 : 0;
	b->m_bfmeVft = __identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@");
	BfmeSub3DJF *c = p ? &p->m_bfme3 : 0;
	c->m_bfmeVft = __identifier("??_7Rva005D4F40Poly@@6B@");
	p->m_bfmeVft = __identifier("??_7V3NodeHead@@6B@");
	p->m_bfmeBase.~TrackingPtr();
}
