// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIQuarrelState scalar-deleting destructor at retail RVA
// 0x00180410 (30 bytes). Constructor 0x001719A0 passes the literal class name
// and installs vtable 0x01098470. Its slot zero routes through ILT 0x0001B243
// to this wrapper; slot two returns "AIQuarrelState", and slot six is the
// independently matched AIQuarrelState::update.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001719E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeRunJL@BfmeSelfJL@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo920D@BfmeThing920D@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIQuarrelState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class AIQuarrelState
{
public:
	virtual ~AIQuarrelState();

private:
	friend void forceAIQuarrelStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIQuarrelStateSlot01, AIQuarrelState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot02, AIQuarrelState, "?name@Rva001719E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot03, AIQuarrelState, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot04, AIQuarrelState, "?bfmeRunJL@BfmeSelfJL@@QAEHXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot05, AIQuarrelState, "?bfmeGo920D@BfmeThing920D@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot06, AIQuarrelState, "?update@AIQuarrelState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot07, AIQuarrelState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot08, AIQuarrelState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot09, AIQuarrelState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot10, AIQuarrelState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot11, AIQuarrelState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot12, AIQuarrelState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot13, AIQuarrelState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot14, AIQuarrelState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot15, AIQuarrelState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIQuarrelStateSlot16, AIQuarrelState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceAIQuarrelStateDeletingDestructor()
{
	AIQuarrelState value;
}
