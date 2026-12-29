// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001ADD20Get@@YAHXZ")() throw(...);
extern "C" void __identifier("?addBridgeToLogic@TerrainLogic@@UAEXPAVBridgeInfo@@PAVDict@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?addLandmarkBridgeToLogic@TerrainLogic@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?alignOnTerrain@TerrainLogic@@UAE?AW4PathfindLayerEnum@@MABUCoord3D@@_NAAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1127@BfmeA1127@@QAEMHH@Z")() throw(...);
extern "C" void __identifier("?changeWaterHeightOverTime@TerrainLogic@@UAEXPBVWaterHandle@@MMM@Z")() throw(...);
extern "C" void __identifier("?deleteBridge@TerrainLogic@@UAEXPAVBridge@@@Z")() throw(...);
extern "C" void __identifier("?deleteBridges@TerrainLogic@@IAEXXZ")() throw(...);
extern "C" void __identifier("?findBridgeAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?findBridgeLayerAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@W4PathfindLayerEnum@@_N@Z")() throw(...);
extern "C" void __identifier("?findClosestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z")() throw(...);
extern "C" void __identifier("?findFarthestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z")() throw(...);
extern "C" void __identifier("?getClosestWaypointOnPath@TerrainLogic@@UAEPAVWaypoint@@PBUCoord3D@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getField@Rva001ADD30Owner@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getGroundHeight@TerrainLogic@@UBEMMMPAUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?getLayerHeight@TerrainLogic@@UBEMMMW4PathfindLayerEnum@@PAUCoord3D@@_N@Z")() throw(...);
extern "C" void __identifier("?getTextureDamaged@TerrainRoadType@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?getTriggerAreaByName@TerrainLogic@@UAEPAVPolygonTrigger@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaterHandle@TerrainLogic@@UAEPBVWaterHandle@@MM@Z")() throw(...);
extern "C" void __identifier("?getWaterHandleByName@TerrainLogic@@UAEPBVWaterHandle@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaterHeight@TerrainLogic@@UAEMPBVWaterHandle@@@Z")() throw(...);
extern "C" void __identifier("?getWaypointByID@TerrainLogic@@UAEPAVWaypoint@@I@Z")() throw(...);
extern "C" void __identifier("?getWaypointByName@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getWaypointByPath@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?isPurposeOfPath@TerrainLogic@@UAE_NPAVWaypoint@@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?isUnderwater@TerrainLogic@@UAE_NMMPAM0@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?loadMapAbi@TerrainLogic@@QAE_NVAsciiString@@PAVChunkInputStream@@_N2@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001a2bd0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001ADD40Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?newMap@TerrainLogic@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?objectInteractsWithBridgeEnd@TerrainLogic@@UBE_NPAVObject@@H@Z")() throw(...);
extern "C" void __identifier("?objectInteractsWithBridgeLayer@TerrainLogic@@UBE_NPAVObject@@H_N@Z")() throw(...);
extern "C" void __identifier("?pickBridge@TerrainLogic@@UAE_NABVVector3@@0PAV2@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reject@Rva1A2DE0FalseWithTwoArgumentsThunk@@QAE_NHH@Z")() throw(...);
extern "C" void __identifier("?reject@Rva1A2DF0FalseWithTwoArgumentsThunk@@QAE_NHH@Z")() throw(...);
extern "C" void __identifier("?reject@Rva1ADD00FalseWithTwoArgumentsThunk@@QAE_NHH@Z")() throw(...);
extern "C" void __identifier("?reject@Rva1ADD10FalseWithTwoArgumentsThunk@@QAE_NHH@Z")() throw(...);
extern "C" void __identifier("?reset@TerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?setWaterHeight@TerrainLogic@@UAEXPBVWaterHandle@@MM_N@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@TerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?updateBridgeDamageStates@TerrainLogic@@UAEXXZ")() throw(...);
extern "C" void __identifier("?xferTerrainState@TerrainLogic@@IAEXPAVXfer@@@Z")() throw(...);

extern "C" void __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ")() throw(...);
// Open-BFME5: TerrainLogicBase::TerrainLogicBase, retail 0x001ADB80.
// The layout and member initialization are corroborated by TerrainLogic::reset
// and the matched derived TerrainLogic constructor at 0x006BE070.

// The matched destructor body; the implicit destructor below is one jump to it.
// The int constructor only keeps this view from emitting the real default one.
class __declspec( novtable ) Snapshot { public: explicit Snapshot( int ) {} public: virtual ~Snapshot(); };

