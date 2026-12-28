// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIGuardInnerState scalar-deleting destructor at retail RVA
// 0x0015D110 (30 bytes). The exact constructor at 0x0015CE00 installs vtable
// 0x01096160, whose slot zero routes through ILT 0x00012030 to this wrapper.
// The wrapper calls the empty complete destructor through ILT 0x000434CD;
// that path tail-calls the already identified State base destructor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?setFlag@AddressState0015BA70@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0015CE70Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeQueryXD@BfmeHolderXD@@QAEXPAVBfmeItemXD@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardInnerState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStop@Gen_0015BA80@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIGuardInnerState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIGuardInnerState
{
public:
	virtual ~AIGuardInnerState();

private:
	friend void forceAIGuardInnerStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardInnerStateSlot01, AIGuardInnerState, "?setFlag@AddressState0015BA70@@QAEXXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot02, AIGuardInnerState, "?name@Rva0015CE70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot03, AIGuardInnerState, "?bfmeQueryXD@BfmeHolderXD@@QAEXPAVBfmeItemXD@@@Z" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot04, AIGuardInnerState, "?onEnter@AIGuardInnerState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot05, AIGuardInnerState, "?bfmeStop@Gen_0015BA80@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot06, AIGuardInnerState, "?update@AIGuardInnerState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot07, AIGuardInnerState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot08, AIGuardInnerState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot09, AIGuardInnerState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot10, AIGuardInnerState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot11, AIGuardInnerState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot12, AIGuardInnerState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot13, AIGuardInnerState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot14, AIGuardInnerState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot15, AIGuardInnerState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardInnerStateSlot16, AIGuardInnerState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIGuardInnerStateDeletingDestructor()
{
	AIGuardInnerState value;
}
