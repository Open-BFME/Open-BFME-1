// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BE000 installs vtable 0x010C77F0.
// Its first slot reaches the scalar deleting destructor at 0x002C1A60;
// that wrapper calls the class destructor through ILT 0x00022CE6.

// The destructor is implicit: retail ~GiantBirdNormalFlightState at 0x002BE220 (own ILT 0x00022CE6) is a
// bare tail jump to State::~State (ILT 0x00016725) with no vptr reset,
// the shape VC7.1 gives an implicit virtual destructor; both ILTs are
// ilt_oracle CONFIRMED exact.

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
extern "C" void __identifier( "?name@Rva002BE050Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002BBA50@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@GiantBirdNormalFlightState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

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

class GiantBirdNormalFlightState : public State
{
public:
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva002BE050Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_002BBA50@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@GiantBirdNormalFlightState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@GiantBirdNormalFlightState@@UAE?AW4StateReturnType@@XZ" )
};

void Force_GiantBirdNormalFlightState_Deleting_Destructor(
	GiantBirdNormalFlightState *state)
{
	delete state;
}

// Constructing one emits the vtable and with it the scalar-deleting destructor.
void Force_GiantBirdNormalFlightState_Vtable() { GiantBirdNormalFlightState value; }
