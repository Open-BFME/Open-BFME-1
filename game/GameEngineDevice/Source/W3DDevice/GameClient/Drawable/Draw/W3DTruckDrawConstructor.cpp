// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: W3DTruckDraw constructor at retail 0x0077FB20.
// The BFME vehicle layout carries three 12-byte particle handles and two
// 0x70-byte AudioEventRTS members after the scripted-model base.

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"


#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?advanceRecord@Rva0076BE90Cursor@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva0075C8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1028D@BfmeD1028@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?body@Rva0075C890Body@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z")() throw(...);
extern "C" void __identifier("?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?eraseId@Rva00769D00Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ")() throw(...);
extern "C" void __identifier("?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z")() throw(...);
extern "C" void __identifier("?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z")() throw(...);
extern "C" void __identifier("?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z")() throw(...);
extern "C" void __identifier("?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751D70@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00760600@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z")() throw(...);
extern "C" void __identifier("?method@BfmeRva64290@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Gen_007639E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva007638E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva00767B30@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva00767C70@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?rva00762F40@W3DModelDraw@@UAE_N_N@Z")() throw(...);
extern "C" void __identifier("?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z")() throw(...);
extern "C" void __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")() throw(...);
extern "C" void __identifier("?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?setPauseAnimation@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setSelectable@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setup@Rva00764220@@QAEXHVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z")() throw(...);

class Thing;
class ModuleData;

// Reuse the proven dual-vtable scripted-model base layout from
// W3DSupplyDrawConstructors.cpp.  Its constructor is the retail ILT at
// 0x000285EC.
class DrawModule
{
public:
	virtual void drawModuleAnchor();

private:
	Char m_data[ 8 ];
};

class W3DModelDrawInterface
{
public:
	virtual void w3dModelDrawInterfaceAnchor() = 0; // slot not modelled; pure so the COMDAT vftable links
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
	virtual void tableSlot38() = 0;
	virtual void tableSlot39() = 0;
	virtual void tableSlot40() = 0;
	virtual void tableSlot41() = 0;
};

class W3DScriptedModelDraw : public DrawModule, public W3DModelDrawInterface
{
public:
	W3DScriptedModelDraw( Thing *, const ModuleData * );
	~W3DScriptedModelDraw() throw();

private:
	Char m_unmodelled_10[ 0x27C - 0x10 ];
};

class BfmeParticleSystemHandle
{
public:
	BfmeParticleSystemHandle( void *system ) throw(...)
	{
		m_system = system;
		m_next = 0;
		m_previous = 0;
	}

	~BfmeParticleSystemHandle() throw();

private:
	void *m_system;
	BfmeParticleSystemHandle *m_previous;
	BfmeParticleSystemHandle *m_next;
};

class BfmeTruckZeroSlots
{
public:
	BfmeTruckZeroSlots()
	{
		m_00 = 0;
		m_04 = 0;
		m_08 = 0;
		m_0c = 0;
		m_10 = 0;
		m_14 = 0;
		m_18 = 0;
		m_1c = 0;
		m_20 = 0;
		m_24 = 0;
		m_28 = 0;
		m_2c = 0;
		m_30 = 0;
		m_34 = 0;
		m_38 = 0;
		m_3c = 0;
		m_40 = 0;
		m_44 = 0;
		m_48 = 0;
		m_4c = 0;
		m_50 = 0;
		m_54 = 0;
		m_58 = 0;
		m_5c = 0;
		m_60 = 0;
	}

private:
	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
	int m_20;
	int m_24;
	int m_28;
	int m_2c;
	int m_30;
	int m_34;
	int m_38;
	int m_3c;
	int m_40;
	int m_44;
	int m_48;
	int m_4c;
	int m_50;
	int m_54;
	int m_58;
	int m_5c;
	int m_60;
};

#include "ascii_string.h"

extern AsciiString TheEmptyString;

class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &, int );
	virtual ~AudioEventRTS();

private:
	Char m_storage[ 0x6C ];
};

