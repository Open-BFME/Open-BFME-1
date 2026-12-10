// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "ascii_string.h"

class StateMachine;

class AIInternalMoveToState
{
public:
	AIInternalMoveToState( void *machine, AsciiString name );
};

// The constructor installs the class vtable, pinned as ??_7AIFollowWaypointPathState@@6B@
// (symbols.csv) and emitted by AIFollowWaypointPathStateDeletingDestructor.cpp.
extern "C" int __identifier("??_7AIFollowWaypointPathState@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIFollowWaypointPathState : public AIInternalMoveToState
{
public:
	AIFollowWaypointPathState( StateMachine *machine, bool asGroup );

private:
	int *volatile m_vftable;
	char m_baseFields[ 0x4C ];
	volatile int m_groupOffsetX;
	volatile int m_groupOffsetY;
	volatile int m_angle;
	volatile int m_framesSleeping;
	volatile int m_currentWaypoint;
	volatile int m_priorWaypoint;
	volatile bool m_appendGoalPosition;
	volatile bool m_moveAsGroup;
	volatile bool m_isFollowWaypointPathState;
};

AIFollowWaypointPathState::AIFollowWaypointPathState( StateMachine *machine, bool asGroup )
	: AIInternalMoveToState( machine, AsciiString( "AIFollowWaypointPathState" ) )
{
	bool savedAsGroup = asGroup;
	m_vftable = __identifier("??_7AIFollowWaypointPathState@@6B@");
	m_groupOffsetX = 0;
	m_groupOffsetY = 0;
	m_angle = 0;
	m_framesSleeping = 0;
	m_currentWaypoint = 0;
	m_priorWaypoint = 0;
	m_appendGoalPosition = false;
	m_moveAsGroup = savedAsGroup;
	m_isFollowWaypointPathState = true;
}
