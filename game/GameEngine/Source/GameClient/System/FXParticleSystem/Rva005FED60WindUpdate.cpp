// stlport
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Include
//
// Wind on one particle, retail 0x005FED60, 758 bytes.
//
// Moves the particle along the wind of its particle system while it is inside the
// wind's radius. The wind's centre follows the object or drawable the system is
// attached to, its strength fades between the two radii, and optional turbulence
// adds a wobble that depends on the particle's height and age.
//
// Reference: the BFME 2 body in Open-BFME-2 Rva003A5A58WindUpdate.cpp. The class
// name is not known, so the names here keep the address. The accessors are matched
// in Rva005C3510FloatAccessors.cpp, R2GuardedFieldGetters.cpp and
// Q2OptionalSourceFloats.cpp.

#include <math.h>

// Its body shows the compiler that the lookup keeps no address; retail's register
// use in this function depends on that.
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../../Common/Thing/GameLogicObjectLookup.h"
#include "Lib/Coord3D.h"

typedef float Real;
typedef int Int;
typedef unsigned int UnsignedInt;

class ParticleSystem;
class ParticleSystemHandle;
ParticleSystem *emptyParticleSystem();

struct WindTurbulence
{
	char m_unknown00[0x5C];
	Real m_amount;
	Real m_scale;
};

class ParticleSystem
{
public:
	void getPosition(Coord3D *position);

	char m_unknown000[0x98];
	ParticleSystemHandle *m_lastHandle;
	ParticleSystemHandle *m_firstHandle;
	char m_unknown0A0[0xB4 - 0xA0];
	Int m_attachedToDrawableID;
	Int m_attachedToObjectID;
	char m_unknown0BC[0x1CC - 0xBC];
	WindTurbulence *m_turbulence;
};

// Reference to a particle system that is linked into the system's own list, so the
// system can clear it. An empty handle reads the shared null system.
#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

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

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class ParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:

	ParticleSystem *operator->() const { if (!m_obj) return emptyParticleSystem(); return (ParticleSystem *)m_obj; }
	ParticleSystem *getA() const { if (!m_obj) return emptyParticleSystem(); return (ParticleSystem *)m_obj; }
	ParticleSystem *getB() const { ParticleSystem *s = ((ParticleSystem *)m_obj); if (!s) s = emptyParticleSystem(); return s; }
	ParticleSystem *getC() const { ParticleSystem *s = ((ParticleSystem *)m_obj); return s ? s : emptyParticleSystem(); }
	ParticleSystem *raw() const { return (ParticleSystem *)m_obj; }
	ParticleSystem *getD() const { return raw() ? raw() : emptyParticleSystem(); }
	ParticleSystem &getE() const { return ((ParticleSystem *)m_obj) ? *((ParticleSystem *)m_obj) : *emptyParticleSystem(); }
	ParticleSystem *getF() const { if (((ParticleSystem *)m_obj)) return (ParticleSystem *)m_obj; return emptyParticleSystem(); }
	ParticleSystem *getG() const { const ParticleSystem *s = ((ParticleSystem *)m_obj); return s != 0 ? ((ParticleSystem *)m_obj) : emptyParticleSystem(); }

public:
};

// Readers of the system's wind settings.
class Rva005C3530
{
public:
	Int get();
};

class Rva005C3510Owner
{
public:
	Real field24() const;
	Real field2C() const;
	Real field30() const;
};

class Rva005C30A0Owner
{
public:
	Real Rva005C30A0() const;
};

static inline Int getWindKind(ParticleSystem *system) { return ((Rva005C3530 *)system)->get(); }
static inline Real getWindAngle(ParticleSystem *system) { return ((Rva005C3510Owner *)system)->field30(); }
static inline Real getWindRadius(ParticleSystem *system) { return ((Rva005C3510Owner *)system)->field2C(); }
static inline Real getWindStrength(ParticleSystem *system) { return ((Rva005C3510Owner *)system)->field24(); }

class Particle
{
public:
	Real getX() const { return m_pos.x; }
	Real getWobble() const { return ((const Rva005C30A0Owner *)this)->Rva005C30A0(); }

	char m_unknown00[0x1C];
	Coord3D m_pos;
	char m_unknown28[0x4C - 0x28];
	ParticleSystemHandle m_system;
	UnsignedInt m_age;
};

class Object
{
public:
	const Coord3D *getPosition() const { return &m_position; }

private:
	char m_unknown00[0x38];
	Coord3D m_position;
};

class Drawable
{
public:
	const Coord3D *getPosition() const;
};

class GameClient
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10();
	virtual Drawable *findDrawableByID(Int id);
};

extern GameLogic *TheGameLogic;
extern GameClient *TheGameClient;

// The bodies of Trig.cpp, visible for the same reason as the object lookup.
inline __declspec(noinline) float Cos(float a) { return cosf(a); }
inline __declspec(noinline) float Sin(float a) { return sinf(a); }

class Rva005FED60Wind
{
public:
	void method();

private:
	void *m_vtable;
	Particle *m_particle;
	char m_unknown08[0x10 - 0x08];
	Real m_strength;
};

void Rva005FED60Wind::method()
{
	ParticleSystemHandle system(m_particle->m_system);
	if (getWindKind(system.operator->()) != 1)
	{
		Real angle = getWindAngle(system.operator->());
		Coord3D center;
		system->getPosition(&center);
		Int objectID = system->m_attachedToObjectID;
		if (objectID)
		{
			Object *object = TheGameLogic->findObjectByID(objectID);
			if (object)
			{
				center.x += object->getPosition()->x;
				center.y += object->getPosition()->y;
				center.z += object->getPosition()->z;
			}
		}
		else
		{
			Int drawableID = system->m_attachedToDrawableID;
			if (drawableID)
			{
				Drawable *drawable = TheGameClient->findDrawableByID(drawableID);
				if (drawable)
				{
					const Coord3D *position = drawable->getPosition();
					center.x += position->x;
					center.y += position->y;
					center.z += position->z;
				}
			}
		}

		Coord3D delta;
		delta.x = m_particle->m_pos.x - center.x;
		delta.y = m_particle->m_pos.y - center.y;
		delta.z = m_particle->m_pos.z - center.z;
		Real distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;

		Real radius = getWindRadius(system.operator->());
		if (radius * radius > distanceSquared)
		{
			Real strength = getWindStrength(system.operator->()) * m_strength;
			Real innerRadius = getWindRadius(system.operator->());
			if (innerRadius * innerRadius < distanceSquared)
				strength = (1.0f - (sqrtf(distanceSquared) - innerRadius) / (radius - innerRadius)) * strength;
			m_particle->m_pos.x = Cos(angle) * strength + m_particle->getX();
			m_particle->m_pos.y += Sin(angle) * strength;

			WindTurbulence *turbulence = system->m_turbulence;
			if (turbulence && turbulence->m_amount > 0.0f)
			{
				Real wobbleAngle = m_particle->m_pos.z * turbulence->m_scale + m_particle->m_age;
				Real wobble = m_particle->getWobble() * turbulence->m_amount;
				m_particle->m_pos.x += Cos(wobbleAngle) * wobble;
				m_particle->m_pos.x += Sin(wobbleAngle) * wobble;
			}
		}
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?emptyParticleSystem@@YAPAVParticleSystem@@XZ=?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")
