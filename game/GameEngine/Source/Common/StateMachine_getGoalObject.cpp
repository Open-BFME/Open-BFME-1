// cl: /DNDEBUG /MD /EHsc
// readable body of ?getGoalObject@StateMachine@@: game/GameEngine/Source/Common/StateMachine.cpp

// StateMachine::getGoalObject, retail 0x000A1490. Sixteen bytes: read the goal
// id at +0x20 and hand it to TheGameLogic's lookup, as a tail call - the id is
// pushed before the global is even loaded, and nothing is done with the result.
// Its const overload (retail 0x000A14B0) is the same sixteen bytes, and
// isGoalObjectDestroyed (retail 0x000A1D80) inlines it.
// Identity: targets/game/reverse/identity_evidence/000a1d80-statemachine-goal-accessors.md

#include "../../Include/Common/ScalarTypes.h"

typedef int ObjectID;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
// Only the private status byte is modelled; BFME's Object keeps it at +0x344.
class Object
{
public:
	unsigned char m_unmodelled_000[ 0x344 ];
	UnsignedByte m_privateStatus;			// +0x344, bit 0 EFFECTIVELY_DEAD
};

class State;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	Object *findObjectByID( ObjectID id );
};

extern GameLogic *TheGameLogic;				// 0x012F0898

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	virtual void halt( void );
	Object *getGoalObject( void );
	const Object *getGoalObject( void ) const;
	Bool isGoalObjectDestroyed( void ) const;

private:
	unsigned char m_unmodelled_00[ 0x18 ];
	State *m_currentState;				// +0x1c
	ObjectID m_goalObjectID;				// +0x20
	unsigned char m_unmodelled_24[ 0x1c ];
	unsigned char m_locked;				// +0x40
};

// ?getGoalObject@StateMachine@@QAEPAVObject@@XZ
Object *StateMachine::getGoalObject( void )
{
	return TheGameLogic->findObjectByID( m_goalObjectID );
}

// ?getGoalObject@StateMachine@@QBEPBVObject@@XZ
const Object *StateMachine::getGoalObject( void ) const
{
	return TheGameLogic->findObjectByID( m_goalObjectID );
}

// ?isGoalObjectDestroyed@StateMachine@@QBE_NXZ
// Zero Hour returns getGoalObject() == NULL; BFME also reports a goal that is
// still found but already effectively dead (private status bit 0).
Bool StateMachine::isGoalObjectDestroyed( void ) const
{
	if (m_goalObjectID == 0)
	{
		return false; // never had a goal object
	}
	const Object *goal = getGoalObject();
	if (goal == 0)
	{
		return true;
	}
	return (goal->m_privateStatus & 1) ? true : false;
}

// Retail 0x000A00A0 is one 12-byte body through RET at +0x0b.
// Identity/extent: targets/game/reverse/identity_evidence/000a00a0-halt.md
void StateMachine::halt( void )
{
	m_locked = 1;
	m_currentState = 0; // Halt does not call the current state's onExit.
}
