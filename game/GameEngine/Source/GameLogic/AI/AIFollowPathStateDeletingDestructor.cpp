// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIFollowPathState scalar-deleting destructor at retail RVA
// 0x00185600 (30 bytes). The exact constructor at 0x0017FC60 installs vtable
// 0x0109A9F0. Its slot zero routes through ILT 0x00014B0A to this wrapper;
// its name, update, and onExit slots plus the shipped class declaration prove
// identity. The complete destructor chains to AIInternalMoveToState.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0017FD00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0016C120@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?run@FollowPathEntry00178EA0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?onExit@AIFollowWaypointPathExactState@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?computePath@Rva00178E30State@@QAE_NXZ" )() throw( ... );

class AIFollowPathState
{
public:
	virtual ~AIFollowPathState();

private:
	friend void forceAIFollowPathStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIFollowPathStateSlot01, AIFollowPathState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot02, AIFollowPathState, "?name@Rva0017FD00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot03, AIFollowPathState, "?bfmeSeed@Gen_0016C120@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot04, AIFollowPathState, "?run@FollowPathEntry00178EA0@@QAEHXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot05, AIFollowPathState, "?onExit@AIFollowWaypointPathExactState@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot06, AIFollowPathState, "?update@AIFollowPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot07, AIFollowPathState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot08, AIFollowPathState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot09, AIFollowPathState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot10, AIFollowPathState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot11, AIFollowPathState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot12, AIFollowPathState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot13, AIFollowPathState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot14, AIFollowPathState, "?rva000A1AC0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot15, AIFollowPathState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot16, AIFollowPathState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIFollowPathStateSlot17, AIFollowPathState, "?computePath@Rva00178E30State@@QAE_NXZ" )
};

void forceAIFollowPathStateDeletingDestructor()
{
	AIFollowPathState value;
}
