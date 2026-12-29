// cl: /DNDEBUG /MD /EHsc
// readable body of ??0W3DSupplyDraw@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DSupplyDraw.cpp
// readable body of ??0W3DSupplyDrawModuleData@@QAE@XZ: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DSupplyDraw.cpp
// Field names come from retail's own INI field table joined to upstream's
// parse table on the key: retail supplies every offset, upstream only the
// word. The offsets were derived from this class's declaration sequence and
// type sizes, never read out of the old placeholder names.

// The two constructors W3DSupplyDraw.cpp defines: the draw module itself
// (retail 0x0077DB70) and its module data (0x0077DD50). Both are pure layout
// evidence -- a base call, a vftable pointer and the fields the retail body
// writes -- so the two classes belong in one TU rather than two, where nothing
// checked that they agreed about the same header.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )() throw( ... );
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007500B0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750170GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva007501B0Ret4@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva007501C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00758D80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0077DBD0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?advanceRecord@Rva0076BE90Cursor@@QAEXXZ")() throw(...);
extern "C" void __identifier("?allocateShadows@W3DModelDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva0075BF30Forwarder@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?apply@Rva0075C8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeApplyEW@BfmeOwnerEW@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAskHS@BfmeThingHS@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeCondition4Callback@DrawModule@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeCountNM@BfmeOwnerNM@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?bfmeFetchVSM@BfmeIterVSM@@QAEDHPAUBfmeEntVSM@@@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00751D50@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_0075BE40@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1028B@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1028D@BfmeD1028@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1058E@BfmeE1058@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo928C@BfmeThing928C@@QAEXPAUBfmeArg928C@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDBD@BfmeThingDBD@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGoSQA@BfmeThingSQA@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoTND@BfmeThingTND@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoVGF@BfmeThingVGF@@QAEXPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeGoVGG@BfmeThingVGF@@QAEXPBDH@Z")() throw(...);
extern "C" void __identifier("?bfmeHeightZC@BfmeHostZC@@QAEMXZ")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?bfmePrevAAJ@BfmeViewAAJ@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_0077DCF0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSendZF@BfmeOwnerZF@@QAEXPAX00@Z")() throw(...);
extern "C" void __identifier("?bfmeSet@Gen_0075BFB0@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeSetOn@Gen_0075B930@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?bfmeSetPair@Gen_0075BDB0@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?bfmeSetXP@BfmeOwnerXP@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?body@Rva0075C890Body@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?callTwo@Rva00750010@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z")() throw(...);
extern "C" void __identifier("?describe@AnimationInfo0076EBE0@@QAEXHPAVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?dispatch@Rva0075C7B0VirtualSlot25DispatchThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?eraseId@Rva00769D00Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769B60Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?forwardString@Rva00769C30Interface@@QAE_NPAURva00766AA0Buffer@@PAPAX1@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva0075B900ByteField@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva0075BD90@@QAEPAURva0075BD90Sub@@XZ")() throw(...);
extern "C" void __identifier("?getBlend@Rva0076EDA0Holder@@QAEXHPAURva0076EDA0Output@@0@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@W3DSupplyDraw@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z")() throw(...);
extern "C" void __identifier("?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?go@Rva0076EFE0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?handleWeaponFireFX@W3DScriptedModelDraw@@QAE_NW4WeaponSlotType@@HPBVFXList@@MPBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?hasText@Rva007609B0@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751DC0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0075BE00@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0075C040@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001139d0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00751db0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00760600@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00764700@@QAEXPAUBfmeParamD64700@@@Z")() throw(...);
extern "C" void __identifier("?method@BfmeRva64290@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Gen_007639E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva0075BF20@@UAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva007638E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva00767B30@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva00767C70@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?method@Rva0077B3F0@@QAEXPBVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0074FF70Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva0077DBC0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?noop@Rva0074FFD0Object@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?noop@Rva00750080Owner@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reactToTransformChange@W3DModelDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z")() throw(...);
extern "C" void __identifier("?reset@Rva0075B910Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FF80@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FFB0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFC0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFE0@DrawModule@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?rva0074FFF0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750000@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750020@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750030@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva00750040@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00750050@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750060@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750070@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750090@DrawModule@@UAEXIII@Z")() throw(...);
extern "C" void __identifier("?rva007500A0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007500C0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007500D0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva00750160@DrawModule@@UAEPAXXZ")() throw(...);
extern "C" void __identifier("?rva00750180@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750190@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501A0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007501D0@DrawModule@@QAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501E0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007501F0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750200@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750210@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva0075BE60@Rva0075BE60@@UAEXIH@Z")() throw(...);
extern "C" void __identifier("?rva0075CC80@Rva0075CC80Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00762F40@W3DModelDraw@@UAE_N_N@Z")() throw(...);
extern "C" void __identifier("?rva007633A0@W3DModelDraw@@UAEXPAURva007633A0Input@@@Z")() throw(...);
extern "C" void __identifier("?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?rva0076B6E0@Rva0076B6E0View@@QAEXPBVRadiusDecalTemplate@@@Z")() throw(...);
extern "C" void __identifier("?rva0076B980@Rva0076B980ScriptedModelDraw@@QAEXABV?$BitFlags@$0BDA@@@_NH@Z")() throw(...);
extern "C" void __identifier("?rva0076EB10@Rva0076EB50@@QAEHXZ")() throw(...);
extern "C" void __identifier("?rva00777D10@Rva00777B50Owner@@UAEXVAsciiString@@_NH@Z")() throw(...);
extern "C" void __identifier("?rva00778590@W3DModelDraw@@UAE_NPBUModelConditionInfo@@_N0@Z")() throw(...);
extern "C" void __identifier("?rva0077AB30@W3DModelDraw@@QAEXXZ")() throw(...);
extern "C" void __identifier("?set@Rva00751D80ByteSlot@@QAEXE@Z")() throw(...);
extern "C" void __identifier("?set@Rva00751DD0ByteSlot@@QAEXE@Z")() throw(...);
extern "C" void __identifier("?setAnimationLoopDuration@W3DModelDraw@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?setFullyObscuredByShroud@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setHeld@Gen0075C1C0@@QAEXPAVRva0091FC90Reference@@@Z")() throw(...);
extern "C" void __identifier("?setHidden@DrawModule@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setHidden@W3DModelDraw@@QAEXE@Z")() throw(...);
extern "C" void __identifier("?setPauseAnimation@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setSelectable@W3DModelDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z")() throw(...);
extern "C" void __identifier("?setTerrainDecalOpacity@W3DModelDraw@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?setup@Rva00764220@@QAEXHVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?update@Rva007647D0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@Rva0076BF20AnimationUpdate@@QAEXXZ")() throw(...);
extern "C" void __identifier("?update@SubObjectVisibility00775C70@@QAEXABVAsciiString@@_N1MM@Z")() throw(...);
extern "C" void __identifier("?updateDrawModuleSupplyStatus@W3DSupplyDraw@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00751D90@@QBEPAXXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/DrawModule.h
extern "C" void __identifier("??_GW3DSupplyDraw@@MAEPAXI@Z")() throw(...);
class DrawModule
{
public:
	virtual void drawModuleAnchor();

private:
	unsigned char m_data[8];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, DrawModule, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, DrawModule, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, DrawModule, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	virtual void table2Slot04() = 0;
	BFME_TABLE_SLOT( table2Slot05, DrawModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot06, DrawModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot07, DrawModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, DrawModule, "?b_00113b70@@YAXXZ" )
	virtual void table2Slot09() = 0;
	virtual void table2Slot10() = 0;
	virtual void table2Slot11() = 0;
	virtual void table2Slot12() = 0;
	BFME_TABLE_SLOT( table2Slot13, DrawModule, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot14, DrawModule, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( table2Slot15, DrawModule, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot16, DrawModule, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot17, DrawModule, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot18, DrawModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( table2Slot19, DrawModule, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot20, DrawModule, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot21, DrawModule, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot22, DrawModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot23, DrawModule, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot24, DrawModule, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( table2Slot25, DrawModule, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot26, DrawModule, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot27, DrawModule, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot28, DrawModule, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot29, DrawModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot30, DrawModule, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( table2Slot31, DrawModule, "?rva007500A0@DrawModule@@UAEXXZ" )
	virtual void table2Slot32() = 0;
	BFME_TABLE_SLOT( table2Slot33, DrawModule, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot34, DrawModule, "?rva007500C0@DrawModule@@UBE_NXZ" )
	virtual void table2Slot35() = 0;
	virtual void table2Slot36() = 0;
	BFME_TABLE_SLOT( table2Slot37, DrawModule, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( table2Slot38, DrawModule, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot39, DrawModule, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot40, DrawModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot41, DrawModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot42, DrawModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot43, DrawModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot44, DrawModule, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot45, DrawModule, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot46, DrawModule, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( table2Slot47, DrawModule, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( table2Slot48, DrawModule, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot49, DrawModule, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( table2Slot50, DrawModule, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( table2Slot51, DrawModule, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( table2Slot52, DrawModule, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot53, DrawModule, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( table2Slot54, DrawModule, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot55, DrawModule, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot56, DrawModule, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( table2Slot57, DrawModule, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( table2Slot58, DrawModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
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
	W3DScriptedModelDraw( Thing *thing, const ModuleData *moduleData );

private:
	// The two vftable pointers reach +0x10; W3DSupplyDraw's own first member is
	// at +0x27C, so this is what sits between. Only its size is claimed.
	unsigned char m_unmodelled_10[ 0x27C - 0x10 ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DSupplyDraw.h
class W3DSupplyDraw : public W3DScriptedModelDraw
{
public:
	BFME_TABLE_SLOT( drawModuleAnchor, DrawModule, "??_GW3DSupplyDraw@@MAEPAXI@Z" )
	W3DSupplyDraw( Thing *thing, const ModuleData *moduleData );

private:
	int m_unmodelled_27C;			// +0x27C, set to -1
	int m_unmodelled_280;			// +0x280, zeroed
public:
	BFME_TABLE_SLOT( w3dModelDrawInterfaceAnchor, W3DModelDrawInterface, "?clientOnly_getRenderObjInfo@W3DModelDraw@@UBE_NPAUCoord3D@@PAMPAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot01, W3DModelDrawInterface, "?clientOnly_getRenderObjBoundBox@W3DModelDraw@@UBE_NPAVOBBoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, W3DModelDrawInterface, "?clientOnly_getRenderObjBoneTransform@W3DModelDraw@@UBE_NABVAsciiString@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, W3DModelDrawInterface, "?getPristineBonePositionsForConditionState@W3DModelDraw@@UBEHABV?$BitFlags@$0HF@@@PBDHPAUCoord3D@@PAVMatrix3D@@HPAH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DModelDrawInterface, "?getCurrentBonePositions@W3DModelDraw@@UBEHPBDHPAUCoord3D@@PAVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, W3DModelDrawInterface, "?getCurrentWorldspaceClientBonePositions@W3DModelDraw@@UBE_NPBDAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, W3DModelDrawInterface, "?getProjectileLaunchOffset@Rva00775470ModelDraw@@UBE_NABV?$BitFlags@$0HF@@@W4WeaponSlotType@@HPAVMatrix3D@@W4WhichTurretType@@PAUCoord3D@@4@Z" )
	BFME_TABLE_SLOT( tableSlot07, W3DModelDrawInterface, "?body@Rva0075C890Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot08, W3DModelDrawInterface, "?updateDrawModuleSupplyStatus@W3DSupplyDraw@@UAEXHH@Z" )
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
	BFME_TABLE_SLOT( table2Slot01, DrawModule, "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, DrawModule, "?name@Rva0077DBC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, DrawModule, "?bfmeSeed@Gen_0077DCF0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, DrawModule, "?getClassMemoryPool@W3DSupplyDraw@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( table2Slot06, DrawModule, "?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot07, DrawModule, "?go@Rva0076EFE0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot09, DrawModule, "?method@Rva0077B3F0@@QAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot10, DrawModule, "?bfmeSetOn@Gen_0075B930@@QAEX_N@Z" )
	BFME_TABLE_SLOT( table2Slot11, DrawModule, "?reset@Rva0075B910Object@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot12, DrawModule, "?allocateShadows@W3DModelDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot13, DrawModule, "?update@Rva007647D0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot14, DrawModule, "?setHidden@W3DModelDraw@@QAEXE@Z" )
	BFME_TABLE_SLOT( table2Slot15, DrawModule, "?get@Rva0075B900ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( table2Slot16, DrawModule, "?rva007633A0@W3DModelDraw@@UAEXPAURva007633A0Input@@@Z" )
	BFME_TABLE_SLOT( table2Slot17, DrawModule, "?setTerrainDecal@W3DModelDraw@@UAEXW4TerrainDecalType@@@Z" )
	BFME_TABLE_SLOT( table2Slot18, DrawModule, "?bfmeSetPair@Gen_0075BDB0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( table2Slot19, DrawModule, "?setTerrainDecalOpacity@W3DModelDraw@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot20, DrawModule, "?rva0076B6E0@Rva0076B6E0View@@QAEXPBVRadiusDecalTemplate@@@Z" )
	BFME_TABLE_SLOT( table2Slot21, DrawModule, "?invoke@Rva0075BE00@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot22, DrawModule, "?bfmeGoSQA@BfmeThingSQA@@QAEXHH@Z" )
	BFME_TABLE_SLOT( table2Slot23, DrawModule, "?bfmeForward@Gen_0075BE40@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot24, DrawModule, "?rva0075BE60@Rva0075BE60@@UAEXIH@Z" )
	BFME_TABLE_SLOT( table2Slot25, DrawModule, "?method@Rva0075BF20@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot26, DrawModule, "?apply@Rva0075BF30Forwarder@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot27, DrawModule, "?bfmeGoDBD@BfmeThingDBD@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot28, DrawModule, "?bfmeSet@Gen_0075BFB0@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot29, DrawModule, "?bfmeGo928C@BfmeThing928C@@QAEXPAUBfmeArg928C@@@Z" )
	BFME_TABLE_SLOT( table2Slot30, DrawModule, "?bfmeSendZF@BfmeOwnerZF@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( table2Slot31, DrawModule, "?invoke@Rva0075C040@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot32, DrawModule, "?setFullyObscuredByShroud@W3DModelDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( table2Slot33, DrawModule, "?rva0077AB30@W3DModelDraw@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot34, DrawModule, "?bfmeAskHS@BfmeThingHS@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot35, DrawModule, "?reactToTransformChange@W3DModelDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( table2Slot36, DrawModule, "?Rva0077DBD0NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot38, DrawModule, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot39, DrawModule, "?value@Rva00751D90@@QBEPAXXZ" )
	BFME_TABLE_SLOT( table2Slot46, DrawModule, "?m@Gen_00751db0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot47, DrawModule, "?bfmeHeightZC@BfmeHostZC@@QAEMXZ" )
	BFME_TABLE_SLOT( table2Slot48, DrawModule, "?bfmeGoVGF@BfmeThingVGF@@QAEXPBD@Z" )
	BFME_TABLE_SLOT( table2Slot49, DrawModule, "?bfmeGoVGG@BfmeThingVGF@@QAEXPBDH@Z" )
	BFME_TABLE_SLOT( table2Slot50, DrawModule, "?hasText@Rva007609B0@@QBE_NXZ" )
	BFME_TABLE_SLOT( table2Slot51, DrawModule, "?setHeld@Gen0075C1C0@@QAEXPAVRva0091FC90Reference@@@Z" )
	BFME_TABLE_SLOT( table2Slot52, DrawModule, "?bfmeApplyEW@BfmeOwnerEW@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot53, DrawModule, "?rva00767FB0@W3DModelDraw@@UAEXPAVAsciiString@@H@Z" )
	BFME_TABLE_SLOT( table2Slot54, DrawModule, "?bfmeGoTND@BfmeThingTND@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot55, DrawModule, "?set@Rva00751DD0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( table2Slot56, DrawModule, "?set@Rva00751D80ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( table2Slot57, DrawModule, "?bfmeForward@Gen_00751D50@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot58, DrawModule, "?update@Rva0076BF20AnimationUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot59, DrawModule, "?rva0075CC80@Rva0075CC80Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot60, DrawModule, "?invoke@Rva00751DC0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot61, DrawModule, "?rva00778590@W3DModelDraw@@UAE_NPBUModelConditionInfo@@_N0@Z" )
	BFME_TABLE_SLOT( table2Slot62, DrawModule, "?Rva00758D80@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot63, DrawModule, "?bfmeGo1028B@@YGXH@Z" )
};

class W3DScriptedModelDrawModuleData
{
public:
	W3DScriptedModelDrawModuleData();

	virtual void moduleDataAnchor() = 0;

private:
	unsigned char m_unmodelled_04[ 0x15C - 4 ];
public:
	BFME_TABLE_BASE
	virtual void table3Slot01() = 0;
	virtual void table3Slot02() = 0;
	virtual void table3Slot03() = 0;
	virtual void table3Slot04() = 0;
	virtual void table3Slot05() = 0;
	virtual void table3Slot06() = 0;
	virtual void table3Slot07() = 0;
	virtual void table3Slot08() = 0;
	virtual void table3Slot09() = 0;
	virtual void table3Slot10() = 0;
	virtual void table3Slot11() = 0;
	virtual void table3Slot12() = 0;
	virtual void table3Slot13() = 0;
	virtual void table3Slot14() = 0;
	virtual void table3Slot15() = 0;
	virtual void table3Slot16() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DSupplyDraw.h
class W3DSupplyDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:
	W3DSupplyDrawModuleData();

private:
	int m_supplyBonePrefix;					// +0x15C
public:
	BFME_TABLE_SLOT( table3Slot01, W3DScriptedModelDrawModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( table3Slot02, W3DScriptedModelDrawModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( table3Slot03, W3DScriptedModelDrawModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( table3Slot04, W3DScriptedModelDrawModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( table3Slot05, W3DScriptedModelDrawModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( table3Slot06, W3DScriptedModelDrawModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( table3Slot07, W3DScriptedModelDrawModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( table3Slot08, W3DScriptedModelDrawModuleData, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( table3Slot09, W3DScriptedModelDrawModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( table3Slot10, W3DScriptedModelDrawModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( table3Slot11, W3DScriptedModelDrawModuleData, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( table3Slot12, W3DScriptedModelDrawModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( table3Slot13, W3DScriptedModelDrawModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( table3Slot14, W3DScriptedModelDrawModuleData, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( table3Slot15, W3DScriptedModelDrawModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( table3Slot16, W3DScriptedModelDrawModuleData, "?get@Rva006BFE90@@QBEEXZ" )
};

// ??0W3DSupplyDraw@@QAE@PAVThing@@PBVModuleData@@@Z
//
// The base is W3DScriptedModelDraw - the call goes to 0x00773360, the 1185-byte
// constructor that still has no source. Two vftable pointers rather than one:
// the model-draw side adds an interface whose pointer lands at +0x0C, right
// after the draw base's own pointer and its eight bytes of state.
W3DSupplyDraw::W3DSupplyDraw( Thing *thing, const ModuleData *moduleData )
	: W3DScriptedModelDraw( thing, moduleData ), m_unmodelled_27C( -1 ), m_unmodelled_280( 0 )
{
}

// ??0W3DSupplyDrawModuleData@@QAE@XZ
//
// The base's constructor, this class's own vftable pointer, and one field at
// +0x15C zeroed - which is what fixes the base's size.
W3DSupplyDrawModuleData::W3DSupplyDrawModuleData()
	: m_supplyBonePrefix( 0 )
{
}
