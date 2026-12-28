// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AIPlayer.
// Vtable 0x00C968B0 slots name this class (?newMap@AIPlayer@@UAEXXZ and
// ?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z); its slot zero routes
// through ILT 0x00046CDB to this 30-byte wrapper, whose complete destructor
// route ILT 0x0003692B reaches cleanup body 0x001613C0.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00160e40@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAccept@Gen_00168910@@AAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?computeSuperweaponTarget@AIPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?newMap@AIPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?recruitSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00160E00False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00160E10Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )() throw( ... );
extern "C" void __identifier( "?selectSkillset@AIPlayer@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?checkReadyTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?checkQueuedTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@BfmeThingDTK@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?queueDozer@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?startTraining@AIPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?isAGoodIdeaToBuildTeam@AIPlayer@@MAE_NPAVTeamPrototype@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTK@BfmeThingDTK@@QAEXXZ" )() throw( ... );

class AIPlayer
{
public:
	virtual ~AIPlayer();
private:
	friend void forceAIPlayerDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aIPlayerSlot01, AIPlayer, "?loadPostProcess@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot02, AIPlayer, "?m@Gen_00160e40@@QAEIXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot03, AIPlayer, "?bfmeAccept@Gen_00168910@@AAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot04, AIPlayer, "?computeSuperweaponTarget@AIPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot05, AIPlayer, "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot06, AIPlayer, "?newMap@AIPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot07, AIPlayer, "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot08, AIPlayer, "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot09, AIPlayer, "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot10, AIPlayer, "?recruitSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot11, AIPlayer, "?get@Rva00160E00False@@QBE_NXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot12, AIPlayer, "?Rva00160E10Zero@@YAHXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot13, AIPlayer, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot14, AIPlayer, "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot15, AIPlayer, "?selectSkillset@AIPlayer@@UAEXH@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot16, AIPlayer, "?checkReadyTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot17, AIPlayer, "?checkQueuedTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot18, AIPlayer, "?update@BfmeThingDTK@@QAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot19, AIPlayer, "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot20, AIPlayer, "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot21, AIPlayer, "?queueDozer@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot22, AIPlayer, "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )
	BFME_TABLE_SLOT( aIPlayerSlot23, AIPlayer, "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot24, AIPlayer, "?startTraining@AIPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot25, AIPlayer, "?isAGoodIdeaToBuildTeam@AIPlayer@@MAE_NPAVTeamPrototype@@@Z" )
	BFME_TABLE_SLOT( aIPlayerSlot26, AIPlayer, "?bfmeGoDTK@BfmeThingDTK@@QAEXXZ" )
};

void forceAIPlayerDeletingDestructor()
{
	AIPlayer value;
}
