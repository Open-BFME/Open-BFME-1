// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for two pool-backed guard/area AI
// states. Exact named constructors install the dedicated vtables whose
// slot-zero ILTs route to these 30-byte wrappers.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00171910Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTakeKX@BfmeThingKX@@QAEXPAVBfmeItemKU@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIAttackAreaState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDropCX@BfmeThingCX@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIAttackAreaState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isReady@Rva0016DE20Outer@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?absent@Rva001718F0Probe@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00171900@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00171810Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@Rva0016D9C0State@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AITunnelNetworkGuardState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAlsoHE@BfmeThingHE@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1001D@BfmeC1001@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Rva00171800Tiny@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );

class AITunnelNetworkGuardState
{
public:
	virtual ~AITunnelNetworkGuardState();
private:
	friend void forceAITunnelNetworkGuardStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot01, AITunnelNetworkGuardState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot02, AITunnelNetworkGuardState, "?name@Rva00171810Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot03, AITunnelNetworkGuardState, "?xfer@Rva0016D9C0State@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot04, AITunnelNetworkGuardState, "?onEnter@AITunnelNetworkGuardState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot05, AITunnelNetworkGuardState, "?bfmeAlsoHE@BfmeThingHE@@QAEXH@Z" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot06, AITunnelNetworkGuardState, "?bfmeGo1001D@BfmeC1001@@QAEHXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot07, AITunnelNetworkGuardState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot08, AITunnelNetworkGuardState, "?m@Rva00171800Tiny@@QAE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot09, AITunnelNetworkGuardState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot10, AITunnelNetworkGuardState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot11, AITunnelNetworkGuardState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot12, AITunnelNetworkGuardState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot13, AITunnelNetworkGuardState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot14, AITunnelNetworkGuardState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot15, AITunnelNetworkGuardState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aITunnelNetworkGuardStateSlot16, AITunnelNetworkGuardState, "?rva000A1AE0@State@@UAEXXZ" )
};

class AIAttackAreaState
{
public:
	virtual ~AIAttackAreaState();
private:
	friend void forceAIAttackAreaStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIAttackAreaStateSlot01, AIAttackAreaState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot02, AIAttackAreaState, "?name@Rva00171910Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot03, AIAttackAreaState, "?bfmeTakeKX@BfmeThingKX@@QAEXPAVBfmeItemKU@@@Z" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot04, AIAttackAreaState, "?onEnter@AIAttackAreaState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot05, AIAttackAreaState, "?bfmeDropCX@BfmeThingCX@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot06, AIAttackAreaState, "?update@AIAttackAreaState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot07, AIAttackAreaState, "?isReady@Rva0016DE20Outer@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot08, AIAttackAreaState, "?absent@Rva001718F0Probe@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot09, AIAttackAreaState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot10, AIAttackAreaState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot11, AIAttackAreaState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot12, AIAttackAreaState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot13, AIAttackAreaState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot14, AIAttackAreaState, "?m@Gen_00171900@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot15, AIAttackAreaState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIAttackAreaStateSlot16, AIAttackAreaState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAITunnelNetworkGuardStateDeletingDestructor() { AITunnelNetworkGuardState value; }
void forceAIAttackAreaStateDeletingDestructor() { AIAttackAreaState value; }
