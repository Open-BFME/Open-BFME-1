// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Object member at retail 0x001CA2E0, 367 bytes; its real name is not proven.
// The Object constructor (0x001D29A0) and Rva002491F0::apply (0x002491F0) call
// it through the ILT thunk at 0x0002AE5F. It registers the object with the
// shroud, partition, collision and Lua managers and then sets the byte at
// +0x368. Statement order follows Open BFME 2,
// Code/GameEngine/Source/GameLogic/Object/ObjectRva0028DCC4.cpp; the template
// words, Object offsets and managers are BFME 1's own.
//
// Two details decide the code. The template is read through Zero Hour's
// OVERRIDE<ThingTemplate> conversion operator, so the dereferenced address is
// this+4 and the compiler does not learn that `this` is not null. The object is
// then passed to the collision manager as its base subobject at +0x70, whose
// null-preserving conversion therefore stays in the code.

typedef bool Bool;

// Upstream: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
template <class T>
class OVERRIDE
{
public:
	operator const T *() const
	{
		if (!m_overridable)
			return 0;
		return m_overridable->getOverride();
	}

private:
	const T *m_overridable;
};

class ThingTemplate
{
public:
	ThingTemplate *getFinalOverride();
	const ThingTemplate *getOverride() const
	{
		return m_nextOverride ? m_nextOverride->getFinalOverride() : this;
	}
	unsigned int getKindOfWord(int word) const { return m_kindof[word]; }

private:
	void *m_vtable;
	ThingTemplate *m_nextOverride;
	unsigned char m_unmodelled08[0xC8 - 0x08];
	unsigned int m_kindof[4];		// +0xC8 kind-of bit set
};

#define THING_TU_MEMBERS \
	const ThingTemplate *getTemplate() const \
	{ \
		return *reinterpret_cast<const OVERRIDE<ThingTemplate> *>(&m_template); \
	}
#define OBJECT_TU_MEMBERS \
	void rva001CA2E0();
#include "object.h"
#undef OBJECT_TU_MEMBERS
#undef THING_TU_MEMBERS

class ShroudObjectClient;
class ShroudManager
{
public:
	class Data;

	void Rva008F73A0RegisterObject(ShroudObjectClient *obj);
};

class ShroudManager::Data
{
public:
	void makeDirty();
};

class PartitionManager
{
public:
	void rva009F2660(void *handle);
};

class CollisionManager
{
public:
	void rva009A2590(void *collidable);
};

struct Rva002E32A0IdOwner;
class Rva002E4030LuaHost
{
public:
	void updateObjectGlobal(Rva002E32A0IdOwner *object);
};
class LuaScriptEngine;

struct TAiData
{
	unsigned char m_unmodelled00[0xB5];
	Bool m_targetDispatchEnabled;	// +0xB5
};

class AI
{
public:
	unsigned char m_unmodelled00[0x14];
	TAiData *m_aiData;				// +0x14
};

extern ShroudManager *TheShroudManager;
extern PartitionManager *ThePartitionManager;
extern CollisionManager *TheCollisionManager;
extern LuaScriptEngine *TheLuaScriptEngine;
extern AI *TheAI;
extern "C" bool __identifier("?g012F08A0@@3URva0038C1E0@@A");
#define g_aiTargetDispatchSuppressed __identifier("?g012F08A0@@3URva0038C1E0@@A")

// ?rva001CA2E0@Object@@QAEXXZ
void Object::rva001CA2E0()
{
	if (getTemplate()->getKindOfWord(2) & (1u << 24))
	{
		if (!(getTemplate()->getKindOfWord(3) & (1u << 24)))
			return;
		if (TheShroudManager && !m_partitionData)
		{
			TheShroudManager->Rva008F73A0RegisterObject(reinterpret_cast<ShroudObjectClient *>(&m_secondaryVfptr064));
			m_unmodelled345[0x368 - 0x345] = true;
		}
		if (m_partitionData)
			reinterpret_cast<ShroudManager::Data *>(m_partitionData)->makeDirty();
		return;
	}

	if (!(getTemplate()->getKindOfWord(0) & (1u << 25)))
	{
		if (TheShroudManager && !m_partitionData)
			TheShroudManager->Rva008F73A0RegisterObject(reinterpret_cast<ShroudObjectClient *>(&m_secondaryVfptr064));
		if (m_partitionData)
			reinterpret_cast<ShroudManager::Data *>(m_partitionData)->makeDirty();
		if (ThePartitionManager)
			ThePartitionManager->rva009F2660(&m_secondaryVfptr06C);
	}

	Bool collides = !((getTemplate()->getKindOfWord(0) >> 30) & 1);
	if (g_aiTargetDispatchSuppressed)
		collides = false;

	if (!(getTemplate()->getKindOfWord(3) & 0x1000) || TheAI->m_aiData->m_targetDispatchEnabled)
	{
		if (collides && TheCollisionManager)
			TheCollisionManager->rva009A2590(this != 0 ? &m_secondaryVfptr070 : 0);
	}

	if (TheLuaScriptEngine)
		((Rva002E4030LuaHost *)TheLuaScriptEngine)->updateObjectGlobal((Rva002E32A0IdOwner *)this);

	m_unmodelled345[0x368 - 0x345] = true;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?getFinalOverride@ThingTemplate@@QAEPAV1@XZ=?getFinalOverride@Overridable@@QBEPBV1@XZ")
#pragma comment(linker, "/alternatename:?rva009F2660@PartitionManager@@QAEXPAX@Z=?m@Gen_009f2660@@QAEXXZ")