class W3DTruckDraw : public W3DScriptedModelDraw
{
public:
	W3DTruckDraw( Thing *, const ModuleData * );

private:
	Bool m_effectsInitialized;
	Bool m_wasAirborne;
	Bool m_isPowersliding;
	BfmeParticleSystemHandle m_dustEffect;
	BfmeParticleSystemHandle m_dirtEffect;
	BfmeParticleSystemHandle m_powerslideEffect;
	BfmeTruckZeroSlots m_unmodelled_2a4;
	AudioEventRTS m_powerslideSound;
	AudioEventRTS m_landingSound;
	int m_unmodelled_3e8;
public:
	BFME_TABLE_SLOT( tableSlot01, W3DModelDrawInterface, "?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, W3DModelDrawInterface, "?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, W3DModelDrawInterface, "?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DModelDrawInterface, "?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, W3DModelDrawInterface, "?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, W3DModelDrawInterface, "?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z" )
	BFME_TABLE_SLOT( tableSlot07, W3DModelDrawInterface, "?body@Rva0075C890Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot08, W3DModelDrawInterface, "?invoke@Rva00751D70@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DModelDrawInterface, "?rva0076EB10@Rva0076EB50@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DModelDrawInterface, "?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z" )
	BFME_TABLE_SLOT( tableSlot11, W3DModelDrawInterface, "?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z" )
	BFME_TABLE_SLOT( tableSlot12, W3DModelDrawInterface, "?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DModelDrawInterface, "?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z" )
	BFME_TABLE_SLOT( tableSlot14, W3DModelDrawInterface, "?bfmeGo1028D@BfmeD1028@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot15, W3DModelDrawInterface, "?setup@Rva00764220@@QAEXHVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, W3DModelDrawInterface, "?apply@Rva0075C8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, W3DModelDrawInterface, "?eraseId@Rva00769D00Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot18, W3DModelDrawInterface, "?m@Gen_00760600@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot19, W3DModelDrawInterface, "?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot20, W3DModelDrawInterface, "?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, W3DModelDrawInterface, "?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, W3DModelDrawInterface, "?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot23, W3DModelDrawInterface, "?setSelectable@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot24, W3DModelDrawInterface, "?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot25, W3DModelDrawInterface, "?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, W3DModelDrawInterface, "?rva00762F40@W3DModelDraw@@UAE_N_N@Z" )
	BFME_TABLE_SLOT( tableSlot27, W3DModelDrawInterface, "?setPauseAnimation@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot28, W3DModelDrawInterface, "?method@BfmeRva64290@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot29, W3DModelDrawInterface, "?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z" )
	BFME_TABLE_SLOT( tableSlot30, W3DModelDrawInterface, "?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z" )
	BFME_TABLE_SLOT( tableSlot31, W3DModelDrawInterface, "?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z" )
	BFME_TABLE_SLOT( tableSlot32, W3DModelDrawInterface, "?method@Rva00767B30@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot33, W3DModelDrawInterface, "?method@Rva00767C70@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot34, W3DModelDrawInterface, "?method@Rva007638E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot35, W3DModelDrawInterface, "?method@Gen_007639E0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, W3DModelDrawInterface, "?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot37, W3DModelDrawInterface, "?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z" )
	BFME_TABLE_SLOT( tableSlot38, W3DModelDrawInterface, "?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z" )
	BFME_TABLE_SLOT( tableSlot39, W3DModelDrawInterface, "?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot40, W3DModelDrawInterface, "?advanceRecord@Rva0076BE90Cursor@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot41, W3DModelDrawInterface, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
};

// ??0W3DTruckDraw@@QAE@PAVThing@@PBVModuleData@@@Z
W3DTruckDraw::W3DTruckDraw( Thing *thing, const ModuleData *moduleData )
	: W3DScriptedModelDraw( thing, moduleData )
	, m_effectsInitialized( false )
	, m_wasAirborne( false )
	, m_isPowersliding( false )
	, m_dustEffect( 0 )
	, m_dirtEffect( 0 )
	, m_powerslideEffect( 0 )
	, m_unmodelled_2a4()
	, m_powerslideSound( TheEmptyString, 0 )
	, m_landingSound( TheEmptyString, 0 )
	, m_unmodelled_3e8( 0 )
{
}
