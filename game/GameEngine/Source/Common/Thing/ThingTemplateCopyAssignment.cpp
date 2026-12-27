// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWLib
// BFME's expanded ThingTemplate copy assignment.  The Zero Hour twin is the
// compiler-generated ThingTemplate::operator= in ThingFactory.cpp; the BFME
// record keeps that order but adds the fields visible in the retail body.

class ScienceInfoBase
{
public:
	ScienceInfoBase &operator=(const ScienceInfoBase &other);

private:
	char m_bfmeHead[0x0c];
};

#include "unicode_string.h"

// Retail assigns the four text members through StringBase<unsigned short>::set
// at 0x00888530, not through UnicodeString::operator=.
static __forceinline void assignText(UnicodeString &target, const UnicodeString &source)
{
	reinterpret_cast<StringBase<unsigned short> &>(target).set(
		reinterpret_cast<const StringBase<unsigned short> &>(source));
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "ascii_string.h"

struct KindOfBlock
{
	unsigned int m_values[6];
};

struct BfmeCopyElementA
{
	BfmeCopyElementA *bfmeAssign(BfmeCopyElementA *source);
	unsigned char m_bfmeBytes[0x5c];
};

class Rva0076F980Mid
{
public:
	Rva0076F980Mid &operator=(const Rva0076F980Mid &other);

private:
	unsigned int m_data[3];
};

class BfmeThingBVA
{
public:
	void bfmeStepBVA(BfmeThingBVA *other);

	BfmeThingBVA *bfmeGoBVA_CopyHelper(BfmeThingBVA *other)
	{
		if (this != other)
		{
			bfmeStepBVA(other);
			m_bfmeFlag = true;
			m_bfmeWhat = other->m_bfmeWhat;
		}
		return this;
	}

	unsigned char m_bfmeHead[0x0c];
	int m_bfmeWhat;
	bool m_bfmeFlag;
};

// The callees below are incremental-link thunks.  Their ledger names have no
// parameters, but the retail call sites use the thiscall ABI of the body they
// forward to.  Casting only the call expression preserves both the known thunk
// relocation and the real destination/source register sequence.
extern "C" void __identifier("??4?$vector@US4Poly00136170@@V?$allocator@US4Poly00136170@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4AudioArray@@QAEAAV0@ABV0@@Z")();
extern "C" void __identifier("??4?$vector@VOpen2Elem138090@@V?$allocator@VOpen2Elem138090@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$vector@URva00138F00Element@@V?$allocator@URva00138F00Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$vector@URva00136C10Element@@V?$allocator@URva00136C10Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")();
extern "C" void __identifier("??4?$vector@UGen_t_00136ec0_p4pod@@V?$allocator@UGen_t_00136ec0_p4pod@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")();

class BfmeCopyReceiver
{
};

union BfmeCopyCall
{
	void (*freeFunction)();
	void (BfmeCopyReceiver::*memberFunction)(const void *);
};

#define BFME_COPY_THUNK(thunk, target, source) do { \
	BfmeCopyCall _call; \
	_call.freeFunction = (thunk); \
	(((BfmeCopyReceiver *)(target))->*_call.memberFunction)((source)); \
} while (0)

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public ScienceInfoBase
{
public:
	ThingTemplate &operator=(const ThingTemplate &other);

private:
	UnicodeString m_displayName;
	UnicodeString m_description;
	UnicodeString m_recruitText;
	UnicodeString m_reviveText;

	AsciiString m_hotkey;
	AsciiString m_nameString;
	AsciiString m_editorName;
	AsciiString m_defaultOwningSide;
	AsciiString m_commandSetString;
	AsciiString m_selectedPortraitImageName;
	AsciiString m_buttonImageName;
	AsciiString m_upgradeCameoUpgradeNames[5];
	AsciiString m_shadowTextureName;
	AsciiString m_unknownString50;
	AsciiString m_unknownString54;
	AsciiString m_experienceScalarTableName;
	AsciiString m_unknownString5c;

	BfmeCopyElementA m_geometryInfo;
	unsigned char m_unknownGeometry[0x0c];
	KindOfBlock m_kindOf;
	unsigned char m_unknownE0[0x1b4];

	struct Raw12
	{
		unsigned int m_words[3];
	};

	Raw12 m_behaviorModuleInfo;
	Raw12 m_drawModuleInfo;
	Raw12 m_clientUpdateModuleInfo;
	Raw12 m_clientBehaviorModuleInfo;
	Raw12 m_unknownModule2c4;
	Rva0076F980Mid m_buildVariations;
	Rva0076F980Mid m_unknownMid2dc;
	Rva0076F980Mid m_unknownMid2e8;
	unsigned int m_unknown2f4;
	Raw12 m_unknown2f8;
	Raw12 m_unknown304;
	Raw12 m_unknown310;
	Raw12 m_unknown31c;
	Raw12 m_unitSpecificSounds;
	Raw12 m_unitSpecificFX;
	Raw12 m_unknown340;
	Raw12 m_unknown34c;
	Raw12 m_browser;
	BfmeThingBVA m_bfmeBVA[2];

	unsigned int m_scalar038c;
	unsigned int m_scalar0390;
	unsigned int m_scalar0394;
	unsigned int m_fenceWidth;
	unsigned int m_fenceXOffset;
	unsigned int m_scalar03a0;
	unsigned int m_visionRange;
	unsigned int m_shroudClearingRange;
	unsigned int m_scalar03ac;
	unsigned int m_placementViewAngle;
	unsigned int m_factoryExitWidth;
	unsigned int m_factoryExtraBibWidth;
	unsigned int m_buildTime;
	unsigned int m_assetScale;
	unsigned int m_instanceScaleFuzziness;
	unsigned int m_shadowSizeX;
	unsigned int m_shadowSizeY;
	unsigned int m_shadowOffsetX;
	unsigned int m_shadowOffsetY;
	unsigned int m_scalar03d8;
	unsigned int m_scalar03dc;
	unsigned int m_scalar03e0;
	unsigned int m_scalar03e4;
	unsigned int m_scalar03e8;
	unsigned int m_scalar03ec;
	unsigned int m_scalar03f0;
	unsigned int m_scalar03f4;
	unsigned int m_scalar03f8;
	unsigned int m_scalar03fc;
	unsigned int m_scalar0400;
	unsigned int m_scalar0404;
	unsigned int m_scalar0408;
	unsigned int m_scalar040c;
	unsigned int m_scalar0410;
	unsigned int m_scalar0414;
	unsigned int m_energyProduction;
	unsigned int m_energyBonus;
	unsigned int m_displayColor;
	unsigned int m_occlusionDelay;
	unsigned int m_scalar0428;
	unsigned int m_scalar042c;
	unsigned int m_scalar0430;
	unsigned int m_scalar0434;
	unsigned int m_scalar0438;
	unsigned int m_scalar043c;
	unsigned int m_scalar0440;
	unsigned int m_scalar0444;
	unsigned int m_scalar0448;
	unsigned int m_scalar044c;
	unsigned int m_scalar0450;
	unsigned int m_scalar0454;
	unsigned int m_scalar0458;
	unsigned int m_scalar045c;
	unsigned int m_scalar0460;
	unsigned int m_scalar0464;
	unsigned int m_scalar0468;
	unsigned int m_scalar046c;
	unsigned int m_scalar0470;
	unsigned int m_scalar0474;

	unsigned short m_short0478;
	unsigned short m_buildCost;
	unsigned short m_refundValue;
	unsigned short m_threatValue;
	unsigned short m_maxSimultaneousOfType;
	unsigned short m_shadowType;

	unsigned char m_isPrerequisite;
	unsigned char m_isBridge;
	unsigned char m_byte0486;
	unsigned char m_isTrainable;
	unsigned char m_isForbidden;
	unsigned char m_byte0489;
	unsigned char m_byte048a;
	unsigned char m_byte048b;
	unsigned char m_byte048c;
	unsigned char m_byte048d;
	unsigned char m_byte048e;
	unsigned char m_byte048f;
	unsigned char m_radarPriority;
	unsigned char m_transportSlotCount;
	unsigned char m_buildable;
	unsigned char m_buildCompletion;
	unsigned char m_editorSorting;
	unsigned char m_byte0495;
	unsigned char m_byte0496;
	unsigned char m_structureRubbleHeight;
	unsigned char m_byte0498;
	unsigned char m_crusherLevel;
	unsigned char m_crushableLevel;
	unsigned char m_byte049b;
	unsigned char m_byte049c;
	unsigned char m_byte049d;

	unsigned int m_dword04a0;
	unsigned int m_dword04a4;
	unsigned int m_dword04a8;
	unsigned int m_dword04ac;
	unsigned char m_byte04b0;
	unsigned char m_byte04b1;
	unsigned int m_dword04b4;
	Raw12 m_liveCameraOffset;
	unsigned int m_dword04c4;
	unsigned char m_byte04c8;
	unsigned char m_byte04c9;
	unsigned char m_byte04ca;
	unsigned char m_byte04cb;
	unsigned char m_byte04cc;
	unsigned char m_byte04cd;
	unsigned int m_dword04d0;
};

