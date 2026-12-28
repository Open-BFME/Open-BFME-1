// cl: /DNDEBUG /MD /EHsc
// readable body of ??0TerrainLogic@@QAE@XZ: game/GameEngine/Source/GameLogic/Map/TerrainLogic.cpp
// Open-BFME5: TerrainLogic::TerrainLogic, retail 0x006BE070 (46 bytes).
//
// Local ABI-slice replica.  sizeof(TerrainLogic) is 0x1904 and the class has
// TWO vptrs (this+0 and this+4), both re-written by this constructor after the
// base constructor ??0TerrainLogicBase@@QAE@XZ returns; the base itself (body
// 0x001ADB80, entered through the incremental-link thunk 0x0004629F this body
// encodes) writes 0x01073744 at +0, calls SubsystemInterface's constructor at
// 0x009A1A30 with ecx = this+4, then re-writes both vptrs and zeroes +0x18
// through +0x28 -- so the base subobject reaches at least 0x2C and +0x0C is a
// BASE member this constructor assigns, not a member of TerrainLogic.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Gen_006be3f0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Gen_006be400@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva001ADD20Get@@YAHXZ")() throw(...);
extern "C" void __identifier("?addBridgeToLogic@TerrainLogic@@UAEXPAVBridgeInfo@@PAVDict@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?addLandmarkBridgeToLogic@TerrainLogic@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?alignOnTerrain@TerrainLogic@@UAE?AW4PathfindLayerEnum@@MABUCoord3D@@_NAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?bfmeForward_006BE210@@YG_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeGetYS@@YGMPAX0PAUBfmeVec3YS@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1059A@BfmeA1059@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1127@BfmeA1127@@QAEMHH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoUDB@@YGMHH@Z")() throw(...);
extern "C" void __identifier("?changeWaterHeightOverTime@TerrainLogic@@UAEXPBVWaterHandle@@MMM@Z")() throw(...);
extern "C" void __identifier("?deleteBridge@TerrainLogic@@UAEXPAVBridge@@@Z")() throw(...);
extern "C" void __identifier("?deleteBridges@TerrainLogic@@IAEXXZ")() throw(...);
extern "C" void __identifier("?fill@Rva006BE6A0@@QAEXPAURva006BE6A0Out@@@Z")() throw(...);
extern "C" void __identifier("?findBridgeAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?findBridgeLayerAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@W4PathfindLayerEnum@@_N@Z")() throw(...);
extern "C" void __identifier("?findClosestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z")() throw(...);
extern "C" void __identifier("?findFarthestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z")() throw(...);
extern "C" void __identifier("?getClosestWaypointOnPath@TerrainLogic@@UAEPAVWaypoint@@PBUCoord3D@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getExtent@W3DTerrainLogic@@UBEXPAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("?getExtentIncludingBorder@W3DTerrainLogic@@UBEXPAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("?getField@Rva001ADD30Owner@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getLayerHeight@W3DTerrainLogic@@UBEMMMW4PathfindLayerEnum@@PAUCoord3D@@_N@Z")() throw(...);
extern "C" void __identifier("?getMaximumPathfindExtent@W3DTerrainLogic@@UBEXPAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("?getTextureDamaged@TerrainRoadType@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?getTriggerAreaByName@TerrainLogic@@UAEPAVPolygonTrigger@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaterHandle@TerrainLogic@@UAEPBVWaterHandle@@MM@Z")() throw(...);
extern "C" void __identifier("?getWaterHandleByName@TerrainLogic@@UAEPBVWaterHandle@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaterHeight@TerrainLogic@@UAEMPBVWaterHandle@@@Z")() throw(...);
extern "C" void __identifier("?getWaypointByID@TerrainLogic@@UAEPAVWaypoint@@I@Z")() throw(...);
extern "C" void __identifier("?getWaypointByName@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaypointByPath@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?init@W3DTerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?isPurposeOfPath@TerrainLogic@@UAE_NPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?isUnderwater@TerrainLogic@@UAE_NMMPAM0@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?loadMapAbi@W3DTerrainLogic@@UAE_NVAsciiString@@PAVChunkInputStream@@_N2@Z")() throw(...);
extern "C" void __identifier("?method@Rva006BE420@@UAE_NMM@Z")() throw(...);
extern "C" void __identifier("?method@Rva006BE480@@QBEMXZ")() throw(...);
extern "C" void __identifier("?name@Rva006BE0B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?objectInteractsWithBridgeEnd@TerrainLogic@@UBE_NPAVObject@@H@Z")() throw(...);
extern "C" void __identifier("?objectInteractsWithBridgeLayer@TerrainLogic@@UBE_NPAVObject@@H_N@Z")() throw(...);
extern "C" void __identifier("?pickBridge@TerrainLogic@@UAE_NABVVector3@@0PAV2@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?query@Rva006BE410TerrainQueryForwarder@@QAE_NMM@Z")() throw(...);
extern "C" void __identifier("?reset@W3DTerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva006BE890@W3DTerrainLogic@@UBE_NPBUCoord2D@@@Z")() throw(...);
extern "C" void __identifier("?setWaterHeight@TerrainLogic@@UAEXPBVWaterHandle@@MM_N@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@TerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?updateBridgeDamageStates@TerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?xfer@TerrainLogic@@MAEXPAVXfer@@@Z")() throw(...);

class TerrainLogicBaseFirst { public: virtual ~TerrainLogicBaseFirst();
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
};
class TerrainLogicBaseSecond { public: virtual ~TerrainLogicBaseSecond();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
};

class TerrainLogicBase : public TerrainLogicBaseFirst, public TerrainLogicBaseSecond
{
public:
	TerrainLogicBase();
	virtual ~TerrainLogicBase();

protected:
	char	_bfme_pad_08[4];		// this+0x08
	int	m_slot0c;				// this+0x0c
	char	_bfme_pad_10[0x18ec];// this+0x10 .. 0x18fb
	int	m_slot18fc;				// this+0x18fc
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class TerrainLogic : public TerrainLogicBase
{
public:
	TerrainLogic();
	virtual ~TerrainLogic();

private:
	float	m_slot1900;			// this+0x1900
public:
	BFME_TABLE_SLOT( tableSlot01, TerrainLogicBaseSecond, "?init@W3DTerrainLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, TerrainLogicBaseSecond, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, TerrainLogicBaseSecond, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, TerrainLogicBaseSecond, "?reset@W3DTerrainLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, TerrainLogicBaseSecond, "?update@TerrainLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, TerrainLogicBaseSecond, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, TerrainLogicBaseSecond, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, TerrainLogicBaseSecond, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot01, TerrainLogicBaseFirst, "?deleteBridges@TerrainLogic@@IAEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, TerrainLogicBaseFirst, "?name@Rva006BE0B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, TerrainLogicBaseFirst, "?xfer@TerrainLogic@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, TerrainLogicBaseFirst, "?loadMapAbi@W3DTerrainLogic@@UAE_NVAsciiString@@PAVChunkInputStream@@_N2@Z" )
	BFME_TABLE_SLOT( table2Slot05, TerrainLogicBaseFirst, "?bfmeGo1059A@BfmeA1059@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot06, TerrainLogicBaseFirst, "?bfmeGetYS@@YGMPAX0PAUBfmeVec3YS@@@Z" )
	BFME_TABLE_SLOT( table2Slot07, TerrainLogicBaseFirst, "?getLayerHeight@W3DTerrainLogic@@UBEMMMW4PathfindLayerEnum@@PAUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( table2Slot08, TerrainLogicBaseFirst, "?fill@Rva006BE6A0@@QAEXPAURva006BE6A0Out@@@Z" )
	BFME_TABLE_SLOT( table2Slot09, TerrainLogicBaseFirst, "?getExtent@W3DTerrainLogic@@UBEXPAURegion3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot10, TerrainLogicBaseFirst, "?getExtentIncludingBorder@W3DTerrainLogic@@UBEXPAURegion3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot11, TerrainLogicBaseFirst, "?method@Rva006BE480@@QBEMXZ" )
	BFME_TABLE_SLOT( table2Slot12, TerrainLogicBaseFirst, "?getMaximumPathfindExtent@W3DTerrainLogic@@UBEXPAURegion3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot13, TerrainLogicBaseFirst, "?findClosestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z" )
	BFME_TABLE_SLOT( table2Slot14, TerrainLogicBaseFirst, "?findFarthestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z" )
	BFME_TABLE_SLOT( table2Slot15, TerrainLogicBaseFirst, "?bfmeForward_006BE210@@YG_NPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot16, TerrainLogicBaseFirst, "?bfmeGoUDB@@YGMHH@Z" )
	BFME_TABLE_SLOT( table2Slot17, TerrainLogicBaseFirst, "?getTextureDamaged@TerrainRoadType@@QAE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( table2Slot18, TerrainLogicBaseFirst, "?alignOnTerrain@TerrainLogic@@UAE?AW4PathfindLayerEnum@@MABUCoord3D@@_NAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot19, TerrainLogicBaseFirst, "?isUnderwater@TerrainLogic@@UAE_NMMPAM0@Z" )
	BFME_TABLE_SLOT( table2Slot20, TerrainLogicBaseFirst, "?Gen_006be3f0@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot21, TerrainLogicBaseFirst, "?Gen_006be400@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot22, TerrainLogicBaseFirst, "?query@Rva006BE410TerrainQueryForwarder@@QAE_NMM@Z" )
	BFME_TABLE_SLOT( table2Slot23, TerrainLogicBaseFirst, "?method@Rva006BE420@@UAE_NMM@Z" )
	BFME_TABLE_SLOT( table2Slot24, TerrainLogicBaseFirst, "?bfmeGo1127@BfmeA1127@@QAEMHH@Z" )
	BFME_TABLE_SLOT( table2Slot25, TerrainLogicBaseFirst, "?getWaterHandle@TerrainLogic@@UAEPBVWaterHandle@@MM@Z" )
	BFME_TABLE_SLOT( table2Slot26, TerrainLogicBaseFirst, "?getWaterHandleByName@TerrainLogic@@UAEPBVWaterHandle@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot27, TerrainLogicBaseFirst, "?getWaterHeight@TerrainLogic@@UAEMPBVWaterHandle@@@Z" )
	BFME_TABLE_SLOT( table2Slot28, TerrainLogicBaseFirst, "?setWaterHeight@TerrainLogic@@UAEXPBVWaterHandle@@MM_N@Z" )
	BFME_TABLE_SLOT( table2Slot29, TerrainLogicBaseFirst, "?changeWaterHeightOverTime@TerrainLogic@@UAEXPBVWaterHandle@@MMM@Z" )
	BFME_TABLE_SLOT( table2Slot30, TerrainLogicBaseFirst, "?Rva001ADD20Get@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot31, TerrainLogicBaseFirst, "?getWaypointByName@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot32, TerrainLogicBaseFirst, "?getWaypointByID@TerrainLogic@@UAEPAVWaypoint@@I@Z" )
	BFME_TABLE_SLOT( table2Slot33, TerrainLogicBaseFirst, "?getClosestWaypointOnPath@TerrainLogic@@UAEPAVWaypoint@@PBUCoord3D@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot34, TerrainLogicBaseFirst, "?getWaypointByPath@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot35, TerrainLogicBaseFirst, "?isPurposeOfPath@TerrainLogic@@UAE_NPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot36, TerrainLogicBaseFirst, "?getTriggerAreaByName@TerrainLogic@@UAEPAVPolygonTrigger@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot37, TerrainLogicBaseFirst, "?getField@Rva001ADD30Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot38, TerrainLogicBaseFirst, "?findBridgeAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot39, TerrainLogicBaseFirst, "?findBridgeLayerAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@W4PathfindLayerEnum@@_N@Z" )
	BFME_TABLE_SLOT( table2Slot40, TerrainLogicBaseFirst, "?objectInteractsWithBridgeLayer@TerrainLogic@@UBE_NPAVObject@@H_N@Z" )
	BFME_TABLE_SLOT( table2Slot41, TerrainLogicBaseFirst, "?objectInteractsWithBridgeEnd@TerrainLogic@@UBE_NPAVObject@@H@Z" )
	BFME_TABLE_SLOT( table2Slot42, TerrainLogicBaseFirst, "?pickBridge@TerrainLogic@@UAE_NABVVector3@@0PAV2@@Z" )
	BFME_TABLE_SLOT( table2Slot43, TerrainLogicBaseFirst, "?addBridgeToLogic@TerrainLogic@@UAEXPAVBridgeInfo@@PAVDict@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot44, TerrainLogicBaseFirst, "?addLandmarkBridgeToLogic@TerrainLogic@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot45, TerrainLogicBaseFirst, "?deleteBridge@TerrainLogic@@UAEXPAVBridge@@@Z" )
	BFME_TABLE_SLOT( table2Slot46, TerrainLogicBaseFirst, "?updateBridgeDamageStates@TerrainLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot47, TerrainLogicBaseFirst, "?rva006BE890@W3DTerrainLogic@@UBE_NPBUCoord2D@@@Z" )
};

// ??0TerrainLogic@@QAE@XZ
TerrainLogic::TerrainLogic() :
	m_slot1900(1.0f)
{
	m_slot18fc = 0;
	m_slot0c = 0;
}
