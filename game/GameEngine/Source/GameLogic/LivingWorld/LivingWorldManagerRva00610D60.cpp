// cl: /Igame/Libraries/Source/WWVegas/WWLib
// ?rva00610d60@BfmeLivingWorldManager@@QAEXXZ
// Walks both Living World target lists and creates missing particle systems.

#include "../../../Include/Common/ScalarTypes.h"

enum { FALSE = 0, TRUE = 1 };

struct Coord3D
{
	Coord3D() {}
	Coord3D(const Coord3D &other) : x(other.x), y(other.y), z(other.z) {}
	~Coord3D() {}

	float x;
	float y;
	float z;
};

struct Gen0060CBB0Coord3D
{
	float x;
	float y;
	float z;
};

#include "ascii_string.h"

class ParticleSystemTemplate;

class ParticleSystemHandle;

class ParticleSystem
{
public:
	void setPosition(const Coord3D *position);
	void setField94(void *value);

	unsigned char m_pad00[0x98];
	ParticleSystemHandle *m_firstHandle;
	ParticleSystemHandle *m_lastHandle;
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}
extern void j_00013075();

#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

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

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator Bool() const
	{
		return m_obj != 0;
	}

	ParticleSystem *operator->() const
	{
		return ((ParticleSystem *)m_obj) ? ((ParticleSystem *)m_obj) : Make00001B18();
	}

};

class BfmeParticleSystemHandle : public ParticleSystemHandle
{
};

namespace FXParticleSystem
{
class ParticleSystemTemplate;

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves ) throw();
};
}

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *findTemplate(const AsciiString &name) const;
};

extern ParticleSystemManager *TheParticleSystemManager;

class Gen0060C510Target
{
public:
	ParticleSystemHandle getParticleSystem() throw();
	void getPosition(Gen0060CBB0Coord3D *position);
	void attachParticleSystem(BfmeParticleSystemHandle *handle, Coord3D origin);
	void adoptParticleSystem(BfmeParticleSystemHandle *handle);
};

struct Gen0060C510TargetVector
{
	unsigned int size(void) const
	{
		return (unsigned int)(m_finish - m_start);
	}

	Gen0060C510Target *operator[](unsigned int index) const
	{
		return m_start[index];
	}

	Gen0060C510Target **start(void) const
	{
		return m_start;
	}

	Gen0060C510Target **m_start;
	Gen0060C510Target **m_finish;
	Gen0060C510Target **m_endOfStorage;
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

class BfmeLivingWorldManager
{
public:
	void rva00610d60();

private:
	unsigned char m_pad00[0xC4];
	AsciiString m_secondaryName;
	Coord3D m_origin;
	unsigned char m_padD4[0x2C];
	AsciiString m_primaryName;
	unsigned char m_pad104[0x13C];
	Gen0060C510TargetVector m_primaryTargets;
	Gen0060C510TargetVector m_secondaryTargets;
};

void BfmeLivingWorldManager::rva00610d60()
{
	register unsigned char enabled = g_bfmeStateDF->m_enabled;
	if (enabled != FALSE)
	{
		for (unsigned int i = 0; i < m_secondaryTargets.size(); ++i)
		{
			if (!(*(m_secondaryTargets.m_start + i))->getParticleSystem())
			{
				ParticleSystemTemplate *sysTemplate;
				{
					const char *name = m_secondaryName.str();
					AsciiString particleSystemName(name);
					sysTemplate = TheParticleSystemManager->findTemplate(
						*(const AsciiString *)&particleSystemName);
				}
				if (sysTemplate)
				{
					TrackingPtr<FXParticleSystem::ParticleSystem> newSystem = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)sysTemplate, TRUE );
					BfmeParticleSystemHandle &created = (BfmeParticleSystemHandle &)newSystem;
					if (created)
					{
						Gen0060CBB0Coord3D position;
						{
							Gen0060C510Target **targets =
								m_secondaryTargets.m_start;
							targets[i]->getPosition(&position);
						}
						created->setPosition((const Coord3D *)&position);
						created->setField94((void *)1);
						typedef void (ParticleSystem::*ParticleSystemStart)(void);
						union { void (*raw)(); ParticleSystemStart member; } start;
						start.raw = j_00013075;
						(created.operator->()->*start.member)();
						m_secondaryTargets.start()[i]->attachParticleSystem(
							&created, m_origin);
					}
				}
			}
		}

		for (unsigned int i = 0; i < m_primaryTargets.size(); ++i)
		{
			if (!m_primaryTargets.start()[i]->getParticleSystem())
			{
				ParticleSystemTemplate *sysTemplate;
				{
					const char *name = m_primaryName.str();
					AsciiString particleSystemName(name);
					sysTemplate = TheParticleSystemManager->findTemplate(
						*(const AsciiString *)&particleSystemName);
				}
				if (sysTemplate)
				{
					TrackingPtr<FXParticleSystem::ParticleSystem> newSystem = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)sysTemplate, TRUE );
					BfmeParticleSystemHandle &created = (BfmeParticleSystemHandle &)newSystem;
					if (created)
					{
						Gen0060CBB0Coord3D position;
						(*(m_primaryTargets.m_start + i))->getPosition(&position);
						created->setPosition((const Coord3D *)&position);
						created->setField94((void *)1);
						typedef void (ParticleSystem::*ParticleSystemStart)(void);
						union { void (*raw)(); ParticleSystemStart member; } start;
						start.raw = j_00013075;
						(created.operator->()->*start.member)();
						m_primaryTargets.start()[i]->adoptParticleSystem(
							&created);
					}
				}
			}
		}
	}
}
