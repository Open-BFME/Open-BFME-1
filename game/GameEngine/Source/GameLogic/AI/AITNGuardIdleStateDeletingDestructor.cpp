// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructor for AITNGuardIdleState.
// Vtable 0x00C9B5E0 slots name this class (?onEnter@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00041D62 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00022FB1 reaches cleanup body 0x000A1B30.

// The destructor (0x0018AF60) is implicit: a bare jump to the base destructor
// with no table store, the shape VC7.1 gives an implicit virtual destructor.
// novtable: do not emit a rival copy of State's vftable.
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AITNGuardIdleState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva_18acf0_constant_return@@YAIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00189FF0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva00189CF0Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?update@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
};

class AITNGuardIdleState : public State
{
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?loadPostProcess@AITNGuardIdleState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?rva_18acf0_constant_return@@YAIXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_00189FF0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?ret4@Rva00189CF0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@AITNGuardIdleState@@UAE?AW4StateReturnType@@XZ" )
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

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the real constructor.
void forceAITNGuardIdleStateDeletingDestructor(const AITNGuardIdleState &that)
{
	AITNGuardIdleState value(that);
}
