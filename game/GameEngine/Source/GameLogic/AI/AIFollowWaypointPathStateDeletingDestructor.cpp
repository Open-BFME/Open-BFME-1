// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIFollowWaypointPathState scalar-deleting destructor at retail
// RVA 0x001854D0 (30 bytes). The exact constructor at 0x0017F980 installs
// vtable 0x0109A7B0, whose slot zero routes through ILT 0x0000A556 to this
// wrapper; the wrapper calls the complete destructor through ILT 0x00007D1F.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0017f9f0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAccept@Gen_0016C730@@AAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoRZ@BfmeThingRZ@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0017FA00True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIInternalMoveToState@@MAE_NXZ" )() throw( ... );

class AIFollowWaypointPathState
{
public:
	virtual ~AIFollowWaypointPathState();
private:
	friend void forceAIFollowWaypointPathStateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot01, AIFollowWaypointPathState, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot02, AIFollowWaypointPathState, "?m@Gen_0017f9f0@@QAEIXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot03, AIFollowWaypointPathState, "?bfmeAccept@Gen_0016C730@@AAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot04, AIFollowWaypointPathState, "?onEnter@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot05, AIFollowWaypointPathState, "?bfmeGoRZ@BfmeThingRZ@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot06, AIFollowWaypointPathState, "?update@AIFollowWaypointPathState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot07, AIFollowWaypointPathState, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot08, AIFollowWaypointPathState, "?isAttack@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot09, AIFollowWaypointPathState, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot10, AIFollowWaypointPathState, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot11, AIFollowWaypointPathState, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot12, AIFollowWaypointPathState, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot13, AIFollowWaypointPathState, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot14, AIFollowWaypointPathState, "?get@Rva0017FA00True@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot15, AIFollowWaypointPathState, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot16, AIFollowWaypointPathState, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( aIFollowWaypointPathStateSlot17, AIFollowWaypointPathState, "?computePath@AIInternalMoveToState@@MAE_NXZ" )
};

void forceAIFollowWaypointPathStateDeletingDestructor()
{
	AIFollowWaypointPathState value;
}
