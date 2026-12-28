// cl: /DNDEBUG /MD /EHsc
// Retail 0x00168710, 79 bytes. Player::setPlayerType (0xC9240) selects
// the 0xA0-byte skirmish allocation and calls constructor 0x168660 through
// ILT 0x4ADE. That constructor installs the same vtable, 0x01096FB0.
// There is no RTTI locator at this vtable; identity comes from the factory
// branch, canonical class contract, constructor and base-destructor chain.
//
// clearTeamsInQueue (0x160E70) drains the two intrusive lists at AIPlayer+4
// and +8 through 0x1607C0/0x160990, passing the null-checked deleting callback
// at 0x160E50. This matches AIPlayer.cpp's two removeAll calls and deleteQueue.
// The final call reaches the independently matched AIPlayer destructor.
//
// Retail EH ownership: destructor operand +3 names handler 0x01005828;
// that handler loads FuncInfo 0x011F3DE0, whose one-entry UnwindMap at
// 0x011F3DD8 contains state -1 / action 0x01005820. The 8-byte cleanup
// invokes the AIPlayer base destructor, as does this TU's compiler funclet.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?b_001686f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00168700Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00168910@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?computeSuperweaponTarget@AISkirmishPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001688E0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?recruitSpecificAITeam@AISkirmishPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001686E0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCHE@BfmeThingCHE@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?checkBridges@AISkirmishPlayer@@UAE_NPAVObject@@PAVWaypoint@@@Z" )() throw( ... );
extern "C" void __identifier( "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )() throw( ... );
extern "C" void __identifier( "?selectSkillset@AIPlayer@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?checkReadyTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?checkQueuedTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?updateVariant@Rva00168850DTK@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?queueDozer@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?startTraining@AISkirmishPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?checkTeamBuild@Rva00168AE0TeamBuildCheckOwner@@MAE_NPAVTeamPrototype@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTL@BfmeThingDTK@@QAEXXZ" )() throw( ... );

class AIPlayer
{
public:
	// retail mangles the destructor @@UAE (ILT 0x0003692B -> 0x001613C0);
	// clearTeamsInQueue stays protected (its row is @@IAE at 0x00160E70).
	virtual ~AIPlayer();

protected:
	void clearTeamsInQueue();

private:
	char m_unmodelled04[0x74];
public:
	BFME_TABLE_BASE
	virtual void aIPlayerSlot01() = 0;
	virtual void aIPlayerSlot02() = 0;
	virtual void aIPlayerSlot03() = 0;
	virtual void aIPlayerSlot04() = 0;
	virtual void aIPlayerSlot05() = 0;
	virtual void aIPlayerSlot06() = 0;
	virtual void aIPlayerSlot07() = 0;
	virtual void aIPlayerSlot08() = 0;
	virtual void aIPlayerSlot09() = 0;
	virtual void aIPlayerSlot10() = 0;
	virtual void aIPlayerSlot11() = 0;
	virtual void aIPlayerSlot12() = 0;
	virtual void aIPlayerSlot13() = 0;
	virtual void aIPlayerSlot14() = 0;
	virtual void aIPlayerSlot15() = 0;
	virtual void aIPlayerSlot16() = 0;
	virtual void aIPlayerSlot17() = 0;
	virtual void aIPlayerSlot18() = 0;
	virtual void aIPlayerSlot19() = 0;
	virtual void aIPlayerSlot20() = 0;
	virtual void aIPlayerSlot21() = 0;
	virtual void aIPlayerSlot22() = 0;
	virtual void aIPlayerSlot23() = 0;
	virtual void aIPlayerSlot24() = 0;
	virtual void aIPlayerSlot25() = 0;
	virtual void aIPlayerSlot26() = 0;
};

class AISkirmishPlayer : public AIPlayer
{
protected:
	virtual ~AISkirmishPlayer();

private:
	char m_unmodelled78[0x28];
public:
	BFME_TABLE_SLOT( aIPlayerSlot01, AIPlayer, "?b_001686f0@@YAXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot02, AIPlayer, "?name@Rva00168700Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot03, AIPlayer, "?bfmeSeed@Gen_00168910@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot04, AIPlayer, "?computeSuperweaponTarget@AISkirmishPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot05, AIPlayer, "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot06, AIPlayer, "?Rva001688E0@@YAXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot07, AIPlayer, "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot08, AIPlayer, "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot09, AIPlayer, "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot10, AIPlayer, "?recruitSpecificAITeam@AISkirmishPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot11, AIPlayer, "?Rva001686E0True@@YA_NXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot12, AIPlayer, "?bfmeGoCHE@BfmeThingCHE@@QAEHXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot13, AIPlayer, "?checkBridges@AISkirmishPlayer@@UAE_NPAVObject@@PAVWaypoint@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot14, AIPlayer, "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot15, AIPlayer, "?selectSkillset@AIPlayer@@UAEXH@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot16, AIPlayer, "?checkReadyTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot17, AIPlayer, "?checkQueuedTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot18, AIPlayer, "?updateVariant@Rva00168850DTK@@QAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot19, AIPlayer, "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot20, AIPlayer, "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot21, AIPlayer, "?queueDozer@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot22, AIPlayer, "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot23, AIPlayer, "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot24, AIPlayer, "?startTraining@AISkirmishPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot25, AIPlayer, "?checkTeamBuild@Rva00168AE0TeamBuildCheckOwner@@MAE_NPAVTeamPrototype@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot26, AIPlayer, "?bfmeGoDTL@BfmeThingDTK@@QAEXXZ" )
};

AISkirmishPlayer::~AISkirmishPlayer()
{
	clearTeamsInQueue();
}
