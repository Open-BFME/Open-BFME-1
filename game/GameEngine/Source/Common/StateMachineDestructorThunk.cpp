// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: clean ABI-slice reconstruction of StateMachine::~StateMachine.
// Retail 0x000A1130/224.  The BFME object has one base vptr, an STLport map
// at +0x04, and current state at +0x1c; the vendored StateMachine headers have
// a different multiple-inheritance layout, so this TU keeps only the proven
// destructor-facing slice.

#define _STLP_NO_EXCEPTIONS 1
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <map>

typedef unsigned int StateID;

#include "../../Include/Common/Enums/StateExitType.h"




#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva000A12A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?transfer@Rva000A1510Owner@@QAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setState@StateMachine@@QAEPAXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_000a1250@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isInIdleState@StateMachine@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva000A0080@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?halt@StateMachine@@UAEXXZ" )() throw( ... );

class State
{
protected:
	virtual ~State();

public:
	virtual void stateSlot02();
	virtual void stateSlot03();
	virtual void stateSlot04();
	virtual void stateSlot05();
	virtual void onExit(StateExitType status);

	void deleteInstance()
	{
		delete this;
	}
};

class StateMachineBase
{
public:
	virtual ~StateMachineBase() {}
public:
	BFME_TABLE_BASE
	virtual void stateMachineBaseSlot01() = 0;
	virtual void stateMachineBaseSlot02() = 0;
	virtual void stateMachineBaseSlot03() = 0;
};

// The target's two map helpers are the existing int-keyed STLport bodies at
// 0x000A0A60/0x000A0F40.  The dtor never reads the key, so this four-byte
// value shim preserves the proven node layout while selecting those helpers.
struct Gen_t_000a0f40_p4pod
{
	State *state;
};

typedef std::map<int, Gen_t_000a0f40_p4pod> StateMap;

class StateMachine : public StateMachineBase
{
protected:
	virtual ~StateMachine();

private:
	StateMap m_stateMap;
	void *m_owner;
	unsigned int m_sleepTill;
	StateID m_defaultStateID;
	State *m_currentState;
	unsigned int m_goalObjectID;
	unsigned char m_goalPosition[12];
	unsigned char m_locked;
	unsigned char m_defaultStateInited;
public:
	BFME_TABLE_SLOT( stateMachineBaseSlot01, StateMachineBase, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot02, StateMachineBase, "?name@Rva000A12A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot03, StateMachineBase, "?transfer@Rva000A1510Owner@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot04, StateMachineBase, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot05, StateMachineBase, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot06, StateMachineBase, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot07, StateMachineBase, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot08, StateMachineBase, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot09, StateMachineBase, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot10, StateMachineBase, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot11, StateMachineBase, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot12, StateMachineBase, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot13, StateMachineBase, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot14, StateMachineBase, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot15, StateMachineBase, "?halt@StateMachine@@UAEXXZ" )
};

// ??1StateMachine@@MAE@XZ
StateMachine::~StateMachine()
{
	if (m_currentState)
		m_currentState->onExit(EXIT_RESET);

	StateMap::iterator i;
	for (i = m_stateMap.begin(); i != m_stateMap.end(); ++i)
	{
		if ((*i).second.state)
			(*i).second.state->deleteInstance();
	}

	m_stateMap.clear();
	m_defaultStateID = 999999;
	m_currentState = 0;
}
