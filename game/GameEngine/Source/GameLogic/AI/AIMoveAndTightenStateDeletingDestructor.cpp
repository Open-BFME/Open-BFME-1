// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIMoveAndTightenState's scalar-deleting destructor at retail
// 0x00185260 (30 bytes).  Its named constructor at 0x0017F390 installs the
// dedicated vtable 0x0109A2F0, whose slot zero routes through ILT 0x00035BB1.
// The wrapper's complete-dtor ILT 0x000174A9 reaches the existing
// AIInternalMoveToState teardown through the 5-byte thunk at 0x0017F440.
//
// The nearby 54-byte constructor at 0x0017F3F0 has the same vtable and the
// same +0x50/+0x54 field stores, but takes the shipped header's second
// (StateMachine *, const char *) overload.  It is not an address-derived
// base/derived alias: the derived AIMoveAwayFromRepulsorsState constructor at
// 0x0017F450 installs its distinct vtable 0x0109A368.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F340Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIInternalMoveToStateOnEnterShim@@QAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIInternalMoveToStateUpdateShim@@QAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017F3E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveAndTightenState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@Rva00173B20State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIPickUpCrateState@@MAE_NXZ" )() throw( ... );

// novtable: this one-slot view must not emit a rival copy of State's vftable.
class __declspec(novtable) State
{
public:
	virtual ~State();
public:
	BFME_TABLE_BASE
	virtual void stateSlot01() = 0;
	virtual void stateSlot02() = 0;
	virtual void stateSlot03() = 0;
	virtual void stateSlot04() = 0;
	virtual void stateSlot05() = 0;
	virtual void stateSlot06() = 0;
	virtual void stateSlot07() = 0;
	virtual void stateSlot08() = 0;
	virtual void stateSlot09() = 0;
	virtual void stateSlot10() = 0;
	virtual void stateSlot11() = 0;
	virtual void stateSlot12() = 0;
	virtual void stateSlot13() = 0;
	virtual void stateSlot14() = 0;
	virtual void stateSlot15() = 0;
	virtual void stateSlot16() = 0;
	virtual void stateSlot17() = 0;
};

class AIInternalMoveToState : public State
{
public:
	virtual ~AIInternalMoveToState();
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0014F340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?handle@Gen0016B140@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIInternalMoveToStateOnEnterShim@@QAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@AIInternalMoveToStateUpdateShim@@QAE?AW4StateReturnType@@XZ" )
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
	BFME_TABLE_SLOT( stateSlot17, State, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

class AIMoveAndTightenState : public AIInternalMoveToState
{
	friend void forceAIMoveAndTightenStateDeletingDestructor();

public:
	virtual ~AIMoveAndTightenState();
public:
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0017F3E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIMoveAndTightenState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva00173B20State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot17, State, "?computePath@AIPickUpCrateState@@MAE_NXZ" )
};

void forceAIMoveAndTightenStateDeletingDestructor()
{
	AIMoveAndTightenState value;
}
