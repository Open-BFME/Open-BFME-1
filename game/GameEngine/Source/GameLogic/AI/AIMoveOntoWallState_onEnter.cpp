// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

#include "../../../Include/Common/Enums/StateReturnType.h"




class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Source/math/MathCoord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual StateReturnType initDefaultState();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void setGoalObject( const Object *object );
	virtual void slot15();

	public:
	unsigned char m_machineFields[ 0x0C ];
	Object *m_owner;
	unsigned char m_machineFields14[ 0x10 ];
	Coord3D m_goalPosition;
	unsigned char m_machineTail[ 0x14 ];

	public:
	Object *getOwner() const { return m_owner; }
};

class MoveOntoWallStateMachine : public StateMachine
{
public:
	MoveOntoWallStateMachine( Object *, AsciiString );
};

class AIMoveOntoWallState
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual StateReturnType onEnter();

private:
	unsigned char m_stateFields[ 0x18 ];
	StateMachine *m_machine;
	unsigned char m_stateFields20[ 4 ];
	MoveOntoWallStateMachine *m_moveMachine;
};

// Retail reaches these members through ILT thunks: the call sites resolve to
// 0x0000E570 (getGoalObject) and 0x0000314D (setGoalPosition).
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);
extern void j_0000314d();

// ?onEnter@AIMoveOntoWallState@@UAE?AW4StateReturnType@@XZ
StateReturnType AIMoveOntoWallState::onEnter()
{
	typedef Object *(StateMachine::*GetGoalObject)();
	union { void (*fn)(); GetGoalObject call; } getGoalObject = { __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ") };
	typedef void (StateMachine::*SetGoalPosition)( const Coord3D * );
	union { void (*fn)(); SetGoalPosition call; } setGoalPosition = { j_0000314d };

	m_moveMachine = new MoveOntoWallStateMachine(
		m_machine->getOwner(), AsciiString( "MoveOntoWallStateMachine" ) );
	m_moveMachine->setGoalObject( (m_machine->*getGoalObject.call)() );
	(m_moveMachine->*setGoalPosition.call)( &m_machine->m_goalPosition );
	m_moveMachine->initDefaultState();
	return STATE_CONTINUE;
}