class TerrainLogicBaseFirst : public ::Snapshot
{
public:
	TerrainLogicBaseFirst() : ::Snapshot( 0 ) {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct TerrainWaterSlot
{
	void *m_water;
	float m_level;
	float m_minX;
	float m_minY;
	float m_angle;
};

class TerrainVectorStorage
{
public:
	TerrainVectorStorage() : m_begin(0), m_end(0), m_storageEnd(0) {}
	~TerrainVectorStorage();

private:
	void *m_begin;
	void *m_end;
	void *m_storageEnd;
};

struct TerrainListNode
{
	TerrainListNode *m_next;
	TerrainListNode *m_previous;
	int m_value;
};

class TerrainList
{
public:
	TerrainList()
	{
		m_head = 0;
		TerrainListNode *node =
			(TerrainListNode *)_STL::__node_alloc<true, 0>::allocate(sizeof(TerrainListNode));
		node->m_next = node;
		node->m_previous = node;
		m_head = node;
	}
	__forceinline ~TerrainList() { union { void (*raw)(); void (TerrainList::*call)(); } u; u.raw = __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ"); (this->*u.call)(); }

private:
	TerrainListNode *m_head;
};

struct TerrainTreeNode
{
	unsigned char m_colour;
	TerrainTreeNode *m_parent;
	TerrainTreeNode *m_left;
	TerrainTreeNode *m_right;
	char m_payload[8];
};

class TerrainTree
{
public:
	TerrainTree()
	{
		m_header = 0;
		m_header = (TerrainTreeNode *)_STL::__node_alloc<true, 0>::allocate(sizeof(TerrainTreeNode));
		m_count = 0;
		m_header->m_colour = 0;
		m_header->m_parent = 0;
		m_header->m_left = m_header;
		m_header->m_right = m_header;
		m_unknown0c = 0;
		m_unknown10 = 0;
		m_unknown14 = 0;
	}
	~TerrainTree();

private:
	TerrainTreeNode *m_header;
	int m_count;
	int m_compare;
	int m_unknown0c;
	int m_unknown10;
	int m_unknown14;
};

class TerrainLogicBase : public TerrainLogicBaseFirst, public SubsystemInterface
{
public:
	TerrainLogicBase();
	virtual ~TerrainLogicBase();

private:
	int m_unknown08;
	void *m_waypointListHead;
	void *m_bridgeListHead;
	void *m_mapData;
	TerrainVectorStorage m_firstVector;
	TerrainVectorStorage m_secondVector;
	int m_numWaterToUpdate;
	int m_activeBoundary;
	bool m_waterGridEnabled;
	char m_pad39[3];
	int m_field3c;
	int m_field40;
	bool m_bridgeDamageStatesChanged;
	char m_pad45[3];
	TerrainList m_list;
	TerrainWaterSlot m_water[64];
	int m_waterCount;
	TerrainTree m_tree;
	int m_boundary[0x4e2];
	int m_field18f0;
	bool m_field18f4;
	char m_pad18f5[3];
	int m_field18f8;
	int m_field18fc;
public:
	BFME_TABLE_SLOT( tableSlot01, TerrainLogicBaseFirst, "?deleteBridges@TerrainLogic@@IAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, TerrainLogicBaseFirst, "?name@Rva001ADD40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, TerrainLogicBaseFirst, "?xferTerrainState@TerrainLogic@@IAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, TerrainLogicBaseFirst, "?loadMapAbi@TerrainLogic@@QAE_NVAsciiString@@PAVChunkInputStream@@_N2@Z" )
	BFME_TABLE_SLOT( tableSlot05, TerrainLogicBaseFirst, "?newMap@TerrainLogic@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot06, TerrainLogicBaseFirst, "?getGroundHeight@TerrainLogic@@UBEMMMPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot07, TerrainLogicBaseFirst, "?getLayerHeight@TerrainLogic@@UBEMMMW4PathfindLayerEnum@@PAUCoord3D@@_N@Z" )
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	BFME_TABLE_SLOT( tableSlot13, TerrainLogicBaseFirst, "?findClosestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z" )
	BFME_TABLE_SLOT( tableSlot14, TerrainLogicBaseFirst, "?findFarthestEdgePoint@TerrainLogic@@UBE?AUCoord3D@@PBU2@@Z" )
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	BFME_TABLE_SLOT( tableSlot17, TerrainLogicBaseFirst, "?getTextureDamaged@TerrainRoadType@@QAE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( tableSlot18, TerrainLogicBaseFirst, "?alignOnTerrain@TerrainLogic@@UAE?AW4PathfindLayerEnum@@MABUCoord3D@@_NAAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot19, TerrainLogicBaseFirst, "?isUnderwater@TerrainLogic@@UAE_NMMPAM0@Z" )
	BFME_TABLE_SLOT( tableSlot20, TerrainLogicBaseFirst, "?reject@Rva1A2DE0FalseWithTwoArgumentsThunk@@QAE_NHH@Z" )
	BFME_TABLE_SLOT( tableSlot21, TerrainLogicBaseFirst, "?reject@Rva1A2DF0FalseWithTwoArgumentsThunk@@QAE_NHH@Z" )
	BFME_TABLE_SLOT( tableSlot22, TerrainLogicBaseFirst, "?reject@Rva1ADD00FalseWithTwoArgumentsThunk@@QAE_NHH@Z" )
	BFME_TABLE_SLOT( tableSlot23, TerrainLogicBaseFirst, "?reject@Rva1ADD10FalseWithTwoArgumentsThunk@@QAE_NHH@Z" )
	BFME_TABLE_SLOT( tableSlot24, TerrainLogicBaseFirst, "?bfmeGo1127@BfmeA1127@@QAEMHH@Z" )
	BFME_TABLE_SLOT( tableSlot25, TerrainLogicBaseFirst, "?getWaterHandle@TerrainLogic@@UAEPBVWaterHandle@@MM@Z" )
	BFME_TABLE_SLOT( tableSlot26, TerrainLogicBaseFirst, "?getWaterHandleByName@TerrainLogic@@UAEPBVWaterHandle@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, TerrainLogicBaseFirst, "?getWaterHeight@TerrainLogic@@UAEMPBVWaterHandle@@@Z" )
	BFME_TABLE_SLOT( tableSlot28, TerrainLogicBaseFirst, "?setWaterHeight@TerrainLogic@@UAEXPBVWaterHandle@@MM_N@Z" )
	BFME_TABLE_SLOT( tableSlot29, TerrainLogicBaseFirst, "?changeWaterHeightOverTime@TerrainLogic@@UAEXPBVWaterHandle@@MMM@Z" )
	BFME_TABLE_SLOT( tableSlot30, TerrainLogicBaseFirst, "?Rva001ADD20Get@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot31, TerrainLogicBaseFirst, "?getWaypointByName@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot32, TerrainLogicBaseFirst, "?getWaypointByID@TerrainLogic@@UAEPAVWaypoint@@I@Z" )
	BFME_TABLE_SLOT( tableSlot33, TerrainLogicBaseFirst, "?getClosestWaypointOnPath@TerrainLogic@@UAEPAVWaypoint@@PBUCoord3D@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot34, TerrainLogicBaseFirst, "?getWaypointByPath@TerrainLogic@@UAEPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot35, TerrainLogicBaseFirst, "?isPurposeOfPath@TerrainLogic@@UAE_NPAVWaypoint@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot36, TerrainLogicBaseFirst, "?getTriggerAreaByName@TerrainLogic@@UAEPAVPolygonTrigger@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot37, TerrainLogicBaseFirst, "?getField@Rva001ADD30Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot38, TerrainLogicBaseFirst, "?findBridgeAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot39, TerrainLogicBaseFirst, "?findBridgeLayerAt@TerrainLogic@@UBEPAVBridge@@PBUCoord3D@@W4PathfindLayerEnum@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot40, TerrainLogicBaseFirst, "?objectInteractsWithBridgeLayer@TerrainLogic@@UBE_NPAVObject@@H_N@Z" )
	BFME_TABLE_SLOT( tableSlot41, TerrainLogicBaseFirst, "?objectInteractsWithBridgeEnd@TerrainLogic@@UBE_NPAVObject@@H@Z" )
	BFME_TABLE_SLOT( tableSlot42, TerrainLogicBaseFirst, "?pickBridge@TerrainLogic@@UAE_NABVVector3@@0PAV2@@Z" )
	BFME_TABLE_SLOT( tableSlot43, TerrainLogicBaseFirst, "?addBridgeToLogic@TerrainLogic@@UAEXPAVBridgeInfo@@PAVDict@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot44, TerrainLogicBaseFirst, "?addLandmarkBridgeToLogic@TerrainLogic@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot45, TerrainLogicBaseFirst, "?deleteBridge@TerrainLogic@@UAEXPAVBridge@@@Z" )
	BFME_TABLE_SLOT( tableSlot46, TerrainLogicBaseFirst, "?updateBridgeDamageStates@TerrainLogic@@UAEXXZ" )
	virtual void tableSlot47() = 0;
	BFME_TABLE_SLOT( table2Slot01, SubsystemInterface, "?m@Gen_001a2bd0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?reset@TerrainLogic@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?update@TerrainLogic@@UAEXXZ" )
};

TerrainLogicBase::TerrainLogicBase() :
	m_firstVector(),
	m_secondVector(),
	m_field3c(1),
	m_field40(0)
{
	m_field18f4 = false;
	m_numWaterToUpdate = 0;
	m_bridgeDamageStatesChanged = false;

	for (int j = 0; j != 64; ++j)
	{
		m_water[j].m_water = 0;
		m_water[j].m_level = 0.0f;
		m_water[j].m_minX = 0.0f;
		m_water[j].m_minY = 0.0f;
		m_water[j].m_angle = 0.0f;
	}

	m_waterCount = 0;
	m_activeBoundary = 0;
	m_waypointListHead = 0;
	m_waterGridEnabled = false;
	m_bridgeListHead = 0;
	m_mapData = 0;

	for (int k = 0; k != 0x4e2; ++k)
		m_boundary[k] = -1;

	m_field18f0 = 0;
	m_field18f8 = 0;
}
