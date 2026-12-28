// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIDockWaitForClearanceState.
// Vtable 0x00C95BF0 slots name this class (?onEnter@AIDockWaitForClearanceState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x0002B8B9 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0001AD66 reaches cleanup body 0x000A1B30.

// The destructors are implicit: retail ~AIDockWaitForClearanceState at 0x0014F7B0 (own ILT 0x0001AD66) is each a bare tail jump to
// State::~State (ILT 0x00016725) with no vptr reset, the shape VC7.1 gives an
// implicit virtual destructor; every ILT here is ilt_oracle CONFIRMED exact.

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
extern "C" void __identifier( "?loadPostProcess@AIDockWaitForClearanceState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0014F480Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0014F1E0Caller@@QAEXPAVRva0014F1E0Target@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIDockWaitForClearanceState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIDockWaitForClearanceState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva0014E880WaitForClearanceState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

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

class AIDockWaitForClearanceState : public State
{
private:
	friend void forceAIDockWaitForClearanceStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?loadPostProcess@AIDockWaitForClearanceState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0014F480Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?invoke@Rva0014F1E0Caller@@QAEXPAVRva0014F1E0Target@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIDockWaitForClearanceState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@AIDockWaitForClearanceState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva0014E880WaitForClearanceState@@UAE?AW4StateReturnType@@XZ" )
};

void forceAIDockWaitForClearanceStateDeletingDestructor()
{
	AIDockWaitForClearanceState value;
}
