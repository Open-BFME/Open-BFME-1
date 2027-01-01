// ?loadPostProcess@ParticleSystem@@MAEXXZ
// ParticleSystem::loadPostProcess, retail 0x005C5100 (329 bytes): slot 1 of
// ParticleSystem's vftable 0x0110FE48, BFME's Snapshot loadPostProcess slot.
// Zero Hour's body: reconnect the slave, then the master, system from their
// saved IDs, throwing if a pointer is already set or the lookup fails.
// cl: /DNDEBUG /MD /O2 /EHs-c-

struct BfmeFormattedText
{
	void *text;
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

#include "../../../Include/Common/Enums/ParticleSystemID.h"




class ParticleSystem;

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

class ParticleSystemHandle
{
public:
	ParticleSystemHandle &operator=(const ParticleSystemHandle &other);
	operator bool() const { return m_ptr != 0; }
	ParticleSystem *operator->() const
	{
		if (m_ptr == 0)
			return Make00001B18();
		return m_ptr;
	}

	ParticleSystem *m_ptr;
	unsigned char m_pad[0x08];
};

class BfmeParticleSystemHandle : public ParticleSystemHandle
{
public:
	~BfmeParticleSystemHandle();
};

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr();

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
	friend class ParticleSystem;

	private:
};

extern ParticleSystemManager *TheParticleSystemManager;

class ParticleSystem
{
protected:
	virtual void loadPostProcess(void);

private:
	unsigned char m_pad4[0x160 - 0x04];
	ParticleSystemHandle m_slaveSystem;
	ParticleSystemID m_slaveSystemID;
	ParticleSystemHandle m_masterSystem;
	ParticleSystemID m_masterSystemID;
	unsigned char m_pad180[0x1A8 - 0x180];

public:
	unsigned char m_isDestroyed;
};

// ?loadPostProcess@ParticleSystem@@MAEXXZ
void ParticleSystem::loadPostProcess(void)
{
	if (m_slaveSystemID)
	{
		if (m_slaveSystem.m_ptr != 0)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}

		m_slaveSystem = (const BfmeParticleSystemHandle &)( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)m_slaveSystemID );

		if (m_slaveSystem.m_ptr == 0 || m_slaveSystem->m_isDestroyed == 1)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}
	}

	if (m_masterSystemID)
	{
		if (m_masterSystem.m_ptr != 0)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}

		m_masterSystem = (const BfmeParticleSystemHandle &)( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->findParticleSystem( (FXParticleSystem::ParticleSystemID)m_masterSystemID );

		if (m_masterSystem.m_ptr == 0 || m_masterSystem->m_isDestroyed == 1)
		{
			THROW_XFER_EXCEPTION((5, 0));
		}
	}
}
