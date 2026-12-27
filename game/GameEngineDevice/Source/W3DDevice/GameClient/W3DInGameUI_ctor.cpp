// cl: /DNDEBUG /MD /EHsc

// W3DInGameUI's constructor, retail 0x006FBE10. InGameUI's constructor - a name
// the ledger already has - then two vftable pointers and two parallel arrays
// cleared together.
//
// The clear is one loop over twenty-five entries touching both arrays per turn:
// retail walks a single pointer and reaches the lower array through a negative
// displacement of 0x64, which is exactly the distance between them. That is one
// loop in the source, not two.
//
// The two dwords after the arrays, at +0x1474 and +0x1478, are cleared outside
// it.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GW3DInGameUI@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?init@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@W3DInGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@W3DInGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?draw@W3DInGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?popupMessage@InGameUI@@UAEXABVAsciiString@@HHHH_N1@Z")() throw(...);
extern "C" void __identifier("?bfmeGoHC@BfmeThingHC@@QAEXHHHHHH@Z")() throw(...);
extern "C" void __identifier("?body@Rva0043DEF0Body@@QAAXPBXVUnicodeString@@ZZ")() throw(...);
extern "C" void __identifier("?rva0043ded0@@YAXPAXVBFMERetailAsciiString@@ZZ")() throw(...);
extern "C" void __identifier("?body@Rva0043DEE0Body@@QAAXVUnicodeString@@ZZ")() throw(...);
extern "C" void __identifier("?messageColor@InGameUI@@UAAXPBURGBColor@@VUnicodeString@@ZZ")() throw(...);
extern "C" void __identifier("?message@InGameUI@@UAAXVAsciiString@@ZZ")() throw(...);
extern "C" void __identifier("?message@InGameUI@@UAAXVUnicodeString@@ZZ")() throw(...);
extern "C" void __identifier("?toggleFlag@Rva0044B310Flag@@QAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0044B330ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?method@Rva00441D30@@QAEXVUnicodeString@@H@Z")() throw(...);
extern "C" void __identifier("?subtitleLabelRva0043E510@InGameUI@@UAEXABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?removeMilitarySubtitle@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_0043BC10@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?forward@Rva0043BC30VCall@@QAEXXZ")() throw(...);
extern "C" void __identifier("?displayCantBuildMessage@InGameUI@@UAEXW4LegalBuildCode@@@Z")() throw(...);
extern "C" void __identifier("?beginAreaSelectHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?endAreaSelectHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createMoveHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createAttackHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createForceAttackHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createMouseoverHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createCommandHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?createGarrisonHint@InGameUI@@UAEXPBVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?addSuperweapon@InGameUI@@UAEXHABVAsciiString@@W4ObjectID@@PBVSpecialPowerTemplate@@@Z")() throw(...);
extern "C" void __identifier("?removeSuperweapon@InGameUI@@UAE_NHABVAsciiString@@W4ObjectID@@PBVSpecialPowerTemplate@@@Z")() throw(...);
extern "C" void __identifier("?objectChangedTeam@InGameUI@@UAEXPBVObject@@HH@Z")() throw(...);
extern "C" void __identifier("?setSuperweaponDisplayEnabledByScript@InGameUI@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0043aa80@@QAEDXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1115A@BfmeW1115@@QAEXPAUBfmeArg1115@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1115B@BfmeW1115@@QAEXPAUBfmeArg1115@@@Z")() throw(...);
extern "C" void __identifier("?setScrolling@InGameUI@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?get@Rva0043AD60ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?set@Rva0043AD70Source@@QAEXE@Z")() throw(...);
extern "C" void __identifier("?get@Rva0043AD90ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?set@Rva0043ADA0PairSlot@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?copyTo@Rva0043ADC0Source@@QAEXPAURva0043ADC0Pair@@@Z")() throw(...);
extern "C" void __identifier("?setGUICommand@InGameUI@@UAEXPBVCommandButton@@@Z")() throw(...);
extern "C" void __identifier("?get_value@Rva97150Offset560Getter@@QAEIXZ")() throw(...);
extern "C" void __identifier("?placeBuildAvailable@InGameUI@@UAEXPBVThingTemplate@@PAVDrawable@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva0043B130DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0043B140DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSetBox@Gen_0043B150@@QAEXPBVBfmePointGT@@@Z")() throw(...);
extern "C" void __identifier("?set@Rva0043B1A0@@QAEXPBURva0043B1A0Pair@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva0043B1D0ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?bfmeGetPairs@Gen_0043B1E0@@QBEXPAVBfmePairEJ@@0@Z")() throw(...);
extern "C" void __identifier("?bfmeValue@Gen_0043B230@@QBEMXZ")() throw(...);
extern "C" void __identifier("?selectDrawable@InGameUI@@UAEXPAVDrawable@@@Z")() throw(...);
extern "C" void __identifier("?deselectDrawable@InGameUI@@UAEXPAVDrawable@@@Z")() throw(...);
extern "C" void __identifier("?deselectAllDrawables@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00446550@InGameUI@@UAEX_NPAVPlayer@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva0044B340DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0044b350@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0044B360DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getAllSelectedDrawables@InGameUI@@UBEPBV?$list@PAVDrawable@@V?$allocator@PAVDrawable@@@_STL@@@_STL@@XZ")() throw(...);
extern "C" void __identifier("?filterLocalEntries@Rva00442D20Owner@@QAEPAVRva00442D20List@@XZ")() throw(...);
extern "C" void __identifier("?getFirstSelectedDrawable@InGameUI@@UAEPAVDrawable@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva0044B370DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?isDrawableSelected@InGameUI@@UBE_NW4DrawableID@@@Z")() throw(...);
extern "C" void __identifier("?bfmeHasVQ@BfmeOwnerVQ@@QAEDI@Z")() throw(...);
extern "C" void __identifier("?bfmeHasWQ@BfmeOwnerWQ@@QAEDI@Z")() throw(...);
extern "C" void __identifier("?setRadiusCursor@InGameUI@@UAEXW4RadiusCursorType@@PBVSpecialPowerTemplate@@W4WeaponSlotType@@_N@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva0043A690Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?setInputEnabled@InGameUI@@UAEX_NPA_N@Z")() throw(...);
extern "C" void __identifier("?forward@Rva0043B420VCall@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeRun@Gen_004410A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postDraw@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?inGameTailA0_0043B4F0@W3DInGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoBLD@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeClear@Bfme5Panel@@QAEXXZ")() throw(...);
extern "C" void __identifier("?call@Rva0043B4C0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?playCameoMovie@InGameUI@@UAEXABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?stopCameoMovie@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0043B4E0DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0043ACD0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?setInputEnabled@InGameUI@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?get@Rva0044B380ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0044b390@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bfmeGetHT@BfmeThingHT@@QAEHXZ")() throw(...);
extern "C" void __identifier("?selectMatchingAcrossScreen@InGameUI@@UAEHXZ")() throw(...);
extern "C" void __identifier("?rva00448700@InGameUI@@UAEHXZ")() throw(...);
extern "C" void __identifier("?selectMatchingAcrossRegion@InGameUI@@UAEHPAUIRegion2D@@@Z")() throw(...);
extern "C" void __identifier("?buildRegion@InGameUI@@UAEXPBUICoord2D@@0PAUIRegion2D@@@Z")() throw(...);
extern "C" void __identifier("?getDisplayedMaxWarning@InGameUI@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?setDisplayedMaxWarning@InGameUI@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?addFloatingText@Rva004435A0InGameUI@@UAEXABVUnicodeString@@PBURva004435A0Coord3D@@H@Z")() throw(...);
extern "C" void __identifier("?addIdleWorker@InGameUI@@QAEXPAVBfmeItemDB@@@Z")() throw(...);
extern "C" void __identifier("?removeIdleWorker@InGameUI@@UAEXPAVObject@@H@Z")() throw(...);
extern "C" void __identifier("?selectNextIdleWorker@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?recreateControlBar@InGameUI@@UAEXXZ")() throw(...);
extern "C" void __identifier("?updateMax@Rva0043BA50MaxField@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?set@Rva0043BA70@@QAEXXZ")() throw(...);
extern "C" void __identifier("?areTooltipsDisabled@InGameUI@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?getIdleWorkerCount@InGameUI@@EAEHXZ")() throw(...);
extern "C" void __identifier("?findIdleWorker@InGameUI@@EAEPAVObject@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?showIdleWorkerLayout@InGameUI@@EAEXXZ")() throw(...);
extern "C" void __identifier("?hideIdleWorkerLayout@InGameUI@@EAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoCJ@BfmeThingCJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?resetIdleWorker@InGameUI@@EAEXXZ")() throw(...);
extern "C" void __identifier("?make006FBE60@@YAPAVGen00745B10@@XZ")() throw(...);
extern "C" void __identifier("?Rva006FC330@@YAXXZ")() throw(...);
extern "C" void __identifier("?drawSelectionRegion@W3DInGameUI@@MAEXXZ")() throw(...);
extern "C" void __identifier("?drawMoveHints@W3DInGameUI@@MAEXPAVView@@@Z")() throw(...);
extern "C" void __identifier("?rva006fc0c0@Rva006FC0C0Host@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?drawPlaceAngle@W3DInGameUI@@QAEXPAVView@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva006FC3B0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?Rva0044B3C0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0044B3D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@InGameUI@@MAEXAAVXfer@@@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/InGameUI.h
class InGameUI
{
public:
	BFME_TABLE_BASE
	virtual void ui0() = 0;
	virtual void ui1() = 0;
	virtual void ui2() = 0;
	virtual void ui3() = 0;
	virtual void ui4() = 0;
	virtual void ui5() = 0;
	virtual void ui6() = 0;
	virtual void ui7() = 0;
	virtual void ui8() = 0;
	virtual void ui9() = 0;
	virtual void ui10() = 0;
	virtual void ui11() = 0;
	virtual void ui12() = 0;
	virtual void ui13() = 0;
	virtual void ui14() = 0;
	virtual void ui15() = 0;
	virtual void ui16() = 0;
	virtual void ui17() = 0;
	virtual void ui18() = 0;
	virtual void ui19() = 0;
	virtual void ui20() = 0;
	virtual void ui21() = 0;
	virtual void ui22() = 0;
	virtual void ui23() = 0;
	virtual void ui24() = 0;
	virtual void ui25() = 0;
	virtual void ui26() = 0;
	virtual void ui27() = 0;
	virtual void ui28() = 0;
	virtual void ui29() = 0;
	virtual void ui30() = 0;
	virtual void ui31() = 0;
	virtual void ui32() = 0;
	virtual void ui33() = 0;
	virtual void ui34() = 0;
	virtual void ui35() = 0;
	virtual void ui36() = 0;
	virtual void ui37() = 0;
	virtual void ui38() = 0;
	virtual void ui39() = 0;
	virtual void ui40() = 0;
	virtual void ui41() = 0;
	virtual void ui42() = 0;
	virtual void ui43() = 0;
	virtual void ui44() = 0;
	virtual void ui45() = 0;
	virtual void ui46() = 0;
	virtual void ui47() = 0;
	virtual void ui48() = 0;
	virtual void ui49() = 0;
	virtual void ui50() = 0;
	virtual void ui51() = 0;
	virtual void ui52() = 0;
	virtual void ui53() = 0;
	virtual void ui54() = 0;
	virtual void ui55() = 0;
	virtual void ui56() = 0;
	virtual void ui57() = 0;
	virtual void ui58() = 0;
	virtual void ui59() = 0;
	virtual void ui60() = 0;
	virtual void ui61() = 0;
	virtual void ui62() = 0;
	virtual void ui63() = 0;
	virtual void ui64() = 0;
	virtual void ui65() = 0;
	virtual void ui66() = 0;
	virtual void ui67() = 0;
	virtual void ui68() = 0;
	virtual void ui69() = 0;
	virtual void ui70() = 0;
	virtual void ui71() = 0;
	virtual void ui72() = 0;
	virtual void ui73() = 0;
	virtual void ui74() = 0;
	virtual void ui75() = 0;
	virtual void ui76() = 0;
	virtual void ui77() = 0;
	virtual void ui78() = 0;
	virtual void ui79() = 0;
	virtual void ui80() = 0;
	virtual void ui81() = 0;
	virtual void ui82() = 0;
	virtual void ui83() = 0;
	virtual void ui84() = 0;
	virtual void ui85() = 0;
	virtual void ui86() = 0;
	virtual void ui87() = 0;
	virtual void ui88() = 0;
	virtual void ui89() = 0;
	virtual void ui90() = 0;
	virtual void ui91() = 0;
	virtual void ui92() = 0;
	virtual void ui93() = 0;
	virtual void ui94() = 0;
	virtual void ui95() = 0;
	virtual void ui96() = 0;
	virtual void ui97() = 0;
	virtual void ui98() = 0;
	virtual void ui99() = 0;
	virtual void ui100() = 0;
	virtual void ui101() = 0;
	virtual void ui102() = 0;
	virtual void ui103() = 0;
	virtual void ui104() = 0;
	virtual void ui105() = 0;
	virtual void ui106() = 0;
	virtual void ui107() = 0;
	virtual void ui108() = 0;
	virtual void ui109() = 0;
	virtual void ui110() = 0;
	virtual void ui111() = 0;
	virtual void ui112() = 0;
	virtual void ui113() = 0;
	InGameUI();


private:
	unsigned char m_unmodelled_04[4];
};

// The store at +0x08 is a MEMBER with a vftable, not a second base: retail
// writes it AFTER the class's own pointer at +0x00, which is member-construction
// order. A second base is written first instead.
class W3DInGameUIHelper
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( snapshot0, W3DInGameUIHelper, "?handle@Rva006FC3B0@@W7AEXXZ" )
	BFME_TABLE_SLOT( snapshot1, W3DInGameUIHelper, "?Rva0044B3C0@@YAXXZ" )
	BFME_TABLE_SLOT( snapshot2, W3DInGameUIHelper, "?name@Rva0044B3D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( snapshot3, W3DInGameUIHelper, "?DoXfer@InGameUI@@MAEXAAVXfer@@@Z" )
	W3DInGameUIHelper() {}

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DInGameUI.h
class W3DInGameUI : public InGameUI
{
public:
	BFME_TABLE_SLOT( ui0, InGameUI, "??_GW3DInGameUI@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( ui1, InGameUI, "?init@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui2, InGameUI, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( ui3, InGameUI, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( ui4, InGameUI, "?reset@W3DInGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui5, InGameUI, "?update@W3DInGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui6, InGameUI, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( ui7, InGameUI, "?draw@W3DInGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui8, InGameUI, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( ui9, InGameUI, "?popupMessage@InGameUI@@UAEXABVAsciiString@@HHHH_N1@Z" )
	BFME_TABLE_SLOT( ui10, InGameUI, "?bfmeGoHC@BfmeThingHC@@QAEXHHHHHH@Z" )
	BFME_TABLE_SLOT( ui11, InGameUI, "?body@Rva0043DEF0Body@@QAAXPBXVUnicodeString@@ZZ" )
	BFME_TABLE_SLOT( ui12, InGameUI, "?rva0043ded0@@YAXPAXVBFMERetailAsciiString@@ZZ" )
	BFME_TABLE_SLOT( ui13, InGameUI, "?body@Rva0043DEE0Body@@QAAXVUnicodeString@@ZZ" )
	BFME_TABLE_SLOT( ui14, InGameUI, "?messageColor@InGameUI@@UAAXPBURGBColor@@VUnicodeString@@ZZ" )
	BFME_TABLE_SLOT( ui15, InGameUI, "?message@InGameUI@@UAAXVAsciiString@@ZZ" )
	BFME_TABLE_SLOT( ui16, InGameUI, "?message@InGameUI@@UAAXVUnicodeString@@ZZ" )
	BFME_TABLE_SLOT( ui17, InGameUI, "?toggleFlag@Rva0044B310Flag@@QAEXXZ" )
	BFME_TABLE_SLOT( ui18, InGameUI, "?get@Rva0044B330ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( ui19, InGameUI, "?method@Rva00441D30@@QAEXVUnicodeString@@H@Z" )
	BFME_TABLE_SLOT( ui20, InGameUI, "?subtitleLabelRva0043E510@InGameUI@@UAEXABVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( ui21, InGameUI, "?removeMilitarySubtitle@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui22, InGameUI, "?bfmeForward@Gen_0043BC10@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( ui23, InGameUI, "?forward@Rva0043BC30VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( ui24, InGameUI, "?displayCantBuildMessage@InGameUI@@UAEXW4LegalBuildCode@@@Z" )
	BFME_TABLE_SLOT( ui25, InGameUI, "?beginAreaSelectHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui26, InGameUI, "?endAreaSelectHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui27, InGameUI, "?createMoveHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui28, InGameUI, "?createAttackHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui29, InGameUI, "?createForceAttackHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui30, InGameUI, "?createMouseoverHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui31, InGameUI, "?createCommandHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui32, InGameUI, "?createGarrisonHint@InGameUI@@UAEXPBVGameMessage@@@Z" )
	BFME_TABLE_SLOT( ui33, InGameUI, "?addSuperweapon@InGameUI@@UAEXHABVAsciiString@@W4ObjectID@@PBVSpecialPowerTemplate@@@Z" )
	BFME_TABLE_SLOT( ui34, InGameUI, "?removeSuperweapon@InGameUI@@UAE_NHABVAsciiString@@W4ObjectID@@PBVSpecialPowerTemplate@@@Z" )
	BFME_TABLE_SLOT( ui35, InGameUI, "?objectChangedTeam@InGameUI@@UAEXPBVObject@@HH@Z" )
	BFME_TABLE_SLOT( ui36, InGameUI, "?setSuperweaponDisplayEnabledByScript@InGameUI@@UAEX_N@Z" )
	BFME_TABLE_SLOT( ui37, InGameUI, "?m@Gen_0043aa80@@QAEDXZ" )
	BFME_TABLE_SLOT( ui38, InGameUI, "?bfmeGo1115A@BfmeW1115@@QAEXPAUBfmeArg1115@@@Z" )
	BFME_TABLE_SLOT( ui39, InGameUI, "?bfmeGo1115B@BfmeW1115@@QAEXPAUBfmeArg1115@@@Z" )
	BFME_TABLE_SLOT( ui40, InGameUI, "?setScrolling@InGameUI@@UAEX_N@Z" )
	BFME_TABLE_SLOT( ui41, InGameUI, "?get@Rva0043AD60ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( ui42, InGameUI, "?set@Rva0043AD70Source@@QAEXE@Z" )
	BFME_TABLE_SLOT( ui43, InGameUI, "?get@Rva0043AD90ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( ui44, InGameUI, "?set@Rva0043ADA0PairSlot@@QAEXHH@Z" )
	BFME_TABLE_SLOT( ui45, InGameUI, "?copyTo@Rva0043ADC0Source@@QAEXPAURva0043ADC0Pair@@@Z" )
	BFME_TABLE_SLOT( ui46, InGameUI, "?setGUICommand@InGameUI@@UAEXPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( ui47, InGameUI, "?get_value@Rva97150Offset560Getter@@QAEIXZ" )
	BFME_TABLE_SLOT( ui48, InGameUI, "?placeBuildAvailable@InGameUI@@UAEXPBVThingTemplate@@PAVDrawable@@@Z" )
	BFME_TABLE_SLOT( ui49, InGameUI, "?get@Rva0043B130DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui50, InGameUI, "?get@Rva0043B140DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui51, InGameUI, "?bfmeSetBox@Gen_0043B150@@QAEXPBVBfmePointGT@@@Z" )
	BFME_TABLE_SLOT( ui52, InGameUI, "?set@Rva0043B1A0@@QAEXPBURva0043B1A0Pair@@@Z" )
	BFME_TABLE_SLOT( ui53, InGameUI, "?get@Rva0043B1D0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( ui54, InGameUI, "?bfmeGetPairs@Gen_0043B1E0@@QBEXPAVBfmePairEJ@@0@Z" )
	BFME_TABLE_SLOT( ui55, InGameUI, "?bfmeValue@Gen_0043B230@@QBEMXZ" )
	BFME_TABLE_SLOT( ui56, InGameUI, "?selectDrawable@InGameUI@@UAEXPAVDrawable@@@Z" )
	BFME_TABLE_SLOT( ui57, InGameUI, "?deselectDrawable@InGameUI@@UAEXPAVDrawable@@@Z" )
	BFME_TABLE_SLOT( ui58, InGameUI, "?deselectAllDrawables@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui59, InGameUI, "?rva00446550@InGameUI@@UAEX_NPAVPlayer@@@Z" )
	BFME_TABLE_SLOT( ui60, InGameUI, "?get@Rva0044B340DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui61, InGameUI, "?m@Gen_0044b350@@QAEHXZ" )
	BFME_TABLE_SLOT( ui62, InGameUI, "?get@Rva0044B360DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui63, InGameUI, "?getAllSelectedDrawables@InGameUI@@UBEPBV?$list@PAVDrawable@@V?$allocator@PAVDrawable@@@_STL@@@_STL@@XZ" )
	BFME_TABLE_SLOT( ui64, InGameUI, "?filterLocalEntries@Rva00442D20Owner@@QAEPAVRva00442D20List@@XZ" )
	BFME_TABLE_SLOT( ui65, InGameUI, "?getFirstSelectedDrawable@InGameUI@@UAEPAVDrawable@@XZ" )
	BFME_TABLE_SLOT( ui66, InGameUI, "?get@Rva0044B370DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui67, InGameUI, "?isDrawableSelected@InGameUI@@UBE_NW4DrawableID@@@Z" )
	BFME_TABLE_SLOT( ui68, InGameUI, "?bfmeHasVQ@BfmeOwnerVQ@@QAEDI@Z" )
	BFME_TABLE_SLOT( ui69, InGameUI, "?bfmeHasWQ@BfmeOwnerWQ@@QAEDI@Z" )
	BFME_TABLE_SLOT( ui70, InGameUI, "?setRadiusCursor@InGameUI@@UAEXW4RadiusCursorType@@PBVSpecialPowerTemplate@@W4WeaponSlotType@@_N@Z" )
	BFME_TABLE_SLOT( ui71, InGameUI, "?invoke@Rva0043A690Object@@QAEXXZ" )
	BFME_TABLE_SLOT( ui72, InGameUI, "?setInputEnabled@InGameUI@@UAEX_NPA_N@Z" )
	BFME_TABLE_SLOT( ui73, InGameUI, "?forward@Rva0043B420VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( ui74, InGameUI, "?bfmeRun@Gen_004410A0@@QAEXXZ" )
	BFME_TABLE_SLOT( ui75, InGameUI, "?postDraw@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui76, InGameUI, "?inGameTailA0_0043B4F0@W3DInGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui77, InGameUI, "?bfmeGoBLD@@YGXPAX@Z" )
	BFME_TABLE_SLOT( ui78, InGameUI, "?bfmeClear@Bfme5Panel@@QAEXXZ" )
	BFME_TABLE_SLOT( ui79, InGameUI, "?call@Rva0043B4C0@@QAEHXZ" )
	BFME_TABLE_SLOT( ui80, InGameUI, "?playCameoMovie@InGameUI@@UAEXABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( ui81, InGameUI, "?stopCameoMovie@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui82, InGameUI, "?get@Rva0043B4E0DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( ui83, InGameUI, "?get@Rva0043ACD0@@QAEIXZ" )
	BFME_TABLE_SLOT( ui84, InGameUI, "?setInputEnabled@InGameUI@@UAEX_N@Z" )
	BFME_TABLE_SLOT( ui85, InGameUI, "?get@Rva0044B380ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( ui86, InGameUI, "?m@Gen_0044b390@@QAEIXZ" )
	BFME_TABLE_SLOT( ui87, InGameUI, "?bfmeGetHT@BfmeThingHT@@QAEHXZ" )
	BFME_TABLE_SLOT( ui88, InGameUI, "?selectMatchingAcrossScreen@InGameUI@@UAEHXZ" )
	BFME_TABLE_SLOT( ui89, InGameUI, "?rva00448700@InGameUI@@UAEHXZ" )
	BFME_TABLE_SLOT( ui90, InGameUI, "?selectMatchingAcrossRegion@InGameUI@@UAEHPAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( ui91, InGameUI, "?buildRegion@InGameUI@@UAEXPBUICoord2D@@0PAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( ui92, InGameUI, "?getDisplayedMaxWarning@InGameUI@@UAE_NXZ" )
	BFME_TABLE_SLOT( ui93, InGameUI, "?setDisplayedMaxWarning@InGameUI@@UAEX_N@Z" )
	BFME_TABLE_SLOT( ui94, InGameUI, "?addFloatingText@Rva004435A0InGameUI@@UAEXABVUnicodeString@@PBURva004435A0Coord3D@@H@Z" )
	BFME_TABLE_SLOT( ui95, InGameUI, "?addIdleWorker@InGameUI@@QAEXPAVBfmeItemDB@@@Z" )
	BFME_TABLE_SLOT( ui96, InGameUI, "?removeIdleWorker@InGameUI@@UAEXPAVObject@@H@Z" )
	BFME_TABLE_SLOT( ui97, InGameUI, "?selectNextIdleWorker@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui98, InGameUI, "?recreateControlBar@InGameUI@@UAEXXZ" )
	BFME_TABLE_SLOT( ui99, InGameUI, "?updateMax@Rva0043BA50MaxField@@QAEXI@Z" )
	BFME_TABLE_SLOT( ui100, InGameUI, "?set@Rva0043BA70@@QAEXXZ" )
	BFME_TABLE_SLOT( ui101, InGameUI, "?areTooltipsDisabled@InGameUI@@UBE_NXZ" )
	BFME_TABLE_SLOT( ui102, InGameUI, "?getIdleWorkerCount@InGameUI@@EAEHXZ" )
	BFME_TABLE_SLOT( ui103, InGameUI, "?findIdleWorker@InGameUI@@EAEPAVObject@@PAV2@@Z" )
	BFME_TABLE_SLOT( ui104, InGameUI, "?showIdleWorkerLayout@InGameUI@@EAEXXZ" )
	BFME_TABLE_SLOT( ui105, InGameUI, "?hideIdleWorkerLayout@InGameUI@@EAEXXZ" )
	BFME_TABLE_SLOT( ui106, InGameUI, "?bfmeGoCJ@BfmeThingCJ@@QAEXXZ" )
	BFME_TABLE_SLOT( ui107, InGameUI, "?resetIdleWorker@InGameUI@@EAEXXZ" )
	BFME_TABLE_SLOT( ui108, InGameUI, "?make006FBE60@@YAPAVGen00745B10@@XZ" )
	BFME_TABLE_SLOT( ui109, InGameUI, "?Rva006FC330@@YAXXZ" )
	BFME_TABLE_SLOT( ui110, InGameUI, "?drawSelectionRegion@W3DInGameUI@@MAEXXZ" )
	BFME_TABLE_SLOT( ui111, InGameUI, "?drawMoveHints@W3DInGameUI@@MAEXPAVView@@@Z" )
	BFME_TABLE_SLOT( ui112, InGameUI, "?rva006fc0c0@Rva006FC0C0Host@@QAEXH@Z" )
	BFME_TABLE_SLOT( ui113, InGameUI, "?drawPlaceAngle@W3DInGameUI@@QAEXPAVView@@@Z" )
	W3DInGameUI();

private:
	W3DInGameUIHelper m_helper;				// +0x08
	unsigned char m_unmodelled_0C[ 0x13AC - 0x0C ];
	Int m_first[ 25 ];						// +0x13AC
	Int m_second[ 25 ];						// +0x1410
	Int m_unmodelled_1474;					// +0x1474
	Int m_unmodelled_1478;					// +0x1478
};

// ??0W3DInGameUI@@QAE@XZ
W3DInGameUI::W3DInGameUI()
{
	for( Int i = 0; i < 25; ++i )
	{
		m_first[ i ] = 0;
		m_second[ i ] = 0;
	}

	m_unmodelled_1474 = 0;
	m_unmodelled_1478 = 0;
}
