// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two AIGuard states whose empty
// complete destructors tail-call State. Exact named constructors install the
// dedicated vtables and their slot-zero ILTs route to these wrappers.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onEnter@State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@State@@UAEXW4StateExitType@@@Z" )() throw( ... );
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
extern "C" void __identifier( "?setFlag@AddressState0015BDC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0015d100@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoIN@BfmeThingIN@@QAEXPAVBfmeTargetIN@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardAttackAggressorState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStop@Gen_0015BD10@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeStepXQ@BfmeHostXQ@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setFlag@AddressState0015BB30@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0015CF40Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoHQ@BfmeThingHQ@@QAEXPAVBfmeTargetHQ@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardOuterState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDropJG@BfmeThingJG@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGuardOuterState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

class AIGuardOuterState
{
protected:
	virtual ~AIGuardOuterState();
private:
	friend void forceAIGuardOuterStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardOuterStateSlot01, AIGuardOuterState, "?setFlag@AddressState0015BB30@@QAEXXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot02, AIGuardOuterState, "?name@Rva0015CF40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot03, AIGuardOuterState, "?bfmeGoHQ@BfmeThingHQ@@QAEXPAVBfmeTargetHQ@@@Z" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot04, AIGuardOuterState, "?onEnter@AIGuardOuterState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot05, AIGuardOuterState, "?bfmeDropJG@BfmeThingJG@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot06, AIGuardOuterState, "?update@AIGuardOuterState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot07, AIGuardOuterState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot08, AIGuardOuterState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot09, AIGuardOuterState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot10, AIGuardOuterState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot11, AIGuardOuterState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot12, AIGuardOuterState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot13, AIGuardOuterState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot14, AIGuardOuterState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot15, AIGuardOuterState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardOuterStateSlot16, AIGuardOuterState, "?rva000A1AE0@State@@UAEXXZ" )
};

// The destructors are implicit: retail ~AIGuardAttackAggressorState at 0x0015E6B0 (own ILT 0x00016900) is each a bare tail jump to
// State::~State (ILT 0x00016725) with no vptr reset, the shape VC7.1 gives an
// implicit virtual destructor; every ILT here is ilt_oracle CONFIRMED exact.

class State
{
public:
	virtual ~State();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	virtual void stateSlot02() = 0;
	virtual void stateSlot03() = 0;
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@State@@UAEXW4StateExitType@@@Z" )
	virtual void stateSlot06() = 0;
	BFME_TABLE_SLOT( stateSlot07, State, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot08, State, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot09, State, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot10, State, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot11, State, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot12, State, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot13, State, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot14, State, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot15, State, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( stateSlot16, State, "?rva000A1AE0@State@@UAEXXZ" )
};

class AIGuardAttackAggressorState : public State
{
private:
	friend void forceAIGuardAttackAggressorStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?setFlag@AddressState0015BDC0@@QAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?m@Gen_0015d100@@QAEIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeGoIN@BfmeThingIN@@QAEXPAVBfmeTargetIN@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIGuardAttackAggressorState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?bfmeStop@Gen_0015BD10@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?bfmeStepXQ@BfmeHostXQ@@QAEHXZ" )
};

void forceAIGuardOuterStateDeletingDestructor()
{
	AIGuardOuterState value;
}

void forceAIGuardAttackAggressorStateDeletingDestructor()
{
	AIGuardAttackAggressorState value;
}
