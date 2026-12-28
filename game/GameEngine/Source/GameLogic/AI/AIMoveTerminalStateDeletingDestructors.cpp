// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for the two pool-backed terminal
// movement states. Their exact constructors install dedicated vtables and
// each slot-zero ILT selects the corresponding 30-byte wrapper.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017FDB0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C430@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveAndDeleteState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIMoveAndDeleteState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIMoveAndDeleteState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017FD60Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C300@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIMoveAndEvacuateState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIMoveAndEvacuateState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIMoveAndEvacuateState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );

class AIMoveAndEvacuateState
{
public:
	virtual ~AIMoveAndEvacuateState();
private:
	friend void forceAIMoveAndEvacuateStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot01, AIMoveAndEvacuateState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot02, AIMoveAndEvacuateState, "?name@Rva0017FD60Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot03, AIMoveAndEvacuateState, "?bfmeSeed@Gen_0016C300@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot04, AIMoveAndEvacuateState, "?onEnter@AIMoveAndEvacuateState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot05, AIMoveAndEvacuateState, "?onExit@AIMoveAndEvacuateState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot06, AIMoveAndEvacuateState, "?update@AIMoveAndEvacuateState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot07, AIMoveAndEvacuateState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot08, AIMoveAndEvacuateState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot09, AIMoveAndEvacuateState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot10, AIMoveAndEvacuateState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot11, AIMoveAndEvacuateState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot12, AIMoveAndEvacuateState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot13, AIMoveAndEvacuateState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot14, AIMoveAndEvacuateState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot15, AIMoveAndEvacuateState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot16, AIMoveAndEvacuateState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIMoveAndEvacuateStateSlot17, AIMoveAndEvacuateState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

class AIMoveAndDeleteState
{
public:
	virtual ~AIMoveAndDeleteState();
private:
	friend void forceAIMoveAndDeleteStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot01, AIMoveAndDeleteState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot02, AIMoveAndDeleteState, "?name@Rva0017FDB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot03, AIMoveAndDeleteState, "?bfmeSeed@Gen_0016C430@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot04, AIMoveAndDeleteState, "?onEnter@AIMoveAndDeleteState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot05, AIMoveAndDeleteState, "?onExit@AIMoveAndDeleteState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot06, AIMoveAndDeleteState, "?update@AIMoveAndDeleteState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot07, AIMoveAndDeleteState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot08, AIMoveAndDeleteState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot09, AIMoveAndDeleteState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot10, AIMoveAndDeleteState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot11, AIMoveAndDeleteState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot12, AIMoveAndDeleteState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot13, AIMoveAndDeleteState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot14, AIMoveAndDeleteState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot15, AIMoveAndDeleteState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot16, AIMoveAndDeleteState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIMoveAndDeleteStateSlot17, AIMoveAndDeleteState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIMoveAndEvacuateStateDeletingDestructor() { AIMoveAndEvacuateState value; }
void forceAIMoveAndDeleteStateDeletingDestructor() { AIMoveAndDeleteState value; }
