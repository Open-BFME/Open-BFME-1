// cl: /DNDEBUG /MD /EHsc
// stlport
//
// Open-BFME5: VictoryConditions scalar-deleting destructor at retail
// 0x0035F8F0 (30 bytes).  The constructor-installed vtable 0x010E8D90
// and matched complete destructor at 0x0035F880 establish the identity.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?UPDATE@SubsystemInterface@@QAEXXZ")() throw(...);
extern "C" void __identifier("?amIObserver@VictoryConditions@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?cachePlayerPtrs@VictoryConditions@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getEndFrame@VictoryConditions@@UAEIXZ")() throw(...);
extern "C" void __identifier("?hasAchievedVictory@VictoryConditions@@UAE_NPAVPlayer@@@Z")() throw(...);
extern "C" void __identifier("?hasBeenDefeated@VictoryConditions@@UAE_NPAVPlayer@@@Z")() throw(...);
extern "C" void __identifier("?hasSinglePlayerBeenDefeated@VictoryConditions@@UAE_NPAVPlayer@@@Z")() throw(...);
extern "C" void __identifier("?hideEndGame@VictoryConditions@@UAEXXZ")() throw(...);
extern "C" void __identifier("?isLocalAlliedDefeat@VictoryConditions@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?isLocalAlliedVictory@VictoryConditions@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?isLocalDefeat@VictoryConditions@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?isPlayerDefeated@VictoryConditions@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@VictoryConditions@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva0035F600@VictoryConditions@@UAEXABVAsciiString@@_N00@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@VictoryConditions@@UAEXXZ")() throw(...);
extern "C" void __identifier("?updateEndGame@VictoryConditions@@UAEXXZ")() throw(...);

class VictoryConditions
{
public:
	virtual ~VictoryConditions();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, VictoryConditions, "?UPDATE@SubsystemInterface@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, VictoryConditions, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, VictoryConditions, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, VictoryConditions, "?reset@VictoryConditions@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, VictoryConditions, "?update@VictoryConditions@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, VictoryConditions, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, VictoryConditions, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, VictoryConditions, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, VictoryConditions, "?hasAchievedVictory@VictoryConditions@@UAE_NPAVPlayer@@@Z" )
	BFME_TABLE_SLOT( tableSlot10, VictoryConditions, "?hasBeenDefeated@VictoryConditions@@UAE_NPAVPlayer@@@Z" )
	BFME_TABLE_SLOT( tableSlot11, VictoryConditions, "?hasSinglePlayerBeenDefeated@VictoryConditions@@UAE_NPAVPlayer@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, VictoryConditions, "?cachePlayerPtrs@VictoryConditions@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, VictoryConditions, "?isLocalAlliedVictory@VictoryConditions@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot14, VictoryConditions, "?isLocalAlliedDefeat@VictoryConditions@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot15, VictoryConditions, "?isLocalDefeat@VictoryConditions@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot16, VictoryConditions, "?amIObserver@VictoryConditions@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot17, VictoryConditions, "?getEndFrame@VictoryConditions@@UAEIXZ" )
	BFME_TABLE_SLOT( tableSlot18, VictoryConditions, "?rva0035F600@VictoryConditions@@UAEXABVAsciiString@@_N00@Z" )
	BFME_TABLE_SLOT( tableSlot19, VictoryConditions, "?hideEndGame@VictoryConditions@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot20, VictoryConditions, "?isPlayerDefeated@VictoryConditions@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot21, VictoryConditions, "?updateEndGame@VictoryConditions@@UAEXXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceVictoryConditionsDeletingDestructor(const VictoryConditions &that)
{
	VictoryConditions value(that);
}
