// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: AIFollowPathAsTeamState scalar-deleting destructor at retail
// RVA 0x00183AC0 (30 bytes).  The exact three-argument constructor at
// 0x00183990 installs dedicated vtable 0x01099C08; its slot-zero ILT
// 0x00001D43 reaches this wrapper.  The wrapper calls complete-dtor ILT
// 0x00013F66, whose body is 0x00179550.  That body deletes the owned
// AIAttackMoveStateMachine at +0x60, then calls AIInternalMoveToState's
// destructor through ILT 0x0004AAF7.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?LoadPostProcess@State@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001795e0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSaveAY@BfmeHostAY@@QAEXPAVBfmeAgentAY@@@Z" )() throw( ... );
extern "C" void __identifier( "?onEnter@AIFollowPathAsTeamState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva00179A90State@@UAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@AIFollowPathAsTeamState@@UAE?AW4StateReturnType@@XZ" )() throw( ... );
extern "C" void __identifier( "?isIdle@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isAttack@AIFollowPathAsTeamState@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isBusy@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isEntering@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?isExiting@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AA0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AB0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001795D0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AD0@State@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva000A1AE0@State@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?computePath@AIFollowPathAsTeamState@@MAE_NXZ" )() throw( ... );

// The scalar-deleting destructor (??_G, matched 30B row) must call the rowed
// complete destructor ??1Rva00179550 (0x00179550, defined in
// R4OwnedPointerDestructors.cpp) rather than an AIFollowPathAsTeamState
// complete destructor nothing defines. An explicit empty derived destructor
// inlines into the generated ??_G wrapper, leaving the direct base call.
struct Rva00179550
{
	virtual ~Rva00179550();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva00179550Slot01, Rva00179550, "?LoadPostProcess@State@@MAEXXZ" )
	BFME_TABLE_SLOT( rva00179550Slot02, Rva00179550, "?m@Gen_001795e0@@QAEIXZ" )
	BFME_TABLE_SLOT( rva00179550Slot03, Rva00179550, "?bfmeSaveAY@BfmeHostAY@@QAEXPAVBfmeAgentAY@@@Z" )
	BFME_TABLE_SLOT( rva00179550Slot04, Rva00179550, "?onEnter@AIFollowPathAsTeamState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva00179550Slot05, Rva00179550, "?onExit@Rva00179A90State@@UAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( rva00179550Slot06, Rva00179550, "?update@AIFollowPathAsTeamState@@UAE?AW4StateReturnType@@XZ" )
	BFME_TABLE_SLOT( rva00179550Slot07, Rva00179550, "?isIdle@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot08, Rva00179550, "?isAttack@AIFollowPathAsTeamState@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot09, Rva00179550, "?isBusy@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot10, Rva00179550, "?isEntering@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot11, Rva00179550, "?isExiting@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot12, Rva00179550, "?rva000A1AA0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot13, Rva00179550, "?rva000A1AB0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot14, Rva00179550, "?get@Rva001795D0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot15, Rva00179550, "?rva000A1AD0@State@@UBE_NXZ" )
	BFME_TABLE_SLOT( rva00179550Slot16, Rva00179550, "?rva000A1AE0@State@@UAEXXZ" )
	BFME_TABLE_SLOT( rva00179550Slot17, Rva00179550, "?computePath@AIFollowPathAsTeamState@@MAE_NXZ" )
};

class AIFollowPathAsTeamState : public Rva00179550
{
public:
	virtual ~AIFollowPathAsTeamState();
};

// ??1AIFollowPathAsTeamState@@UAE@XZ present-unmatched
AIFollowPathAsTeamState::~AIFollowPathAsTeamState()
{
}

void forceAIFollowPathAsTeamStateDeletingDestructor()
{
	AIFollowPathAsTeamState value;
}
