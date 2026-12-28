// cl: /DNDEBUG /MD /EHsc
//
// AIUncontrollableCower scalar-deleting destructor at retail RVA 0x00182320
// (30 bytes): slot 0 of vtable 0x010991D0, reached through ILT 0x0000C38D.
// Constructor 0x001744C0 installs that table after State's constructor has taken
// the literal "AICowerState", which is why the class was once filed as
// AICowerState. The table's own class-name slot (slot 2, 0x00174500) returns
// "AIUncontrollableCower"; AICowerState's table 0x01098408 returns "AICowerState".

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00174500@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B710@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva001744C0State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva001744C0State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AICowerState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?Rva00174510False@@YA_NXZ" )() throw( ... );

class AIUncontrollableCower
{
public:
	virtual ~AIUncontrollableCower();

private:
	friend void forceAIUncontrollableCowerDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot01, AIUncontrollableCower, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot02, AIUncontrollableCower, "?m@Gen_00174500@@QAEIXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot03, AIUncontrollableCower, "?bfmeSeed@Gen_0016B710@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot04, AIUncontrollableCower, "?onEnter@Rva001744C0State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot05, AIUncontrollableCower, "?onExit@Rva001744C0State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot06, AIUncontrollableCower, "?update@AICowerState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot07, AIUncontrollableCower, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot08, AIUncontrollableCower, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot09, AIUncontrollableCower, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot10, AIUncontrollableCower, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot11, AIUncontrollableCower, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot12, AIUncontrollableCower, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot13, AIUncontrollableCower, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot14, AIUncontrollableCower, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot15, AIUncontrollableCower, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot16, AIUncontrollableCower, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIUncontrollableCowerSlot17, AIUncontrollableCower, "?Rva00174510False@@YA_NXZ" )
};

void forceAIUncontrollableCowerDeletingDestructor()
{
	AIUncontrollableCower value;
}
