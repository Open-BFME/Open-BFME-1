// cl: /DNDEBUG /MD /EHsc
//
// AIGiantBirdAttackState::onExit, retail RVA 0x002BEB50.  Vtable
// 0x010C78D8 slot 5 reaches this body through thunk 0x0003A201.  The
// constructor at 0x002BE400 installs that vtable and the update body at
// 0x002BEA50 reads the same current-weapon and firing-condition fields.

#include "../../../../../Include/Common/ScalarTypes.h"


enum StateExitType
{
	STATE_EXIT_UNKNOWN = 0
};

#include "../../../../../Include/Common/Enums/PathfindLayerEnum.h"




#include "../../../../../Include/Common/Enums/WeaponSlotType.h"




#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

class Object;

class Weapon
{
public:
	void reloadAmmo(const Object *object);
};

class Object
{
public:
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	void notifyModelConditionChanged();
};

extern void j_00015d02();
class Pathfinder
{
public:
	void updateGoal003E9720(Object *object, const Coord3D *position,
		PathfindLayerEnum layer, const char *file, Int line);
};

class AI
{
public:
	Pathfinder *pathfinder()
	{
		return *(Pathfinder **)((unsigned char *)this + 0x0c);
	}
};

extern AI *TheAI;

class AIGiantBirdAttackState
{
public:
	virtual void onExit(StateExitType status);
};

// ?onExit@AIGiantBirdAttackState@@UAEXW4StateExitType@@@Z
void AIGiantBirdAttackState::onExit(StateExitType status)
{
	unsigned char *machine = *(unsigned char **)((unsigned char *)this + 0x1c);
	unsigned char *object = *(unsigned char **)(machine + 0x10);

	UnsignedInt flags = *(UnsignedInt *)(object + 0x120);
	if (flags & 0x20000)
	{
		flags &= 0xfffdffff;
		*(UnsignedInt *)(object + 0x120) = flags;
		((Object *)object)->notifyModelConditionChanged();
	}

	unsigned char *ai = *(unsigned char **)(object + 0x204);
	if (ai != 0)
		*(UnsignedInt *)(ai + 0x3f0) &= 0xffffffdf;

	Weapon *weapon = ((Object *)object)->getCurrentWeapon((WeaponSlotType *)0);
	if (weapon != 0)
		weapon->reloadAmmo((const Object *)object);

	// Retail calls the incremental-link thunk 0x00015D02 (-> 0x003E3D20).
	typedef void (Pathfinder::*RemoveGoalFn)(Object *);
	union { void (*fn)(); RemoveGoalFn call; } removeGoal = { j_00015d02 };
	(TheAI->pathfinder()->*removeGoal.call)((Object *)object);
#line 1080 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\GiantBirdAIUpdate.cpp"
	TheAI->pathfinder()->updateGoal003E9720((Object *)object,
		(const Coord3D *)(object + 0x38), LAYER_GROUND, __FILE__, __LINE__);

	if (ai != 0)
		*(unsigned char *)(ai + 0x490) = 0;
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z=?j_000294e2@@YAXXZ")
