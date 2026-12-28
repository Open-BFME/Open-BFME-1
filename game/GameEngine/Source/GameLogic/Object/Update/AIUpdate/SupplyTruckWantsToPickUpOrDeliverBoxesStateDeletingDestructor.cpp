// cl: /DNDEBUG /MD /EHsc
//
// SupplyTruckWantsToPickUpOrDeliverBoxesState (Zero Hour SupplyTruckAIUpdate.h)
// is defined with the supply truck state machine; this focused declaration emits
// its compiler-generated scalar deleting destructor.
//
// Retail vtable 0x010C9308 (installed by the matched SupplyTruckStateMachine
// constructor 0x002C6430 and by the out-of-line constructor 0x002C6100) has slot
// zero ILT 0x000253AB -> 0x002C69E0, this 30-byte ??_G. It calls the complete
// destructor through ILT 0x00008355 -> 0x002C6A10, a bare tail jump to
// State::~State (ILT 0x00016725) with no vptr reset: the shape VC7.1 gives an
// empty virtual destructor (Zero Hour: EMPTY_DTOR), and it frees with the global
// operator delete. See identity_evidence/002c6100-supplytruck-wants-to-pickup-state.md.

#include "../../../../../Include/Common/bfme_table_slot.h"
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
extern "C" void __identifier( "?Rva002C6140Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002C6150Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C6160@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva002C5A40@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@SupplyTruckWantsToPickUpOrDeliverBoxesState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@SupplyTruckWantsToPickUpOrDeliverBoxesState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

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

class SupplyTruckWantsToPickUpOrDeliverBoxesState : public State
{
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?Rva002C6140Noop@@YAXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva002C6150Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?method@Rva002C6160@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?method@Rva002C5A40@@QBEHXZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@SupplyTruckWantsToPickUpOrDeliverBoxesState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@SupplyTruckWantsToPickUpOrDeliverBoxesState@@UAE?AW4StateReturnType@@XZ" )
};

void Force_SupplyTruckWantsToPickUpOrDeliverBoxesState_Deleting_Destructor(
	SupplyTruckWantsToPickUpOrDeliverBoxesState *state)
{
	delete state;
}

// Constructing one emits the vtable and with it the scalar-deleting destructor.
void Force_SupplyTruckWantsToPickUpOrDeliverBoxesState_Vtable()
{
	SupplyTruckWantsToPickUpOrDeliverBoxesState value;
}
