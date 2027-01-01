// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// Near-twin of AIGuardInnerState::AIGuardInnerState (twin 0x0015CE00,
// game/GameEngine/Source/GameLogic/AI/AIGuardStateConstructors.cpp): same
// State-derived constructor shape, but the trailing member here is stored as
// a full dword rather than a byte -- the one non-relocation byte the twin
// scan found.
//
// The name string, read straight from the retail rdata at the pushed
// literal address, is "AIGuardRetaliateAttackAggressorState" -- ZH's class of
// that exact name (GeneralsMD/.../AIGuardRetaliate.h:239) declares only
// `GuardRetaliateExitConditions m_exitConditions;` and
// `AIAttackState *m_attackState;`, one pointer after the exit-conditions
// block, but these bytes null TWO trailing dwords after that block (+0x40
// and +0x44). BFME evidently added a field to this class beyond the ZH
// declaration, so the class here is address-derived rather than claiming the
// ZH layout outright; the proven string is kept as evidence.

#include "StringInline.h"

class StateMachine;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State( StateMachine *machine, AsciiString name );
	virtual void stateAnchor();

private:
	char m_stateData[ 0x20 ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIGuardRetaliate.h
// The member's vtable is 0x01096518, whose slot 0 is
// GuardRetaliateExitConditions::shouldExit, not ExitConditions' 0x01096084.
class GuardRetaliateExitConditions
{
public:
	GuardRetaliateExitConditions() :
		m_conditionsToConsider( 0 ),
		m_attackGiveUpFrame( 0 ),
		m_radiusSqr( 0.0f )
	{
		{ Coord3D *const position = &m_center; position->x = 0.0f; position->y = 0.0f; position->z = 0.0f; }
	}

	virtual bool shouldExit( const StateMachine *machine ) const;

private:
	int m_conditionsToConsider;
	Coord3D m_center;
	float m_radiusSqr;
	unsigned int m_attackGiveUpFrame;
};

// address-derived: a GuardRetaliateExitConditions block plus two trailing
// pointer-sized members -- one more than ZH's declared
// AIGuardRetaliateAttackAggressorState.
class Rva0015F070GuardState : public State
{
public:
	Rva0015F070GuardState( StateMachine *machine );
	virtual bool isAttack() const;

private:
	GuardRetaliateExitConditions m_exitConditions;
	void *m_attackState;
	void *m_field44;
};

// @??0Rva0015F070GuardState@@QAE@PAVStateMachine@@@Z 0x0015F070
Rva0015F070GuardState::Rva0015F070GuardState( StateMachine *machine ) :
	State( machine, AsciiString( "AIGuardRetaliateAttackAggressorState" ) )
{
	m_attackState = 0;
	m_field44 = 0;
}
