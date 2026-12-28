// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DozerActionState.
// Vtable 0x00CC6F70 slots name this class (?onEnter@DozerActionState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x00035AA3 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00030B52 reaches cleanup body 0x002B85C0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva002B77D0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002B77E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002B7030@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@DozerActionState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@DozerActionState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?forward@Rva002B77C0VCall@@QAEXXZ" )() throw( ... );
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

class DozerActionState
{
public:
	virtual ~DozerActionState();
private:
	friend void forceDozerActionStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dozerActionStateSlot01, DozerActionState, "?Rva002B77D0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot02, DozerActionState, "?name@Rva002B77E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot03, DozerActionState, "?bfmeSeed@Gen_002B7030@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( dozerActionStateSlot04, DozerActionState, "?onEnter@DozerActionState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot05, DozerActionState, "?onExit@DozerActionState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( dozerActionStateSlot06, DozerActionState, "?forward@Rva002B77C0VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot07, DozerActionState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot08, DozerActionState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot09, DozerActionState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot10, DozerActionState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot11, DozerActionState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot12, DozerActionState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot13, DozerActionState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot14, DozerActionState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot15, DozerActionState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionStateSlot16, DozerActionState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceDozerActionStateDeletingDestructor()
{
	DozerActionState value;
}
