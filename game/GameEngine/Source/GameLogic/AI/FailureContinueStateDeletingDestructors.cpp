// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ContinueState's scalar-deleting wrapper, the 30-byte body at retail
// 0x0017F290. It dispatches through the complete destructor ILT 0x000161D0, which
// reduces to State::~State(). FailureState's pair is in FailureStateCtorThunk.cpp.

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
extern "C" void __identifier( "?LoadPostProcess@ContinueState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?GetSnapshotName@ContinueState@@MAEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?DoXfer@ContinueState@@MAEXAAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@ContinueState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@ContinueState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

// The base declaration preserves the State subclass relationship and lets the
// compiler emit each empty derived destructor as the retail tail call to the
// already matched State destructor.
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

class ContinueState : public State
{
	friend void forceContinueStateDeletingDestructor();

public:
	virtual ~ContinueState() {}
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?LoadPostProcess@ContinueState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?GetSnapshotName@ContinueState@@MAEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?DoXfer@ContinueState@@MAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@ContinueState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@ContinueState@@UAE?AW4StateReturnType@@XZ" )
};

void forceContinueStateDeletingDestructor()
{
	ContinueState value;
}
