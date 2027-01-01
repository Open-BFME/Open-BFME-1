// ActiveBody::createParticleSystems, retail 0x0020ED10 (virtual slot +0x40, ILT 0x0004237A).
// ZH twin: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source/GameLogic/Object/Body/ActiveBody.cpp
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// This unit's local ParticleSystem view defines getSystemID inline at its own offset
// (not +0x268) and emits that COMDAT copy; rename it so only retail's 0x0049C950
// (reads +0x268) carries the name. Inlined calls are unchanged.
#define getSystemID getSystemID_LocalView
#include <string.h>

#include "../../../../Include/Common/ScalarTypes.h"

typedef unsigned int size_t;

#include "../../../../Include/Common/Enums/ParticleSystemID.h"




// Struct tag as the retail callees mangle it; the out-of-line empty ctor/dtor
// (coord3d.cpp) make the local array use the EH vector iterators.
struct Coord3D
{
	float x, y, z;

	Coord3D();
	~Coord3D();
};

class Matrix3D;

#include "ascii_string.h"

class Object
{
public:
	Int getMultiLogicalBonePosition(const char *boneNamePrefix, Int maxBones,
		Coord3D *positions, Matrix3D *transforms, Bool convertToWorld,
		Int extra = 0) const;
};

class ParticleSystemTemplate;

class BfmeParticleSystemHandle;

class ParticleSystem
{
public:
	void setPosition(const Coord3D *pos);
	void attachToObject(const Object *obj);

	ParticleSystemID getSystemID() const
	{
		return m_systemID;
	}

	unsigned char m_pad[0x98];
	BfmeParticleSystemHandle *m_firstHandle;
	BfmeParticleSystemHandle *m_lastHandle;
	unsigned char m_pad0A0[0xAC - 0xA0];
	ParticleSystemID m_systemID;
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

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

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:
	operator Bool() const
	{
		return m_obj != 0;
	}

	ParticleSystem *operator->() const
	{
		if (!m_obj)
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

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
};

extern ParticleSystemManager *TheParticleSystemManager;

class BodyParticleSystem
{
public:
	virtual ~BodyParticleSystem() {}

	enum BodyParticleSystemMagicEnum
	{
		BodyParticleSystem_GLUE_NOT_IMPLEMENTED = 0
	};

	static void *operator new(size_t s, BodyParticleSystemMagicEnum,
		const char *)
	{
		extern void *operator new(size_t);
		return ::operator new(s);
	}

	ParticleSystemID m_particleSystemID;
	BodyParticleSystem *m_next;
};

class ActiveBody
{
protected:
	virtual void createParticleSystems(const AsciiString &boneBaseName,
		const ParticleSystemTemplate *systemTemplate, Int maxSystems);

private:
	unsigned char m_bodyFields[0xa4];
	BodyParticleSystem *m_particleSystems;

public:
	Object *getObject() const
	{
		return *reinterpret_cast<Object * const *>(
			reinterpret_cast<const char *>(this) + 8);
	}
};

extern Int GetGameClientRandomValue(int lo, int hi, char *file, int line);
#define GameClientRandomValue(lo, hi) \
	GetGameClientRandomValue((lo), (hi), __FILE__, __LINE__)

#define newInstance(ARGCLASS) \
	new(ARGCLASS::ARGCLASS##_GLUE_NOT_IMPLEMENTED, __FILE__) ARGCLASS

// Places up to maxSystems systems on distinct random bones, probing forward from
// a random start index until a free bone is found.
void ActiveBody::createParticleSystems(const AsciiString &boneBaseName,
	const ParticleSystemTemplate *systemTemplate, Int maxSystems)
{
	Object *us = getObject();

	if (systemTemplate == 0)
		return;

	enum { MAX_BONES = 16 };
	Coord3D bonePositions[MAX_BONES];
	Int numBones = us->getMultiLogicalBonePosition(boneBaseName.str(),
		MAX_BONES, bonePositions, 0, false);

	if (numBones == 0)
		return;

	if (numBones < maxSystems)
		maxSystems = numBones;

	Bool usedBoneIndices[MAX_BONES];
	memset(usedBoneIndices, 0, sizeof(usedBoneIndices));

	for (Int i = 0; i < maxSystems; ++i)
	{
#line 1391 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Body\\ActiveBody.cpp"
		Int boneIndex = GameClientRandomValue(0, numBones - 1);

		for (Int j = 0; j < numBones; j++)
		{
			if (usedBoneIndices[boneIndex] != true)
			{
				const Coord3D *pos = &bonePositions[boneIndex];
				usedBoneIndices[boneIndex] = true;
				if (pos)
				{
					TrackingPtr<FXParticleSystem::ParticleSystem> created = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)systemTemplate, true );
					BfmeParticleSystemHandle &particleSystem = (BfmeParticleSystemHandle &)created;
					if (particleSystem)
					{
						particleSystem->setPosition(pos);
						particleSystem->attachToObject(us);

						BodyParticleSystem *newEntry = newInstance(BodyParticleSystem);
						newEntry->m_particleSystemID = particleSystem->getSystemID();
						newEntry->m_next = m_particleSystems;
						m_particleSystems = newEntry;
					}
				}
				break;
			}
			boneIndex = (boneIndex + 1) % numBones;
		}
	}
}
