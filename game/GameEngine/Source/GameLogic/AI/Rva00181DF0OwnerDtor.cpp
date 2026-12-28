// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>
//
// Retail 0x00181DF0: virtual destructor of the owner that lazily holds the
// 0x1C inner at +0x54.  Guarded delete of that pointer, then the inlined
// destructor of a 12-byte-element vector at +0x44, then the base destructor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00181EC0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@AIStateMachine@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@Rva001703C0AIStateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "??1AIStateMachine@@MAE@XZ" )() throw( ... );
extern "C" void __identifier( "?resetToDefaultState@AIStateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@AIStateMachine@@UAE?AW4StateReturnType@@I@Z" )() throw( ... );
extern "C" void __identifier( "?create@Rva00184C00AttackMachineFactory@@QAEPAVAIAttackThenIdleStateMachine@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva0016FAA0@AIStateMachine@@QAEPAVAIGuardMachine@@XZ" )() throw( ... );
extern "C" void __identifier( "?isInIdleState@StateMachine@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?testChildOrOwner@Rva0016AE80Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

struct Rva00181DF0Elem
{
	int m_0;
	int m_1;
	int m_2;
};

class Rva00181DF0Vec
{
public:
	~Rva00181DF0Vec()
	{
		Rva00181DF0Elem *start = m_start;

		if ( start )
			_STL::__node_alloc<true, 0>::deallocate(
				start, sizeof( Rva00181DF0Elem ) * ( m_end - start ) );
	}

	Rva00181DF0Elem *m_start;
	Rva00181DF0Elem *m_finish;
	Rva00181DF0Elem *m_end;
};

struct Rva00181DF0Owned
{
	virtual ~Rva00181DF0Owned();
};

// 0x00031D5E is retail's ILT to the matched StateMachine destructor
// (??1StateMachine@@MAE@XZ at 0x000A1130); the base is retail's real
// StateMachine, whose destructor is protected.
class StateMachine
{
protected:
	virtual ~StateMachine();
public:
	BFME_TABLE_BASE
	virtual void stateMachineSlot01() = 0;
	virtual void stateMachineSlot02() = 0;
	virtual void stateMachineSlot03() = 0;
	virtual void stateMachineSlot04() = 0;
	virtual void stateMachineSlot05() = 0;
	virtual void stateMachineSlot06() = 0;
	virtual void stateMachineSlot07() = 0;
	virtual void stateMachineSlot08() = 0;
	virtual void stateMachineSlot09() = 0;
	virtual void stateMachineSlot10() = 0;
	virtual void stateMachineSlot11() = 0;
	virtual void stateMachineSlot12() = 0;
	virtual void stateMachineSlot13() = 0;
	virtual void stateMachineSlot14() = 0;
	virtual void stateMachineSlot15() = 0;
};

class Rva00181DF0Owner : public StateMachine
{
public:
	virtual ~Rva00181DF0Owner();

private:
	char m_pad[ 0x40 ];
	Rva00181DF0Vec m_vec;
	char m_gap[ 4 ];
	Rva00181DF0Owned *m_inner;
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva00181EC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?xfer@AIStateMachine@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot04, StateMachine, "?updateStateMachine@Rva001703C0AIStateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot05, StateMachine, "??1AIStateMachine@@MAE@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot06, StateMachine, "?resetToDefaultState@AIStateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot07, StateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot08, StateMachine, "?setState@AIStateMachine@@UAE?AW4StateReturnType@@I@Z" )
	BFME_TABLE_SLOT( stateMachineSlot09, StateMachine, "?create@Rva00184C00AttackMachineFactory@@QAEPAVAIAttackThenIdleStateMachine@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot10, StateMachine, "?rva0016FAA0@AIStateMachine@@QAEPAVAIGuardMachine@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot11, StateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot12, StateMachine, "?testChildOrOwner@Rva0016AE80Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot13, StateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot14, StateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot15, StateMachine, "?halt@StateMachine@@UAEXXZ" )
};

Rva00181DF0Owner::~Rva00181DF0Owner()
{
	if ( m_inner != 0 )
	{
		delete m_inner;
		m_inner = 0;
	}
}
