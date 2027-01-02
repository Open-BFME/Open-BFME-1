// cl: /DNDEBUG /MD /EHsc
// Open-BFME: Particle::loadPostProcess, retail 0x005C5030 (161 bytes).
// The BFME save layout stores a 12-byte system handle at this+0x7C and its
// serialized system ID at this+0x88.

#include "../../../Include/Common/Enums/ParticleSystemID.h"




class Particle;
class ParticleSystem;
extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls these functions here instead of expanding them.
template <> TrackingPtr<FXParticleSystem::ParticleSystem> &TrackingPtr<FXParticleSystem::ParticleSystem>::operator=( const TrackingPtr<FXParticleSystem::ParticleSystem> & ) throw();
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	// Retail calls 0x005C21D0 through ILT 0x0000FA3D; do not emit a second copy here.
	ParticleSystemHandle &operator=(const ParticleSystemHandle &) throw();
};

class BfmeParticleSystemHandle : public ParticleSystemHandle
{
public:
	BfmeParticleSystemHandle(const BfmeParticleSystemHandle &that);
	~BfmeParticleSystemHandle() throw();

	ParticleSystem *operator->() const
	{
		return ((ParticleSystem *)m_obj) ? ((ParticleSystem *)m_obj) : Make00001B18();
	}
	operator bool() const
	{
		return m_obj != 0;
	}
};



// Retail stores the control particle at system+0x1A0 inline here, while the
// out-of-line ParticleSystem::setControlParticle (0x0021D740) writes +0x330:
// a file-static helper keeps this TU from emitting a competing COMDAT under
// the real member name.
static __forceinline void setControlParticle(ParticleSystem *system, Particle *particle)
{
	*reinterpret_cast<Particle **>(reinterpret_cast<char *>(system) + 0x1A0) = particle;
}

namespace FXParticleSystem
{
enum ParticleSystemID
{
	INVALID_PARTICLE_SYSTEM_ID = 0
};

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> findParticleSystem( ParticleSystemID id );
};
}

class ParticleSystemManager
{
	friend class Particle;

	private:
};

extern ParticleSystemManager *TheParticleSystemManager;

struct BfmeFormattedText
{
	char *text;
	int tag;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)

class Particle
{
public:
	unsigned char m_pad00[0x78];
	ParticleSystemHandle m_systemUnderControl;
	ParticleSystemID m_systemUnderControlID;

protected:
	virtual void loadPostProcess();
};

void Particle::loadPostProcess()
{
	if (m_systemUnderControlID != INVALID_PARTICLE_SYSTEM_ID)
	{
		TrackingPtr<FXParticleSystem::ParticleSystem> found = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)m_systemUnderControlID );
		BfmeParticleSystemHandle &system = (BfmeParticleSystemHandle &)found;
		setControlParticle(system.operator->(), this);
		m_systemUnderControl = system;
		if (m_systemUnderControlID == INVALID_PARTICLE_SYSTEM_ID)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}
	}
}