ThingTemplate &ThingTemplate::operator=(const ThingTemplate &other)
{
	ScienceInfoBase::operator=(other);

	assignText(m_displayName, other.m_displayName);
	assignText(m_description, other.m_description);
	assignText(m_recruitText, other.m_recruitText);
	assignText(m_reviveText, other.m_reviveText);
	m_hotkey = other.m_hotkey;
	m_nameString = other.m_nameString;
	m_editorName = other.m_editorName;
	m_defaultOwningSide = other.m_defaultOwningSide;
	m_commandSetString = other.m_commandSetString;
	m_selectedPortraitImageName = other.m_selectedPortraitImageName;
	m_buttonImageName = other.m_buttonImageName;
	register AsciiString *upgradeTarget = m_upgradeCameoUpgradeNames;
	register int upgradeDifference = (char *)other.m_upgradeCameoUpgradeNames
		- (char *)m_upgradeCameoUpgradeNames;
	register int upgradeCount = 5;
	do
	{
		upgradeTarget->operator=(*(AsciiString *)
			((char *)upgradeTarget + upgradeDifference));
		++upgradeTarget;
		--upgradeCount;
	} while (upgradeCount != 0);
	m_shadowTextureName = other.m_shadowTextureName;
	m_unknownString50 = other.m_unknownString50;
	m_unknownString54 = other.m_unknownString54;
	m_experienceScalarTableName = other.m_experienceScalarTableName;
	m_unknownString5c = other.m_unknownString5c;

	m_geometryInfo.bfmeAssign(
		const_cast<BfmeCopyElementA *>(&other.m_geometryInfo));
	BFME_COPY_THUNK(__identifier("??4?$vector@US4Poly00136170@@V?$allocator@US4Poly00136170@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknownGeometry,
		&other.m_unknownGeometry);

	m_kindOf = other.m_kindOf;

	BFME_COPY_THUNK(__identifier("??4AudioArray@@QAEAAV0@ABV0@@Z"), &m_unknownE0, &other.m_unknownE0);
	BFME_COPY_THUNK(__identifier("??4?$vector@VOpen2Elem138090@@V?$allocator@VOpen2Elem138090@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_behaviorModuleInfo,
		&other.m_behaviorModuleInfo);
	BFME_COPY_THUNK(__identifier("??4?$vector@VOpen2Elem138090@@V?$allocator@VOpen2Elem138090@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_drawModuleInfo,
		&other.m_drawModuleInfo);
	BFME_COPY_THUNK(__identifier("??4?$vector@VOpen2Elem138090@@V?$allocator@VOpen2Elem138090@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_clientUpdateModuleInfo,
		&other.m_clientUpdateModuleInfo);
	BFME_COPY_THUNK(__identifier("??4?$vector@VOpen2Elem138090@@V?$allocator@VOpen2Elem138090@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_clientBehaviorModuleInfo,
		&other.m_clientBehaviorModuleInfo);
	BFME_COPY_THUNK(__identifier("??4?$vector@URva00138F00Element@@V?$allocator@URva00138F00Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknownModule2c4,
		&other.m_unknownModule2c4);
	m_buildVariations = other.m_buildVariations;
	m_unknownMid2dc = other.m_unknownMid2dc;
	m_unknownMid2e8 = other.m_unknownMid2e8;
	m_unknown2f4 = other.m_unknown2f4;
	BFME_COPY_THUNK(__identifier("??4?$vector@URva00136C10Element@@V?$allocator@URva00136C10Element@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown2f8, &other.m_unknown2f8);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137010_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown304, &other.m_unknown304);
	BFME_COPY_THUNK(__identifier("??4?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown310, &other.m_unknown310);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_001370f0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown31c, &other.m_unknown31c);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137960_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unitSpecificSounds,
		&other.m_unitSpecificSounds);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00137a40_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unitSpecificFX, &other.m_unitSpecificFX);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_001371d0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown340, &other.m_unknown340);
	BFME_COPY_THUNK(__identifier("??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00138a10_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z"), &m_unknown34c, &other.m_unknown34c);
	BFME_COPY_THUNK(__identifier("??4?$vector@UGen_t_00136ec0_p4pod@@V?$allocator@UGen_t_00136ec0_p4pod@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z"), &m_browser, &other.m_browser);

	for (int i = 0; i < 2; ++i)
	{
		m_bfmeBVA[i].bfmeGoBVA_CopyHelper(
			const_cast<BfmeThingBVA *>(&other.m_bfmeBVA[i]));
	}

	m_scalar038c = other.m_scalar038c;
	m_scalar0390 = other.m_scalar0390;
	m_scalar0394 = other.m_scalar0394;
	m_fenceWidth = other.m_fenceWidth;
	m_fenceXOffset = other.m_fenceXOffset;
	m_scalar03a0 = other.m_scalar03a0;
	m_visionRange = other.m_visionRange;
	m_shroudClearingRange = other.m_shroudClearingRange;
	m_scalar03ac = other.m_scalar03ac;
	m_placementViewAngle = other.m_placementViewAngle;
	m_factoryExitWidth = other.m_factoryExitWidth;
	m_factoryExtraBibWidth = other.m_factoryExtraBibWidth;
	m_buildTime = other.m_buildTime;
	m_assetScale = other.m_assetScale;
	m_instanceScaleFuzziness = other.m_instanceScaleFuzziness;
	m_shadowSizeX = other.m_shadowSizeX;
	m_shadowSizeY = other.m_shadowSizeY;
	m_shadowOffsetX = other.m_shadowOffsetX;
	m_shadowOffsetY = other.m_shadowOffsetY;
	m_scalar03d8 = other.m_scalar03d8;
	m_scalar03dc = other.m_scalar03dc;
	m_scalar03e0 = other.m_scalar03e0;
	m_scalar03e4 = other.m_scalar03e4;
	m_scalar03e8 = other.m_scalar03e8;
	m_scalar03ec = other.m_scalar03ec;
	m_scalar03f0 = other.m_scalar03f0;
	m_scalar03f4 = other.m_scalar03f4;
	m_scalar03f8 = other.m_scalar03f8;
	m_scalar03fc = other.m_scalar03fc;
	m_scalar0400 = other.m_scalar0400;
	m_scalar0404 = other.m_scalar0404;
	m_scalar0408 = other.m_scalar0408;
	m_scalar040c = other.m_scalar040c;
	m_scalar0410 = other.m_scalar0410;
	m_scalar0414 = other.m_scalar0414;
	m_energyProduction = other.m_energyProduction;
	m_energyBonus = other.m_energyBonus;
	m_displayColor = other.m_displayColor;
	m_occlusionDelay = other.m_occlusionDelay;
	m_scalar0428 = other.m_scalar0428;
	m_scalar042c = other.m_scalar042c;
	m_scalar0430 = other.m_scalar0430;
	m_scalar0434 = other.m_scalar0434;
	m_scalar0438 = other.m_scalar0438;
	m_scalar043c = other.m_scalar043c;
	m_scalar0440 = other.m_scalar0440;
	m_scalar0444 = other.m_scalar0444;
	m_scalar0448 = other.m_scalar0448;
	m_scalar044c = other.m_scalar044c;
	m_scalar0450 = other.m_scalar0450;
	m_scalar0454 = other.m_scalar0454;
	m_scalar0458 = other.m_scalar0458;
	m_scalar045c = other.m_scalar045c;
	m_scalar0460 = other.m_scalar0460;
	m_scalar0464 = other.m_scalar0464;
	m_scalar0468 = other.m_scalar0468;
	m_scalar046c = other.m_scalar046c;
	m_scalar0470 = other.m_scalar0470;
	m_scalar0474 = other.m_scalar0474;

	m_short0478 = other.m_short0478;
	m_buildCost = other.m_buildCost;
	m_refundValue = other.m_refundValue;
	m_threatValue = other.m_threatValue;
	m_maxSimultaneousOfType = other.m_maxSimultaneousOfType;
	m_shadowType = other.m_shadowType;

	m_isPrerequisite = other.m_isPrerequisite;
	m_isBridge = other.m_isBridge;
	m_byte0486 = other.m_byte0486;
	m_isTrainable = other.m_isTrainable;
	m_isForbidden = other.m_isForbidden;
	m_byte0489 = other.m_byte0489;
	m_byte048a = other.m_byte048a;
	m_byte048b = other.m_byte048b;
	m_byte048c = other.m_byte048c;
	m_byte048d = other.m_byte048d;
	m_byte048e = other.m_byte048e;
	m_byte048f = other.m_byte048f;
	m_radarPriority = other.m_radarPriority;
	m_transportSlotCount = other.m_transportSlotCount;
	m_buildable = other.m_buildable;
	m_buildCompletion = other.m_buildCompletion;
	m_editorSorting = other.m_editorSorting;
	m_byte0495 = other.m_byte0495;
	m_byte0496 = other.m_byte0496;
	m_structureRubbleHeight = other.m_structureRubbleHeight;
	m_byte0498 = other.m_byte0498;
	m_crusherLevel = other.m_crusherLevel;
	m_crushableLevel = other.m_crushableLevel;
	m_byte049b = other.m_byte049b;
	m_byte049c = other.m_byte049c;
	m_byte049d = other.m_byte049d;

	m_dword04a0 = other.m_dword04a0;
	m_dword04a4 = other.m_dword04a4;
	m_dword04a8 = other.m_dword04a8;
	m_dword04ac = other.m_dword04ac;
	m_byte04b0 = other.m_byte04b0;
	m_byte04b1 = other.m_byte04b1;
	m_dword04b4 = other.m_dword04b4;
	m_liveCameraOffset = other.m_liveCameraOffset;
	m_dword04c4 = other.m_dword04c4;
	m_byte04c8 = other.m_byte04c8;
	m_byte04c9 = other.m_byte04c9;
	m_byte04ca = other.m_byte04ca;
	m_byte04cb = other.m_byte04cb;
	m_byte04cc = other.m_byte04cc;
	m_byte04cd = other.m_byte04cd;
	m_dword04d0 = other.m_dword04d0;

	return *this;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??4ScienceInfoBase@@QAEAAV0@ABV0@@Z=?m@Gen_00094900@@QAEPAXH@Z")
#pragma comment(linker, "/alternatename:?bfmeStepBVA@BfmeThingBVA@@QAEXPAV1@@Z=??4?$_Rb_tree@HU?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00135df0_p12cd@@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z")
#pragma comment(linker, "/alternatename:??4Rva0076F980Mid@@QAEAAV0@ABV0@@Z=??4?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAEAAV01@ABV01@@Z")
