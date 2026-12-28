// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

// Constructor 0x001713C0 installs vtable 0x01097EA0. Its slot-zero ILT
// 0x00042B04 reaches the emitted protected scalar wrapper at 0x0017FF50,
// which calls the complete destructor through existing ILT 0x00047B9F.
// State subclass constructor: build the name, hand it to the base by value,
// install this class's vptr.
//
// The AsciiString is the shim's, not a hand-rolled four-byte stand-in. The
// temporary is passed by value and only the StringBase-backed shim emits
// `mov [esp+8],esp` before `mov ecx,esp` the way retail does; an earlier attempt
// at this family declared its own AsciiString and stalled on that pair alone.
#include "Common/AsciiString.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00171400Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva00171410Tiny@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIDeadState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCCC@BfmeThingCCC@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoFAA@BfmeThingFAA@@QAEHXZ" )() throw( ... );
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
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
// The destructor is implicit: retail's complete destructor 0x0017FF80 (ILT
// 0x00047B9F, ilt_oracle CONFIRMED ??1AIDeadState@@UAE@XZ) is a bare tail jump
// to State::~State through ILT 0x00016725 with no vptr reset, the shape VC7.1
// gives an implicit virtual destructor (as in AIMovementStateDeletingDestructors.cpp).
class AIDeadState : public State
{
public:
	AIDeadState(StateMachine *machine);
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva00171400Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?m@Rva00171410Tiny@@QAEXH@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@AIDeadState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?bfmeGoCCC@BfmeThingCCC@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?bfmeGoFAA@BfmeThingFAA@@QAEHXZ" )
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

// The complete destructor's only route is the five-byte ILT 0x00047B9F
// (?j_00047b9f@@YAXXZ, game/gen_small/thunks_034.cpp, target 0x0017FF80), which
// is this name's symbols.csv pin. Nothing in the tree defines the name itself,
// so bind the scalar-deleting destructor's call there.
#pragma comment(linker, "/alternatename:??1AIDeadState@@UAE@XZ=?j_00047b9f@@YAXXZ")

// ??0AIDeadState@@QAE@PAVStateMachine@@@Z
AIDeadState::AIDeadState(StateMachine *machine) :
	State(machine, "AIDeadState")
{
}
