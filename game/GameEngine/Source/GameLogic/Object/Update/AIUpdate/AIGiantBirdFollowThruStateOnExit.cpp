// cl: /DNDEBUG /MD /EHsc /Igame
// AIGiantBirdFollowThruState::onExit, retail RVA 0x002BEE90, from
// GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate.cpp line 1256 (the retail
// __FILE__ literal this body hands to Pathfinder::updateGoal).
//
// Identity: the constructor at 0x002BEC00 -- already in the ledger as
// ??0AIGiantBirdFollowThruState@@QAE@PAX_N@Z, and self-naming with the literal
// "AIGiantBirdFollowThruState" -- stores vftable 0x010C7968, whose slot 5 is
// this body.
//
// The state clears all four flight-condition groups, rebuilds the ground goal,
// then resets the attached locomotor's landing state.

#include "../../../../../Include/Common/ScalarTypes.h"


#include "../../../../../Include/Common/Enums/StateExitType.h"




#include "../../../../../../Libraries/Source/math/MathCoord3D.h"

// The condition-change notification is Object's own member: the call goes
// through ILT 0x0002191D, whose thunk jumps to
// ?notifyModelConditionChanged@Object@@QAEXXZ (0x001BE1C0).  The body reaches
// the object as a raw pointer, so the real header supplies the spelling and no
// AIUpdateInterface stands in for it.
#define OBJECT_TU_MEMBERS void notifyModelConditionChanged(void);
#include "GameEngine/Source/GameLogic/Object/object.h"

extern void j_00015d02();
// Retail calls updateGoal through ILT 0x000294E2 (?j_000294e2@@YAXXZ), whose
// jmp lands on the matched gen dump ?d_003e9720@@YAXXZ; nothing defines the
// pinned ?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z.
extern void j_000294e2();
class Pathfinder
{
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

class AIGiantBirdFollowThruState
{
public:
	virtual void onExit(StateExitType status);
};

// ?onExit@AIGiantBirdFollowThruState@@UAEXW4StateExitType@@@Z
void AIGiantBirdFollowThruState::onExit(StateExitType status)
{
	unsigned char *machine = *(unsigned char **)((unsigned char *)this + 0x1c);
	unsigned char *object = *(unsigned char **)(machine + 0x10);

	UnsignedInt flags = *(UnsignedInt *)(object + 0x114);
	if (flags & 0x10000000)
	{
		flags &= 0xefffffff;
		*(UnsignedInt *)(object + 0x114) = flags;
		((Object *)object)->notifyModelConditionChanged();
	}
	if (*(unsigned char *)(object + 0x11c) & 0x40)
	{
		flags = *(UnsignedInt *)(object + 0x11c) & 0xffffffbf;
		*(UnsignedInt *)(object + 0x11c) = flags;
		((Object *)object)->notifyModelConditionChanged();
	}
	if ((*(unsigned char *)(object + 0x118) >> 7) != 0)
	{
		flags = *(UnsignedInt *)(object + 0x118) & 0xffffff7f;
		*(UnsignedInt *)(object + 0x118) = flags;
		((Object *)object)->notifyModelConditionChanged();
	}
	flags = *(UnsignedInt *)(object + 0x120);
	if (flags & 0x20000)
	{
		flags &= 0xfffdffff;
		*(UnsignedInt *)(object + 0x120) = flags;
		((Object *)object)->notifyModelConditionChanged();
	}

	// Retail calls the incremental-link thunk 0x00015D02 (-> 0x003E3D20).
	typedef void (Pathfinder::*RemoveGoalFn)(Object *);
	union { void (*fn)(); RemoveGoalFn call; } removeGoal = { j_00015d02 };
	(TheAI->pathfinder()->*removeGoal.call)((Object *)object);
	typedef void (Pathfinder::*UpdateGoalFn)(Object *, const Coord3D *, int,
		const char *, Int);
	union { void (*fn)(); UpdateGoalFn call; } updateGoal = { j_000294e2 };
#line 1256 "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\GiantBirdAIUpdate.cpp"
	(TheAI->pathfinder()->*updateGoal.call)((Object *)object,
		(const Coord3D *)(object + 0x38), 1, __FILE__, __LINE__);

	unsigned char *locomotor = *(unsigned char **)(object + 0x204);
	if (locomotor != 0)
	{
		*(unsigned char *)(locomotor + 0x490) = 0;
		*(UnsignedInt *)(locomotor + 0x494) = 2;
	}
}
