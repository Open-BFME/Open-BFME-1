// cl: /O2 /Ob2 /GR- /MD /DNDEBUG /DWIN32 /D_WINDOWS /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport
// The LivingWorldManager particle record creates one particle system at the
// manager position and retains its handle and system id in a 16-byte vector.

#include <vector>

#include "../../../Include/Common/ScalarTypes.h"
extern "C" void __identifier("?gen_copy_00610af0@@YAPAUGenNode_00610af0@@PAU1@00@Z")() throw(...);

enum { FALSE = 0, TRUE = 1 };

#include "../../../../Libraries/Include/Lib/Coord3D.h"

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	~BFMERetailAsciiString()
	{
		releaseBuffer();
	}

	char *m_data;

private:
	void releaseBuffer();
};

class ParticleSystemTemplate;

#include "ascii_string.h"

class ParticleSystem
{
public:
	void setPosition(const Coord3D *position);
	void setField94(void *value);
	void start();
	void stop();
	void destroy();

	unsigned char m_pad[0xAC];
	int m_systemId;
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

class U1CachedHolder;

class W3DAnimationInfo;

namespace _STL
{
class W3DAnimationInfoCopyShim
{
public:
	static __forceinline W3DAnimationInfo * copy(W3DAnimationInfo * a0, W3DAnimationInfo * a1, W3DAnimationInfo * a2, const random_access_iterator_tag & a3, int * a4) { union { void (*raw)(); W3DAnimationInfo * (*call)(W3DAnimationInfo *, W3DAnimationInfo *, W3DAnimationInfo *, const random_access_iterator_tag &, int *); } u; u.raw = __identifier("?gen_copy_00610af0@@YAPAUGenNode_00610af0@@PAU1@00@Z"); return u.call(a0, a1, a2, a3, a4); }
};
}

class W3DAnimationInfo
{
public:
	ParticleSystem *m_system;
	W3DAnimationInfo *m_previous;
	W3DAnimationInfo *m_next;
	int m_systemId;

	~W3DAnimationInfo() throw();
};

class U1Sub
{
public:
	U1Sub &apply(U1CachedHolder *that) throw();

	ParticleSystem *m_system;
	U1Sub *m_previous;
	U1Sub *m_next;
};

class BfmeParticleSystemHandle : public U1Sub
{
public:
	BfmeParticleSystemHandle()
	{
		m_system = 0;
		m_previous = 0;
		m_next = 0;
	}

	BfmeParticleSystemHandle &operator=(const BfmeParticleSystemHandle &that)
		throw()
	{
		apply((U1CachedHolder *)&that);
		return *this;
	}

	operator Bool() const
	{
		return m_system != 0;
	}

	ParticleSystem *operator->() const
	{
		return m_system ? m_system : Make00001B18();
	}

	~BfmeParticleSystemHandle() throw();
};

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *findTemplate(const AsciiString &name) const;
	BfmeParticleSystemHandle createParticleSystem(
		const ParticleSystemTemplate *sysTemplate, Bool createSlaves) throw();
};

extern ParticleSystemManager *TheParticleSystemManager;

struct Rva00617D60Element
{
	BfmeParticleSystemHandle m_handle;
	int m_systemId;
};

typedef _STL::vector<Rva00617D60Element> Rva00617D60Vector;

namespace _STL
{
// Retail 0x00617D60, matched in Rva00617070VectorInsertOverflow.cpp with the
// growth body it calls.
template <>
void vector<Rva00617D60Element>::push_back(const Rva00617D60Element &value);
}

struct Rva00617D60RawVector
{
	Rva00617D60Element *m_start;
	Rva00617D60Element *m_finish;
	Rva00617D60Element *m_endOfStorage;
};

class Gen_00609320
{
public:
	unsigned char m_pad[8];
	volatile unsigned char m_enabled;
};

// Retail 0x012F7048 is ?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A (data_rows.csv,
// GameClient/LivingWorld.cpp); g_bfmeStateDF was only a pin.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define g_bfmeStateDF ( *(Gen_00609320 **)&g_rva012F7048LivingWorld )

extern "C" void __identifier("?rva00610d60@BfmeLivingWorldManager@@QAEXXZ")() throw(...);
class BfmeLivingWorldManager
{
public:
	void rva00617c60();
	void rva00617e30();
	__forceinline void j_0003b1e2()
	{
		union { void (*symbol)(); void (BfmeLivingWorldManager::*member)(); } call;
		call.symbol = &__identifier("?rva00610d60@BfmeLivingWorldManager@@QAEXXZ");
		(this->*call.member)();
	}
	void rva00610090();

private:
	unsigned char m_pad00[0x20];
	Coord3D m_position;
	BFMERetailAsciiString m_particleSystemName;
	unsigned char m_pad30[0x240];
	Rva00617D60Vector m_particleSystems;
};

void BfmeLivingWorldManager::rva00617c60()
{
	for (unsigned int i = 0; i < m_particleSystems.size(); ++i)
	{
		if (m_particleSystems[i].m_handle)
		{
			m_particleSystems[i].m_handle->stop();
			m_particleSystems[i].m_handle->destroy();
		}
	}
	Rva00617D60RawVector *particleSystems =
		(Rva00617D60RawVector *)&m_particleSystems;
	Rva00617D60Element *start = particleSystems->m_start;
	Rva00617D60Element *finish = particleSystems->m_finish;
	_STL::random_access_iterator_tag tag;
	W3DAnimationInfo *destination = _STL::W3DAnimationInfoCopyShim::copy(
		(W3DAnimationInfo *)finish, (W3DAnimationInfo *)finish,
		(W3DAnimationInfo *)start, tag, (int *)0);
	Rva00617D60Element *oldFinish = particleSystems->m_finish;
	for (W3DAnimationInfo *current = destination;
		current != (W3DAnimationInfo *)oldFinish; ++current)
	{
		current->~W3DAnimationInfo();
	}
	particleSystems->m_finish = (Rva00617D60Element *)destination;
	rva00610090();
}

void BfmeLivingWorldManager::rva00617e30()
{
	register unsigned char enabled = g_bfmeStateDF->m_enabled;
	if (enabled != FALSE)
	{
		const ParticleSystemTemplate *sysTemplate;
		{
			const char *name = m_particleSystemName.m_data
				? m_particleSystemName.m_data + 8
				: "";
			BFMERetailAsciiString particleSystemName(name);
			sysTemplate = TheParticleSystemManager->findTemplate(
				*(const AsciiString *)&particleSystemName);
		}
		if (sysTemplate)
		{
			Rva00617D60Element particleSystem;
			particleSystem.m_handle = TheParticleSystemManager->createParticleSystem(
				sysTemplate, TRUE);
			if (particleSystem.m_handle)
			{
				particleSystem.m_systemId = particleSystem.m_handle->m_systemId;
				particleSystem.m_handle->setPosition(&m_position);
				particleSystem.m_handle->setField94((void *)1);
				particleSystem.m_handle->start();
			}
			m_particleSystems.push_back(particleSystem);
		}
		j_0003b1e2();
	}
}
