// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// readable body of ??0StateMachine@@: game/GameEngine/Source/Common/StateMachine.cpp
// Open-BFME5: StateMachine::StateMachine, retail 0x000A1BD0 (180 bytes).
//
// The pin ??0StateMachine@@QAE@PAVObject@@VAsciiString@@@Z was previously
// refuted on `ret 0xc' against two declared parameters.  It is INCOMPLETE, not
// wrong -- the same shape as ??0TeamPrototype: retail reads a THIRD argument at
// entry+12, as a byte (`mov cl,[esp+0x28]'), and stores it at this+0x42, so the
// true name carries a trailing _N.
//
// Local ABI-slice replica.  BFME's StateMachine carries ONE base vptr where
// MemoryPoolObject + Snapshot give two, so every member sits four bytes early
// (the same -4 the landed defineState needs its retailLayout() helper for).

#include <map>

#include "../../Include/Common/ScalarTypes.h"
class Object;

// Local replica: retail calls the destructor out of line (0x00887940), so the
// vendored header's inline releaseBuffer() body must not be visible here.
#include "ascii_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?noOp000A1290@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva000A12A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?transfer@Rva000A1510Owner@@QAEXPAVXfer@@@Z" )() throw( ... );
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

class StateMachineBase
{
public:
	StateMachineBase() {}
	virtual ~StateMachineBase() {}	// same COMDAT shape as StateMachineDestructorThunk.cpp
public:
	BFME_TABLE_BASE
	virtual void stateMachineBaseSlot01() = 0;
	virtual void stateMachineBaseSlot02() = 0;
	virtual void stateMachineBaseSlot03() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine : public StateMachineBase
{
public:
	StateMachine( Object *owner, AsciiString name, Bool flag );

	// Retail's own destructor is protected: ??1StateMachine@@MAE@XZ, defined in
	// game/GameEngine/Source/Common/StateMachineDestructorThunk.cpp.  Spelled
	// public here the vtable reference would carry ??1StateMachine@@UAE@XZ and
	// could never link.
protected:
	virtual ~StateMachine();

private:
	std::map<unsigned int, void *>	m_stateMap;			// this+0x04
	Object *								m_owner;				// this+0x10
	unsigned int						m_sleepTill;		// this+0x14
	unsigned int						m_defaultStateID;	// this+0x18
	unsigned int						m_currentState;			// this+0x1c
	unsigned int						m_goalObjectID;			// this+0x20
	unsigned int						m_slot24;
	unsigned int						m_slot28;
	unsigned int						m_slot2c;
	unsigned int						m_slot30;
	unsigned int						m_slot34;
	unsigned int						m_slot38;
	unsigned int						m_slot3c;			// this+0x3c
	char									m_locked;			// this+0x40
	char									m_slot41;			// this+0x41
	char									m_slot42;			// this+0x42
public:
	BFME_TABLE_SLOT( stateMachineBaseSlot01, StateMachineBase, "?noOp000A1290@@YAXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot02, StateMachineBase, "?name@Rva000A12A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot03, StateMachineBase, "?transfer@Rva000A1510Owner@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot04, StateMachineBase, "?updateStateMachine@StateMachine@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot05, StateMachineBase, "?bfmeClearEO@BfmeThingEO@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot06, StateMachineBase, "?bfmeStopJR@BfmeThingJR@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot07, StateMachineBase, "?bfmeGoBNA@BfmeThingBNA@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot08, StateMachineBase, "?setState@StateMachine@@QAEPAXPAX@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot09, StateMachineBase, "?m@Gen_000a1250@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot10, StateMachineBase, "?getZero000A1260@Rva000A1260Zero@@QAEHXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot11, StateMachineBase, "?isInIdleState@StateMachine@@QBE_NXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot12, StateMachineBase, "?bfmeGoDVA@BfmeThingDVA@@QAE_NXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot13, StateMachineBase, "?go@Rva000A0080@@QAEXXZ" )
	BFME_TABLE_SLOT( stateMachineBaseSlot14, StateMachineBase, "?setGoalObject@Rva000A0800Machine@@QAEXPBVObject@@@Z" )
	BFME_TABLE_SLOT( stateMachineBaseSlot15, StateMachineBase, "?halt@StateMachine@@UAEXXZ" )
};

// ??0StateMachine@@QAE@PAVObject@@VAsciiString@@_N@Z
StateMachine::StateMachine( Object *owner, AsciiString name, Bool flag )
{
	m_slot42 = flag;
	m_owner = owner;
	m_sleepTill = 0;
	m_defaultStateID = 999999;
	m_slot41 = 0;
	m_currentState = 0;
	m_locked = 0;
	m_goalObjectID = 0;
	m_slot24 = 0;
	m_slot28 = 0;
	m_slot2c = 0;
	m_slot30 = 0;
	m_slot34 = 0;
	m_slot38 = 0;
	m_slot3c = 0;
}
