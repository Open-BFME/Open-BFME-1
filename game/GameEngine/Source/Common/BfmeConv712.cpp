extern "C" unsigned char bfmeVftableBZ[];
extern "C" char __identifier( "??_7V3Vt0110FA14@@6B@" )[];
extern "C" char __identifier( "??_7V3Vt01110834@@6B@" )[];
extern "C" char __identifier( "??_7V3NodeHead@@6B@" )[];

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

struct BfmeSub1DJA
{
	void *m_bfmeVft;
};

struct BfmeSub2DJA
{
	void *m_bfmeVft;
};

struct BfmeSub3DJA
{
	void *m_bfmeVft;
};

struct BfmeThingDJA
{
	void *m_bfmeVft;
	TrackingPtr<FXParticleSystem::ParticleSystem> m_bfmeBase;
	unsigned char m_bfmeGap[0x4];
	BfmeSub3DJA m_bfme3;
	BfmeSub2DJA m_bfme2;
	BfmeSub1DJA m_bfme1;
};

void __fastcall bfmeGoDJA(BfmeThingDJA *p)
{
	BfmeSub1DJA *a = p ? &p->m_bfme1 : 0;
	a->m_bfmeVft = bfmeVftableBZ;
	BfmeSub2DJA *b = p ? &p->m_bfme2 : 0;
	b->m_bfmeVft = __identifier( "??_7V3Vt0110FA14@@6B@" );
	BfmeSub3DJA *c = p ? &p->m_bfme3 : 0;
	c->m_bfmeVft = __identifier( "??_7V3Vt01110834@@6B@" );
	p->m_bfmeVft = __identifier( "??_7V3NodeHead@@6B@" );
	p->m_bfmeBase.~TrackingPtr();
}

// WindModuleConstructor.cpp calls the body above as its base destructor.
namespace FXParticleSystem
{
class __declspec( novtable ) Rva005FEA50Base
{
public:
	virtual ~Rva005FEA50Base();
};

// ??1Rva005FEA50Base@FXParticleSystem@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
Rva005FEA50Base::~Rva005FEA50Base()
{
	bfmeGoDJA( ( BfmeThingDJA * )( void * )this );
}
}
