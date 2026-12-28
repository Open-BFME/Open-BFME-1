// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

// Derives from TurretState, which the base call at 0x0018D890 names -- five
// retail states go there and the reference declares exactly that set as its
// children. Its constructor is protected, so it mangles IAE; making it public
// would rename the symbol QAE and the call would stop resolving.
//
// TurretState adds nothing of its own, so this class's members start at 0x24.
#include "Common/AsciiString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

class StateMachine;

class TurretStateMachine;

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
extern "C" void __identifier( "?Rva0018DA50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0018DA60Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0018DA70NoOp@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0018ca50@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0018CA80NoOp@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?update@TurretAIAimTurretState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TurretAI.h
class TurretState : public State
{
protected:
	TurretState(TurretStateMachine *machine, AsciiString name);
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?onExit@State@@UAEXW4StateExitType@@@Z" )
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TurretAI.h
class TurretAIAimTurretState : public TurretState
{
public:
	TurretAIAimTurretState(TurretStateMachine *machine);
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?Rva0018DA50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0018DA60Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?invoke@Rva0018DA70NoOp@@QAEXI@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?m@Gen_0018ca50@@QAEHXZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?noop@Rva0018CA80NoOp@@QAEXI@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@TurretAIAimTurretState@@UAE?AW4StateReturnType@@XZ" )
};

// ??0TurretState@@IAE@PAVTurretStateMachine@@VAsciiString@@@Z
TurretState::TurretState(TurretStateMachine *machine, AsciiString name) :
	State(reinterpret_cast<StateMachine *>(machine), name)
{
}

// ??0TurretAIAimTurretState@@QAE@PAVTurretStateMachine@@@Z
TurretAIAimTurretState::TurretAIAimTurretState(TurretStateMachine *machine) :
	TurretState(machine, "TurretAIAimTurretState")
{
}
