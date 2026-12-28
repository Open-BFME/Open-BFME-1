// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two pool-backed AI states. Exact
// named constructors install their dedicated vtables and the slot-zero ILTs
// route to these 30-byte wrappers.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00172140@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B0B0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIIdleState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIIdleState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00172130True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001713B0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTakeRva0016CB70@BfmeThingRva0016CB70@@QAEXPAVBfmeItemRva0016CB70@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackSquadState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoAHA@BfmeThingAHA@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIAttackSquadState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isReady@Rva0016CC10Outer@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?absent@Rva001713A0Probe@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo932C@BfmeThing932C@@QAEHXZ" )() throw( ... );

class AIAttackSquadState
{
public:
	virtual ~AIAttackSquadState();
private:
	friend void forceAIAttackSquadStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIAttackSquadStateSlot01, AIAttackSquadState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot02, AIAttackSquadState, "?name@Rva001713B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot03, AIAttackSquadState, "?bfmeTakeRva0016CB70@BfmeThingRva0016CB70@@QAEXPAVBfmeItemRva0016CB70@@@Z" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot04, AIAttackSquadState, "?onEnter@AIAttackSquadState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot05, AIAttackSquadState, "?bfmeGoAHA@BfmeThingAHA@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot06, AIAttackSquadState, "?update@AIAttackSquadState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot07, AIAttackSquadState, "?isReady@Rva0016CC10Outer@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot08, AIAttackSquadState, "?absent@Rva001713A0Probe@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot09, AIAttackSquadState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot10, AIAttackSquadState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot11, AIAttackSquadState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot12, AIAttackSquadState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot13, AIAttackSquadState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot14, AIAttackSquadState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot15, AIAttackSquadState, "?bfmeGo932C@BfmeThing932C@@QAEHXZ" )
	BFME_TABLE_SLOT( aIAttackSquadStateSlot16, AIAttackSquadState, "?rva000A1AE0@State@@UAEXXZ" )
};

class AIIdleState
{
protected:
	virtual ~AIIdleState();
private:
	friend void forceAIIdleStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIIdleStateSlot01, AIIdleState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot02, AIIdleState, "?m@Gen_00172140@@QAEIXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot03, AIIdleState, "?bfmeSeed@Gen_0016B0B0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIIdleStateSlot04, AIIdleState, "?onEnter@AIIdleState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot05, AIIdleState, "?onExit@State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIIdleStateSlot06, AIIdleState, "?update@AIIdleState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot07, AIIdleState, "?get@Rva00172130True@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot08, AIIdleState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot09, AIIdleState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot10, AIIdleState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot11, AIIdleState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot12, AIIdleState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot13, AIIdleState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot14, AIIdleState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot15, AIIdleState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIIdleStateSlot16, AIIdleState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIAttackSquadStateDeletingDestructor() { AIAttackSquadState value; }
void forceAIIdleStateDeletingDestructor() { AIIdleState value; }
