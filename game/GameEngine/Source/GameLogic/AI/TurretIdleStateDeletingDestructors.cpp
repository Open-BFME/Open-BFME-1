// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two pool-backed turret states.
// Exact named constructors install their dedicated vtables and the slot-zero
// ILTs route to these 30-byte wrappers.
//
// Each wrapper calls its destructor through an ILT (0x0003F6AC, 0x0000F425;
// ilt_oracle CONFIRMED exact) rather than inlining it.  Both destructors are
// implicit: retail 0x0018E550 and 0x0018E590 are a bare tail jump to
// State::~State (ILT 0x00016725, ilt_oracle CONFIRMED exact) with no vptr
// reset, which a user-declared destructor would emit.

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
extern "C" void __identifier( "?loadPostProcess@TurretAIIdleState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0018D990Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0018CAB0Caller@@QAEXPAVRva0018CAB0Target@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@TurretAIIdleState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@Rva0018D4F0State@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@TurretAIIdleScanState@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0018DA00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0018CC20@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva0018CC60IdleScanState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0018CD10NoOp@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?update@TurretAIIdleScanState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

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

class TurretAIIdleState : public State
{
private:
	friend void forceTurretAIIdleStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?loadPostProcess@TurretAIIdleState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0018D990Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?invoke@Rva0018CAB0Caller@@QAEXPAVRva0018CAB0Target@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@TurretAIIdleState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@Rva0018D4F0State@@UAEHXZ" )
};

class TurretAIIdleScanState : public State
{
private:
	friend void forceTurretAIIdleScanStateDeletingDestructor();
public:
	BFME_TABLE_SLOT( stateSlot01, State, "?loadPostProcess@TurretAIIdleScanState@@MAEXXZ" )
	BFME_TABLE_SLOT( stateSlot02, State, "?name@Rva0018DA00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( stateSlot03, State, "?bfmeSeed@Gen_0018CC20@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( stateSlot04, State, "?onEnter@Rva0018CC60IdleScanState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( stateSlot05, State, "?invoke@Rva0018CD10NoOp@@QAEXI@Z" )
	BFME_TABLE_SLOT( stateSlot06, State, "?update@TurretAIIdleScanState@@UAE?AW4StateReturnType@@XZ" )
};

void forceTurretAIIdleStateDeletingDestructor() { TurretAIIdleState value; }
void forceTurretAIIdleScanStateDeletingDestructor() { TurretAIIdleScanState value; }
