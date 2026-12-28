// cl: /DNDEBUG /MD /EHsc
// Retail 0x0015FE90.  The constructor's own literal, vptr store, and the
// Rva0016CF40State onEnter/xfer callers identify this as AIHarvestMachine.

#include "../../../../../inputs/reference/shims/stringinline/StringInline.h"

class Object;

struct StateConditionInfo;
class State;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva0015F750Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0015F740Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0015FA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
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

class __declspec(novtable) StateMachine
{
public:
	StateMachine(Object *owner, AsciiString name, bool flag);

protected:
	virtual ~StateMachine();
	void defineState(unsigned int id, State *state, unsigned int successID,
		unsigned int failureID, const StateConditionInfo *conditions);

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

#pragma comment(linker, "/alternatename:??0StateMachine@@QAE@PAVObject@@VAsciiString@@_N@Z=?j_0000f123@@YAXXZ")
#pragma comment(linker, "/alternatename:?defineState@StateMachine@@IAEXIPAVState@@IIPBUStateConditionInfo@@@Z=?j_0003d1b3@@YAXXZ")

class AIInternalMoveToState
{
public:
	AIInternalMoveToState(void *machine, AsciiString name);

protected:
	void *m_vptr;
	unsigned char m_fields[0x4c];
};

#pragma comment(linker, "/alternatename:??0AIInternalMoveToState@@QAE@PAXVAsciiString@@@Z=?j_00032182@@YAXXZ")

class Rva000A19E0StateBase
{
public:
	Rva000A19E0StateBase(void *machine, AsciiString name);

protected:
	void *m_vptr;
	unsigned char m_fields[0x20];
};

#pragma comment(linker, "/alternatename:??0Rva000A19E0StateBase@@QAE@PAXVAsciiString@@@Z=?j_000035b2@@YAXXZ")

// C-linkage views of the retail vtables the three state constructors install
// (VA 0x010966F8, 0x01096770 and 0x010967E8); the names define no table. The
// machine's own vtable, 0x01096650, is the one the compiler stores.
//
// The three state constructors belong in this unit: the machine's constructor
// matches retail only while their bodies are visible to it. The inline _LocalView
// spellings keep these expanded copies off the names whose rowed bodies live in
// StateSelfNamingCtors.cpp and StateSelfNamingCtorsWithFields.cpp.
#define _bfmeVftAIHarvestApproachSiteState __identifier("??_7Rva0015FD00State@@6B@")
extern "C" void *_bfmeVftAIHarvestApproachSiteState[];
#define _bfmeVftRva0015FDB0State __identifier("??_7Rva0015FDB0State@@6B@")
extern "C" void *_bfmeVftRva0015FDB0State[];
#define _bfmeVftRva0015FE20State __identifier("??_7Rva0015FE20State@@6B@")
extern "C" void *_bfmeVftRva0015FE20State[];

class Rva0015FD00State_LocalView : public AIInternalMoveToState
{
public:
	Rva0015FD00State_LocalView(void *machine);
};

// ??0Rva0015FD00State_LocalView@@QAE@PAX@Z absent-from-retail
inline Rva0015FD00State_LocalView::Rva0015FD00State_LocalView(void *machine)
	: AIInternalMoveToState(machine, AsciiString("AIHarvestApproachSiteState"))
{
	m_vptr = _bfmeVftAIHarvestApproachSiteState;
}

class Rva0015FDB0State_LocalView : public Rva000A19E0StateBase
{
public:
	Rva0015FDB0State_LocalView(void *machine);

private:
	unsigned int m_stateField24;
};

// ??0Rva0015FDB0State_LocalView@@QAE@PAX@Z absent-from-retail
inline Rva0015FDB0State_LocalView::Rva0015FDB0State_LocalView(void *machine)
	: Rva000A19E0StateBase(machine, AsciiString("AIHarvestPrepareSiteState"))
{
	m_vptr = _bfmeVftRva0015FDB0State;
	m_stateField24 = 0;
}

class Rva0015FE20State_LocalView : public Rva000A19E0StateBase
{
public:
	Rva0015FE20State_LocalView(void *machine);

private:
	unsigned int m_stateField24;
};

// ??0Rva0015FE20State_LocalView@@QAE@PAX@Z absent-from-retail
inline Rva0015FE20State_LocalView::Rva0015FE20State_LocalView(void *machine)
	: Rva000A19E0StateBase(machine, AsciiString("AIHarvestWorkSiteState"))
{
	m_vptr = _bfmeVftRva0015FE20State;
	m_stateField24 = 0;
}

class AIHarvestMachine : public StateMachine
{
public:
	AIHarvestMachine(Object *owner);

protected:
	virtual ~AIHarvestMachine();
public:
	BFME_TABLE_SLOT( stateMachineSlot01, StateMachine, "?Rva0015F750Noop@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineSlot02, StateMachine, "?name@Rva0015F740Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineSlot03, StateMachine, "?invoke@Rva0015FA90CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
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

// ??0AIHarvestMachine@@QAE@PAVObject@@@Z

AIHarvestMachine::AIHarvestMachine(Object *owner)
	: StateMachine(owner, AsciiString("AIHarvestMachine"), false)
{
	defineState(0, (State *)new Rva0015FD00State_LocalView(this), 1, 9999, 0);
	defineState(1, (State *)new Rva0015FDB0State_LocalView(this), 2, 0, 0);
	defineState(2, (State *)new Rva0015FE20State_LocalView(this), 9998, 9999, 0);
}
