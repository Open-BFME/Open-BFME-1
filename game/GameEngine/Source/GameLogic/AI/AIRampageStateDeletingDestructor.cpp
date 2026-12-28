// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIRampageState scalar-deleting destructor at retail RVA
// 0x00180510 (30 bytes). Constructor 0x001719F0 passes the literal class name
// and installs vtable 0x010984D8. Its slot zero routes through ILT 0x0003F07B
// to this wrapper, and slot two returns the same "AIRampageState" name.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00171A40Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016E060@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIRampageState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0017EB90State@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeTickCN@BfmeHostCN@@QAEHXZ" )() throw( ... );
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

class AIRampageState
{
public:
	virtual ~AIRampageState();

private:
	friend void forceAIRampageStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIRampageStateSlot01, AIRampageState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot02, AIRampageState, "?name@Rva00171A40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot03, AIRampageState, "?bfmeSeed@Gen_0016E060@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIRampageStateSlot04, AIRampageState, "?onEnter@AIRampageState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot05, AIRampageState, "?method@Rva0017EB90State@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIRampageStateSlot06, AIRampageState, "?bfmeTickCN@BfmeHostCN@@QAEHXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot07, AIRampageState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot08, AIRampageState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot09, AIRampageState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot10, AIRampageState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot11, AIRampageState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot12, AIRampageState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot13, AIRampageState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot14, AIRampageState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot15, AIRampageState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIRampageStateSlot16, AIRampageState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIRampageStateDeletingDestructor()
{
	AIRampageState value;
}
