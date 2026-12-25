// cl: /DNDEBUG /DWIN32 /MD /EHsc- /D_STLP_USE_STATIC_LIB
// stlport
//
// Object member 0x001C7200: re-registers the object's pathfinding goal, clears
// the goals of the objects the pathfinder reports around it, and stops its own
// locomotor.  Its caller 0x001CFF30 proves the receiver and the empty argument
// list.  No evidence names it.

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>

#include "../../../../Libraries/Include/Lib/Coord3D.h"

typedef unsigned char Bool;
typedef unsigned int ObjectID;

class Object;

template <int N>
class Rva001C7200ObjectSlots : public Rva001C7200ObjectSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva001C7200ObjectSlots<0>
{
};

template <int N>
class Rva001C7200AISlots : public Rva001C7200AISlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class Rva001C7200AISlots<0>
{
};

class PhysicsBehavior
{
public:
	unsigned char m_unreconstructed_000[0x5c];
	unsigned char m_byte5C;
};

class AIUpdateInterface : public Rva001C7200AISlots<122>
{
public:
	virtual void setLocomotorGoalNone(void) = 0;
};

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"

class Pathfinder
{
public:
	void removeGoal(Object *object);
	void updateGoal003E9720(Object *object, const Coord3D *position, PathfindLayerEnum layer,
		const char *file, int line);
};

// Fills the list with up to 16 object ids and returns how many it found.
class Rva003E4680Pathfinder
{
public:
	int rva003E4680(Object *object, const Coord3D *position, ObjectID *found);
};

class AI
{
public:
	Pathfinder *pathfinder(void)
	{
		return m_pathfinder;
	}

private:
	unsigned char m_unreconstructed_000[0x0c];
	Pathfinder *m_pathfinder;
};

extern AI *TheAI;

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>,
	_STL::equal_to<ObjectID> > ObjectPtrHash;

class Rva00367E30Logic
{
public:
	Object *findObjectByID(ObjectID id)
	{
		if (id == 0)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}

	unsigned char m_unreconstructed_000[0xb0];
	ObjectPtrHash m_objHash;
};

class GameLogic;
extern GameLogic *TheGameLogic;
#define g_gameLogicObjects ( (Rva00367E30Logic *)TheGameLogic )

class Object : public Rva001C7200ObjectSlots<24>
{
public:
	virtual void slot24(void) = 0;

	void rva001c7200(void);

private:
	unsigned char m_unreconstructed_004[0x38 - 0x04];
	Coord3D m_position;
	unsigned char m_unreconstructed_044[0x90 - 0x44];
	unsigned int m_status;
	unsigned char m_unreconstructed_094[0x204 - 0x94];
	AIUpdateInterface *m_ai;
	PhysicsBehavior *m_physics;
	unsigned char m_unreconstructed_20c[0x314 - 0x20c];
	int m_layer;
	unsigned char m_unreconstructed_318[0x344 - 0x318];
	Bool m_privateStatus;
	unsigned char m_unreconstructed_345[0x3a8 - 0x345];
	Bool m_forceGroundLayer;
};

void Object::rva001c7200(void)
{
	ObjectID objects[16];
	int count = ((Rva003E4680Pathfinder *)TheAI->pathfinder())->rva003E4680(this, &m_position, objects);
	int layer = m_forceGroundLayer ? 1 : m_layer;
	TheAI->pathfinder()->updateGoal003E9720(this, &m_position, (PathfindLayerEnum)layer, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Object.cpp", 1700);

	for (int i = 0; i < count; ++i)
	{
		Object *candidate = g_gameLogicObjects->findObjectByID(objects[i]);
		if (candidate == 0)
			continue;
		if (candidate->m_status & 0x10000000)
			continue;
		if (candidate->m_privateStatus & 1)
			continue;
		PhysicsBehavior *physics = candidate->m_physics;
		if (physics != 0 && physics->m_byte5C != 0)
			continue;
		TheAI->pathfinder()->removeGoal(candidate);
		candidate->slot24();
	}

	AIUpdateInterface *ai = m_ai;
	if (ai)
		ai->setLocomotorGoalNone();
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?rva003E4680@Rva003E4680Pathfinder@@QAEHPAVObject@@PBUCoord3D@@PAI@Z=?rva003E4680@Pathfinder@@QAEHPAVObject@@PAVCoord3D@@PAX@Z")
