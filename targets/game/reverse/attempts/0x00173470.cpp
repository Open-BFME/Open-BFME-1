// ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ
// partial score=0.971 date=2026-12-02
// cl: /DNDEBUG /MD /EHsc
// readable body of ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ: game/GameEngine/Source/GameLogic/AI/AIStates.cpp
//
// Retail 0x00173470..0x001735B2 (322 B).  [BFME 2 donor] Zero Hour's
// AIMoveToState::onEnter with BFME 1's differences: no RIDER8 debug hook, no
// formation-speed tail (BFME 1 predates both), and BFME 1's own offsets
// (machine +0x1C, m_goalPosition +0x24, m_adjustsDestinations +0x4C,
// owner +0x10, template +0x4, id +0x74, position +0x38, geometry +0xAC,
// m_ai +0x204, m_kindof +0xC8).
//
// Every call retail makes lands on an ILT thunk (0x0000E570 getGoalObject,
// 0x0001A36B getIgnoredObstacleID, 0x000022BB getFinalOverride,
// 0x0003A17A _bfmeRetailCritterDesyncLog), so each callee is declared with its
// real name and bound to the thunk with /alternatename; that keeps both the
// rel32 fields and the names honest.  The base call at +0x11B is a real tail
// jump to the matched AIInternalMoveToState::onEnter thunk at 0x00021E27.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/Enums/StateReturnType.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Object;
class StateMachine;
class AIUpdateInterface;
class ThingTemplate;
class Overridable;
class GeometryInfo;
class CRCParameterCheck;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/System/GeometryInfo.h
class GeometryInfo
{
public:
	Real getMaxHeightAbovePosition() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
public:
	int getIgnoredObstacleID();

	unsigned char m_aiFields00[0x164];
};

#pragma comment(linker, "/alternatename:?getIgnoredObstacleID@AIUpdateInterface@@QAEHXZ=?j_0001a36b@@YAXXZ")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual void slot00();

	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	Overridable *m_nextOverride;
};

#pragma comment(linker, "/alternatename:?getFinalOverride@Overridable@@QBEPBV1@XZ=?j_000022bb@@YAXXZ")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	unsigned char m_templateFields08[0xc0];
	unsigned int m_kindof;
};

// retail KINDOF_PROJECTILE is bit 0x02000000 of ThingTemplate::m_kindof
#define BFME_KINDOF_PROJECTILE 0x02000000u

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
// and .../GameEngine/Include/GameLogic/Object.h -- every offset below is
// retail-proven by the matched bodies this state machine already has.
class Object
{
public:
	AIUpdateInterface *getAI() const
	{
		return *(AIUpdateInterface **)((char *)this + 0x204);
	}

	unsigned int getID() const
	{
		return *(unsigned int *)((char *)this + 0x74);
	}

	Coord3D *getPosition()
	{
		return (Coord3D *)((char *)this + 0x38);
	}

	GeometryInfo *getGeometryInfo()
	{
		return (GeometryInfo *)((char *)this + 0xac);
	}

@@ACCESS@@
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	virtual void slot00();

	Object *getGoalObject();
	Object *getOwner() { return m_owner; }
	Coord3D *getGoalPosition() { return &m_goalPosition; }

	unsigned char m_machineFields04[0x0c];
	Object *m_owner;
	unsigned char m_machineFields14[0x10];
	Coord3D m_goalPosition;
};

#pragma comment(linker, "/alternatename:?getGoalObject@StateMachine@@QAEPAVObject@@XZ=?j_0000e570@@YAXXZ")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();

	Object *getMachineOwner() { return m_machine->getOwner(); }
	Object *getMachineGoalObject() { return m_machine->getGoalObject(); }
	Coord3D *getMachineGoalPosition() { return m_machine->getGoalPosition(); }
	void setAdjustsDestination(Bool value) { m_adjustDestinations = value; }

	unsigned char m_stateFields04[0x18];
	StateMachine *m_machine;
	unsigned char m_stateFields20[4];
	Coord3D m_goalPosition;
	unsigned char m_stateFields30[0x1c];
	Bool m_adjustDestinations;
};

class AIMoveToState : public AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
};

// The debug-report hook BFME wraps its state logging in: a global enable byte,
// a context pointer, and the report call reached through its ILT thunk.
extern bool Glo012F0239;
extern CRCParameterCheck *TheCRCParameterCheck;
extern void j_0003a17a(void);

typedef void (__cdecl *DebugLogFunction)(void *, const char *);

// ?onEnter@AIMoveToState@@UAE?AW4StateReturnType@@XZ
StateReturnType AIMoveToState::onEnter()
{
	if (Glo012F0239 && TheCRCParameterCheck)
		((DebugLogFunction)j_0003a17a)(TheCRCParameterCheck,
			"CritterDesync: setAdjustDestination(TRUE) 4");

	setAdjustsDestination(true);

	AIUpdateInterface *ai = getMachineOwner()->getAI();
	if (getMachineGoalObject())
	{
		if (ai && getMachineGoalObject()->getID() == ai->getIgnoredObstacleID())
		{
			if (Glo012F0239 && TheCRCParameterCheck)
				((DebugLogFunction)j_0003a17a)(TheCRCParameterCheck,
					"CritterDesync: setAdjustDestination(FALSE) 5");
			setAdjustsDestination(false);
		}
	}

	if (getMachineGoalObject())
	{
		m_goalPosition = *getMachineGoalObject()->getPosition();
		if (getMachineOwner()->isKindOf(BFME_KINDOF_PROJECTILE))
		{
			Real halfHeight =
				getMachineGoalObject()->getGeometryInfo()->getMaxHeightAbovePosition() / 2.0f;
			m_goalPosition.z += halfHeight;
			if (getMachineGoalObject()->getPosition()->z < m_goalPosition.z)
				m_goalPosition.z += halfHeight;
		}
	}
@@ELSE@@

	return AIInternalMoveToState::onEnter();
}
