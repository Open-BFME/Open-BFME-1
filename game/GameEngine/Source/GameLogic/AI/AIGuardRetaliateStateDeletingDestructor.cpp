// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIGuardRetaliateState protected scalar-deleting destructor at
// retail RVA 0x00180260 (30 bytes). The exact constructor at 0x00171750
// installs vtable 0x01098248, whose slot zero routes through ILT 0x0003395B;
// the wrapper calls the complete destructor through ILT 0x000348C9.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001717A0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@AIGuardRetaliateState@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIGuardRetaliateState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeDropHE@BfmeThingHE@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1003C@BfmeC1003@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0016d920@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AC0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );

class AIGuardRetaliateState
{
protected:
	virtual ~AIGuardRetaliateState();
private:
	friend void forceAIGuardRetaliateStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot01, AIGuardRetaliateState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot02, AIGuardRetaliateState, "?name@Rva001717A0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot03, AIGuardRetaliateState, "?xfer@AIGuardRetaliateState@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot04, AIGuardRetaliateState, "?onEnter@AIGuardRetaliateState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot05, AIGuardRetaliateState, "?bfmeDropHE@BfmeThingHE@@QAEXH@Z" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot06, AIGuardRetaliateState, "?bfmeGo1003C@BfmeC1003@@QAEHXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot07, AIGuardRetaliateState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot08, AIGuardRetaliateState, "?m@Gen_0016d920@@QAE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot09, AIGuardRetaliateState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot10, AIGuardRetaliateState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot11, AIGuardRetaliateState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot12, AIGuardRetaliateState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot13, AIGuardRetaliateState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot14, AIGuardRetaliateState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot15, AIGuardRetaliateState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIGuardRetaliateStateSlot16, AIGuardRetaliateState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIGuardRetaliateStateDeletingDestructor()
{
	AIGuardRetaliateState value;
}
