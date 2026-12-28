// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "../../../../../../../inputs/reference/shims/stringinline/StringInline.h"

class Object;
class State;

typedef unsigned int StateID;
typedef bool (*StateTransFuncPtr)(State *, void *);

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GActAsDozerState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002C91E0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c91c0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva002C91D0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c8260@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002C8280@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002C8270@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GActAsSupplyTruckState@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?b_002c9250@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C9230@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C9240@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002C8290@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva002C82B0@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002c82a0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@WorkerStateMachine@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002C8130Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002C8140CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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

struct StateConditionInfo
{
	StateTransFuncPtr test;
	StateID toStateID;
	void *userData;

	StateConditionInfo(StateTransFuncPtr t, StateID id, void *ud)
		: test(t), toStateID(id), userData(ud)
	{
	}
};

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase(void *machine, AsciiString name);
	virtual void stateAnchor() = 0;

private:
	unsigned char m_stateData[0x20];
public:
	BFME_TABLE_BASE
	virtual void rva000A19E0StateBaseSlot01() = 0;
	virtual void rva000A19E0StateBaseSlot02() = 0;
	virtual void rva000A19E0StateBaseSlot03() = 0;
	virtual void rva000A19E0StateBaseSlot04() = 0;
	virtual void rva000A19E0StateBaseSlot05() = 0;
	virtual void rva000A19E0StateBaseSlot06() = 0;
	virtual void rva000A19E0StateBaseSlot07() = 0;
	virtual void rva000A19E0StateBaseSlot08() = 0;
	virtual void rva000A19E0StateBaseSlot09() = 0;
	virtual void rva000A19E0StateBaseSlot10() = 0;
	virtual void rva000A19E0StateBaseSlot11() = 0;
	virtual void rva000A19E0StateBaseSlot12() = 0;
	virtual void rva000A19E0StateBaseSlot13() = 0;
	virtual void rva000A19E0StateBaseSlot14() = 0;
	virtual void rva000A19E0StateBaseSlot15() = 0;
	virtual void rva000A19E0StateBaseSlot16() = 0;
};



class StateMachine
{
public:
	StateMachine(Object *owner, AsciiString name, bool flag);

protected:
	// retail declares the virtual destructor protected; that access level is
	// part of the mangled name the compiler-emitted cleanup path calls.
	virtual ~StateMachine();
	void defineState(StateID id, State *state, StateID successID,
		StateID failureID, const StateConditionInfo *conditions);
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

// Retail reaches the base constructor through the incremental-link thunk
// j_0000f123, but the call is emitted from a constructor initializer list, so
// the compiler must name StateMachine::StateMachine and there is no spelling
// of the base ctor call that names the thunk instead.  Kept deliberately.
#pragma comment(linker, "/alternatename:??0StateMachine@@QAE@PAVObject@@VAsciiString@@_N@Z=?j_0000f123@@YAXXZ")

// Retail calls defineState through the incremental-link thunk j_0003d1b3; the
// union in the constructor routes the member call straight to the thunk.
extern void j_0003d1b3();

// The state-condition callbacks are stored as function pointers whose retail
// addresses are the ILT thunks 0x0000A27C (recorded as
// WorkerStateMachine::supplyTruckSubMachineWantsToEnter) and
// 0x0042D998 (?supplyTruckSubMachineReadyToLeave@WorkerStateMachine@@SA_NPAVState@@PAX@Z).
// retired debt: ?j_0002d998@@YAXXZ replaced with ?supplyTruckSubMachineReadyToLeave@WorkerStateMachine@@SA_NPAVState@@PAX@Z

class ActAsDozerState : public Rva000A19E0StateBase
{
public:
	ActAsDozerState(StateMachine *machine)
		: Rva000A19E0StateBase(machine, AsciiString("ActAsDozerState"))
	{
	}
public:
	BFME_TABLE_SLOT( stateAnchor, Rva000A19E0StateBase, "??_GActAsDozerState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?Rva002C91E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?m@Gen_002c91c0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?m@Rva002C91D0@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?m@Gen_002c8260@@QAEHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?Rva002C8280@@YGXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?Rva002C8270@@YAHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

class ActAsSupplyTruckState : public Rva000A19E0StateBase
{
public:
	ActAsSupplyTruckState(StateMachine *machine)
		: Rva000A19E0StateBase(machine, AsciiString("ActAsSupplyTruckState"))
	{
	}
public:
	BFME_TABLE_SLOT( stateAnchor, Rva000A19E0StateBase, "??_GActAsSupplyTruckState@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot01, Rva000A19E0StateBase, "?b_002c9250@@YAXXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot02, Rva000A19E0StateBase, "?method@Rva002C9230@@QBEHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot03, Rva000A19E0StateBase, "?method@Rva002C9240@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot04, Rva000A19E0StateBase, "?Rva002C8290@@YAHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot05, Rva000A19E0StateBase, "?Rva002C82B0@@YGXH@Z" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot06, Rva000A19E0StateBase, "?m@Gen_002c82a0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot07, Rva000A19E0StateBase, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot08, Rva000A19E0StateBase, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot09, Rva000A19E0StateBase, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot10, Rva000A19E0StateBase, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot11, Rva000A19E0StateBase, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot12, Rva000A19E0StateBase, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot13, Rva000A19E0StateBase, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot14, Rva000A19E0StateBase, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot15, Rva000A19E0StateBase, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva000A19E0StateBaseSlot16, Rva000A19E0StateBase, "?rva000A1AE0@State@@UAEXXZ" )
};

class WorkerStateMachine : public StateMachine
{
public:
	WorkerStateMachine(Object *owner);

	static bool supplyTruckSubMachineWantsToEnter(State *thisState, void *userData);
	static bool supplyTruckSubMachineReadyToLeave(State *thisState, void *userData);
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?loadPostProcess@WorkerStateMachine@@MAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva002C8130Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva002C8140CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot04, StateMachine, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineSlot05, StateMachine, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot06, StateMachine, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot07, StateMachine, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot08, StateMachine, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( stateMachineSlot09, StateMachine, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot10, StateMachine, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineSlot11, StateMachine, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot12, StateMachine, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateMachineSlot13, StateMachine, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot14, StateMachine, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( stateMachineSlot15, StateMachine, "?halt@StateMachine@@UAEXXZ" )
};

WorkerStateMachine::WorkerStateMachine(Object *owner)
	: StateMachine(owner, AsciiString("WorkerStateMachine"), false)
{
	typedef void (StateMachine::*Define)(StateID, State *, StateID, StateID,
		const StateConditionInfo *) const;
	union { void (*fn)(); Define call; } define = { j_0003d1b3 };

	static const StateConditionInfo asDozerConditions[] =
	{
		StateConditionInfo(&WorkerStateMachine::supplyTruckSubMachineWantsToEnter, 1, 0),
		StateConditionInfo(0, 0, 0)
	};

	static const StateConditionInfo asTruckConditions[] =
	{
		StateConditionInfo(&WorkerStateMachine::supplyTruckSubMachineReadyToLeave, 0, 0),
		StateConditionInfo(0, 0, 0)
	};

	(this->*define.call)(0, (State *)new ActAsDozerState(this), 999999, 999999,
		asDozerConditions);
	(this->*define.call)(1, (State *)new ActAsSupplyTruckState(this), 999999, 999999,
		asTruckConditions);
}
