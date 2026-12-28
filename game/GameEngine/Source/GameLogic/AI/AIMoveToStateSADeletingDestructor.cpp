// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIMoveToStateSA scalar-deleting destructor at retail RVA
// 0x00182150 (30 bytes). Constructor 0x00173620 passes the literal class name
// and installs vtable 0x01098FA8. Its slot zero routes through ILT 0x0001B0CC
// to this wrapper; the same table owns the exact computePath, onEnter, and
// update bodies. The complete destructor chains to AIInternalMoveToState.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00173670@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016B250@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@Rva00173620State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva00173620State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?computePath@Rva00173620State@@UAE_NXZ" )() throw( ... );

class AIMoveToStateSA
{
public:
	virtual ~AIMoveToStateSA();

private:
	friend void forceAIMoveToStateSADeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIMoveToStateSASlot01, AIMoveToStateSA, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot02, AIMoveToStateSA, "?m@Gen_00173670@@QAEIXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot03, AIMoveToStateSA, "?bfmeSeed@Gen_0016B250@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot04, AIMoveToStateSA, "?onEnter@Rva00173620State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot05, AIMoveToStateSA, "?onExit@AIInternalMoveToStateOnExitShim@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot06, AIMoveToStateSA, "?update@Rva00173620State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot07, AIMoveToStateSA, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot08, AIMoveToStateSA, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot09, AIMoveToStateSA, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot10, AIMoveToStateSA, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot11, AIMoveToStateSA, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot12, AIMoveToStateSA, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot13, AIMoveToStateSA, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot14, AIMoveToStateSA, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot15, AIMoveToStateSA, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot16, AIMoveToStateSA, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIMoveToStateSASlot17, AIMoveToStateSA, "?computePath@Rva00173620State@@UAE_NXZ" )
};

void forceAIMoveToStateSADeletingDestructor()
{
	AIMoveToStateSA value;
}
