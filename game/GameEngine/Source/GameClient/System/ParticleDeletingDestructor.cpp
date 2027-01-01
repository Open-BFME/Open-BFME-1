// cl: /O2 /EHsc
// Open-BFME: Particle::~Particle, retail 0x005CE990 (216 bytes), and its
// scalar-deleting wrapper at 0x005CF050. Particle vtable 0x0110FE8C slot 0
// routes to the wrapper through ILT 0x0043F558. Slot 1 is Particle's load
// post-process method and slot 2 returns "FXParticle".

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@Particle@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005CEAA0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?seed@Rva005CC860Particle@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);

class Particle;
class ParticleSystem;
class ParticleSystemManager;

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}
extern ParticleSystemManager *TheParticleSystemManager;

// Public, as in fx_particle_system.h, whose ??_7BfmeBaseVUQ@@6B@ copy the
// link keeps first; a protected destructor made this unit's copy differ.
class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class ParticleSystem
{
public:
	virtual void release();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void detachControlParticle();

	void destroy();
	void removeParticle(Particle *particle);

	int m_refCount;
	unsigned char m_pad08[0x198];
	Particle *m_controlParticle;

	void releaseRef()
	{
		if (--m_refCount == 0)
			release();
	}
};

class ParticleSystemManager
{
public:
	void removeParticle(Particle *particle);
};

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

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
	ParticleSystem *operator->() const
	{
		return ((ParticleSystem *)m_obj) ? ((ParticleSystem *)m_obj) : Make00001B18();
	}

	operator bool() const
	{
		return m_obj != 0;
	}

};

class Rva005CE920
{
public:
	~Rva005CE920();
};

class Particle : public BfmeBaseVUQ
{
protected:
	__declspec(noinline) virtual ~Particle();

	unsigned char m_pad04[0x48];
	BfmeParticleSystemHandle m_system;
	unsigned char m_pad58[0x18];
	ParticleSystem *m_controlSystem;
	unsigned char m_pad74[0x08];
	BfmeParticleSystemHandle m_destroySystem;
	unsigned int m_destroySystemID;
	Rva005CE920 m_tail;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@Particle@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva005CEAA0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?seed@Rva005CC860Particle@@QAEXPAVBfmeSeedTarget@@@Z" )
};

Particle::~Particle()
{
	m_system->removeParticle(this);

	if (m_controlSystem)
	{
		m_controlSystem->detachControlParticle();
		if (m_controlSystem)
		{
			m_controlSystem->releaseRef();
			m_controlSystem = 0;
		}
	}

	if (m_destroySystem)
	{
		m_destroySystem->m_controlParticle = 0;
		m_destroySystem->destroy();
	}

	TheParticleSystemManager->removeParticle(this);
}
