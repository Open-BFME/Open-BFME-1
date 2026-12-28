// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib
//
// Open-BFME5: the named AIMoveAndTightenState constructor at retail 0x0017F3F0,
// 54 bytes. Same family as 0x00185700: the state name goes into the by-value
// argument the base initialiser takes. Retail calls the AIInternalMoveToState
// base constructor through its ILT thunk 0x00032182 (body 0x0014F280, matched
// as ??0AIInternalMoveToState@@QAE@PAVStateMachine@@VAsciiString@@@Z in
// game/GameEngine/Source/GameLogic/AI/AIInternalMoveToStateCtor.cpp), then
// writes its own fields and installs its own vftable last. The vftable is not
// an extern datum: the derived class has a virtual, so this TU emits it.
//
// Identity: the vftable this constructor installs is retail 0x0109A2F0, which
// dir32_addresses.csv records as ??_7AIMoveAndTightenState@@6B@, and the
// literal name getter at 0x0017F3E0 immediately before it returns
// "AIMoveAndTightenState". The class is therefore AIMoveAndTightenState: the
// (StateMachine *, const char *) overload next to the (StateMachine *) one at
// 0x0017F390, and retail's thunk for this slot confirms exactly that
// decoration (tools/ilt_oracle.py). BfmeStateBC was a private Open-BFME5 view
// with no evidence.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class StateMachine;

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017F3E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveAndTightenState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00173B20State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?computePath@AIPickUpCrateState@@MAE_NXZ" )() throw( ... );

// The same base chain as AIMoveAndTightenStateCtorThunk.cpp and
// AIMoveAndTightenStateDeletingDestructor.cpp (both linked at the 2026-12-09
// census): State and AIInternalMoveToState carry the virtual destructors, so
// this unit emits their ??_7AIMoveAndTightenState@@6B@, ??_G and implicit ??1
// copies instead of a table built on an invented anchor slot.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	State(StateMachine *machine, AsciiString name);

	virtual ~State();

private:
	unsigned char m_head[0x20];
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
	AIInternalMoveToState( StateMachine *machine, AsciiString name );
	virtual ~AIInternalMoveToState();

private:
	unsigned char m_body[0x2C];
};

class AIMoveAndTightenState : public AIInternalMoveToState
{
public:
	AIMoveAndTightenState(StateMachine *machine, const char *name);

	volatile int m_bfmeCountBC;		// +0x50
	volatile char m_bfmeFlagBC;		// +0x54
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0017F3E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0016B320@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIMoveAndTightenState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva00173B20State@@UAE?AW4StateReturnType@@XZ" )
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
	BFME_TABLE_SLOT( stateSlot17, State, "?computePath@AIPickUpCrateState@@MAE_NXZ" )
};

AIMoveAndTightenState::AIMoveAndTightenState(StateMachine *machine, const char *name)
	: AIInternalMoveToState(machine, AsciiString(name))
{
	m_bfmeFlagBC = 0;

	m_bfmeCountBC = 0;
}
