// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for DozerActionPickActionPosState.
// Vtable 0x00CC6D28 slots name this class (?update@DozerActionPickActionPosState@@UAE?AW4StateReturnType@@XZ); its slot zero routes
// through ILT 0x000359B8 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00010AB4 reaches cleanup body 0x000A1B30.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?b_002b7350@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002B7360Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002B6F10@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@State@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@DozerActionPickActionPosState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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

class DozerActionPickActionPosState
{
public:
	virtual ~DozerActionPickActionPosState();
private:
	friend void forceDozerActionPickActionPosStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot01, DozerActionPickActionPosState, "?b_002b7350@@YAXXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot02, DozerActionPickActionPosState, "?name@Rva002B7360Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot03, DozerActionPickActionPosState, "?bfmeSeed@Gen_002B6F10@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot04, DozerActionPickActionPosState, "?onEnter@State@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot05, DozerActionPickActionPosState, "?onExit@State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot06, DozerActionPickActionPosState, "?update@DozerActionPickActionPosState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot07, DozerActionPickActionPosState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot08, DozerActionPickActionPosState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot09, DozerActionPickActionPosState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot10, DozerActionPickActionPosState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot11, DozerActionPickActionPosState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot12, DozerActionPickActionPosState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot13, DozerActionPickActionPosState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot14, DozerActionPickActionPosState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot15, DozerActionPickActionPosState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( dozerActionPickActionPosStateSlot16, DozerActionPickActionPosState, "?rva000A1AE0@State@@UAEXXZ" )
};

void forceDozerActionPickActionPosStateDeletingDestructor()
{
	DozerActionPickActionPosState value;
}
