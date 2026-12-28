// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// BFME's W3DTerrainVisual is a 0x20-byte multiple-inheritance object.  The
// generated queue pointed at 0x0073104B, five bytes before this destructor's
// EH prologue.  The callable body starts at 0x00731050 and ends at ret at
// +0xFC; the following bytes are INT3 padding.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00730FE0@@YAXXZ")() throw(...);
extern "C" void __identifier("?addFactionBib@W3DTerrainVisual@@UAEXPAVObject@@_NM@Z")() throw(...);
extern "C" void __identifier("?addFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@_NM@Z")() throw(...);
extern "C" void __identifier("?addProp@W3DTerrainVisual@@UAEXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
extern "C" void __identifier("?addWaterVelocity@W3DTerrainVisual@@UAEXMMMM@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730E00@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730E60@@QAEHPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730EB0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730ED0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730EF0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730F10@@QAE_NPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730F50@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeFwdUB@BfmeOwnUB@@QAEXPAXVBfmeVecUB@@0000000@Z")() throw(...);
extern "C" void __identifier("?bfmeFwdUC@W3DTerrainVisual@@QAEXPAXVCoord3D@@0000000@Z")() throw(...);
extern "C" void __identifier("?bfmeGoELGb@BfmeThingELGb@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGoQE@BfmeThingQE@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSetBK@BfmeForwarderBK@@QAEXABVAsciiStringBK@@H0@Z")() throw(...);
extern "C" void __identifier("?call@Gen_007309b0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?call@Gen_00730f30@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?changeWaterHeight@W3DTerrainVisual@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?enableWaterGrid@W3DTerrainVisual@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?forward@Gen_00730e20@@QAEXURva006CB1E0Value@@M@Z")() throw(...);
extern "C" void __identifier("?forward@Rva00730D30Owner@@QAEXPBUCoord3D@@MPAX@Z")() throw(...);
extern "C" void __identifier("?forward@Rva00730D50Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z")() throw(...);
extern "C" void __identifier("?forward@Rva00730D70Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z")() throw(...);
extern "C" void __identifier("?getTerrainColorAt@W3DTerrainVisual@@UAEXMMPAURGBColor@@@Z")() throw(...);
extern "C" void __identifier("?getTerrainTile@W3DTerrainVisual@@UAEPAVTerrainType@@MM@Z")() throw(...);
extern "C" void __identifier("?getWaterGridHeight@W3DTerrainVisual@@UAE_NMMPAM@Z")() throw(...);
extern "C" void __identifier("?getWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAM11@Z")() throw(...);
extern "C" void __identifier("?getWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?go@Rva00730C70@@QAEXXZ")() throw(...);
extern "C" void __identifier("?intersectTerrain@W3DTerrainVisual@@UAE_NPAUCoord3D@@00@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?loadRva00731190@W3DTerrainVisual@@UAE_NVAsciiString@@PAVChunkInputStream@@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?removeAllBibs@W3DTerrainVisual@@UAEXXZ")() throw(...);
extern "C" void __identifier("?removeFactionBib@W3DTerrainVisual@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?removeFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@@Z")() throw(...);
extern "C" void __identifier("?reset@W3DTerrainVisual@@UAEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva00730CF0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva00730D10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?setRawMapHeight@W3DTerrainVisual@@UAEXPBUICoord2D@@H@Z")() throw(...);
extern "C" void __identifier("?setWaterAttenuationFactors@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z")() throw(...);
extern "C" void __identifier("?setWaterGridHeightClamps@W3DTerrainVisual@@UAEXPBVWaterHandle@@MM@Z")() throw(...);
extern "C" void __identifier("?setWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMM@Z")() throw(...);
extern "C" void __identifier("?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?setWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?xfer@W3DTerrainVisual@@MAEXPAVXfer@@@Z")() throw(...);

class Xfer;

#include "ascii_string.h"

class BfmeSnapshotBase
{
public:
	~BfmeSnapshotBase() {}

protected:
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
public:
	BFME_TABLE_BASE
	virtual void table2Slot03() = 0;
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;

private:
	AsciiString m_name;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class W3DTerrainVisualBase : public BfmeSnapshotBase, public SubsystemInterface
{
public:
	virtual ~W3DTerrainVisualBase();

private:
	AsciiString m_filenameString;
};

class RefCountClass
{
public:
	virtual void Delete_This(void) = 0;

	void Release_Ref(void)
	{
		if (--NumRefs == 0)
			Delete_This();
	}

	int NumRefs;
};

class BaseHeightMapRenderObjClass : public RefCountClass
{
};

class WorldHeightMap : public RefCountClass
{
};

class TerrainTracksRenderObjClassSystem
{
public:
	~TerrainTracksRenderObjClassSystem();
};

class W3DShadowManager
{
public:
	~W3DShadowManager();
};

class SmudgeManager
{
public:
	virtual ~SmudgeManager();
};

class W3DSmudgeManager : public SmudgeManager
{
public:
	virtual ~W3DSmudgeManager();
};

class WaterRenderObjClassBase
{
public:
	virtual ~WaterRenderObjClassBase() {}
};

// BFME's water object has a leading polymorphic base.  RefCountClass is the
// secondary base at +4, which is why retail adjusts the +0x14 member through
// EAX before entering Release_Ref.
class WaterRenderObjClass : public WaterRenderObjClassBase, public RefCountClass
{
};

extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;
extern W3DShadowManager *TheW3DShadowManager;
extern SmudgeManager *TheSmudgeManager;
extern WaterRenderObjClass *TheWaterRenderObj;

class W3DTerrainVisual : public W3DTerrainVisualBase
{
public:
	virtual ~W3DTerrainVisual();

private:
	BaseHeightMapRenderObjClass *m_terrainRenderObject;
	WaterRenderObjClass *m_waterRenderObject;
	WorldHeightMap *m_logicHeightMap;
	bool m_isWaterGridRenderingEnabled;
public:
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@W3DTerrainVisual@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?bfmeGoQE@BfmeThingQE@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot03, BfmeSnapshotBase, "?xfer@W3DTerrainVisual@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, BfmeSnapshotBase, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot05, BfmeSnapshotBase, "?loadRva00731190@W3DTerrainVisual@@UAE_NVAsciiString@@PAVChunkInputStream@@@Z" )
	BFME_TABLE_SLOT( table2Slot06, BfmeSnapshotBase, "?call@Gen_007309b0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot07, BfmeSnapshotBase, "?getTerrainColorAt@W3DTerrainVisual@@UAEXMMPAURGBColor@@@Z" )
	BFME_TABLE_SLOT( table2Slot08, BfmeSnapshotBase, "?getTerrainTile@W3DTerrainVisual@@UAEPAVTerrainType@@MM@Z" )
	BFME_TABLE_SLOT( table2Slot09, BfmeSnapshotBase, "?intersectTerrain@W3DTerrainVisual@@UAE_NPAUCoord3D@@00@Z" )
	BFME_TABLE_SLOT( table2Slot10, BfmeSnapshotBase, "?enableWaterGrid@W3DTerrainVisual@@UAEX_N@Z" )
	BFME_TABLE_SLOT( table2Slot11, BfmeSnapshotBase, "?setWaterGridHeightClamps@W3DTerrainVisual@@UAEXPBVWaterHandle@@MM@Z" )
	BFME_TABLE_SLOT( table2Slot12, BfmeSnapshotBase, "?setWaterAttenuationFactors@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z" )
	BFME_TABLE_SLOT( table2Slot13, BfmeSnapshotBase, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot14, BfmeSnapshotBase, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z" )
	BFME_TABLE_SLOT( table2Slot15, BfmeSnapshotBase, "?getWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot16, BfmeSnapshotBase, "?setWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMM@Z" )
	BFME_TABLE_SLOT( table2Slot17, BfmeSnapshotBase, "?getWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAM11@Z" )
	BFME_TABLE_SLOT( table2Slot18, BfmeSnapshotBase, "?changeWaterHeight@W3DTerrainVisual@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( table2Slot19, BfmeSnapshotBase, "?addWaterVelocity@W3DTerrainVisual@@UAEXMMMM@Z" )
	BFME_TABLE_SLOT( table2Slot20, BfmeSnapshotBase, "?getWaterGridHeight@W3DTerrainVisual@@UAE_NMMPAM@Z" )
	BFME_TABLE_SLOT( table2Slot21, BfmeSnapshotBase, "?Rva00730FE0@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot22, BfmeSnapshotBase, "?removeAllBibs@W3DTerrainVisual@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot23, BfmeSnapshotBase, "?addFactionBib@W3DTerrainVisual@@UAEXPAVObject@@_NM@Z" )
	BFME_TABLE_SLOT( table2Slot24, BfmeSnapshotBase, "?removeFactionBib@W3DTerrainVisual@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot25, BfmeSnapshotBase, "?addFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@_NM@Z" )
	BFME_TABLE_SLOT( table2Slot26, BfmeSnapshotBase, "?removeFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@@Z" )
	BFME_TABLE_SLOT( table2Slot27, BfmeSnapshotBase, "?run@Rva00730CF0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot28, BfmeSnapshotBase, "?run@Rva00730D10@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot29, BfmeSnapshotBase, "?forward@Rva00730D30Owner@@QAEXPBUCoord3D@@MPAX@Z" )
	BFME_TABLE_SLOT( table2Slot30, BfmeSnapshotBase, "?forward@Rva00730D50Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z" )
	BFME_TABLE_SLOT( table2Slot31, BfmeSnapshotBase, "?forward@Rva00730D70Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z" )
	BFME_TABLE_SLOT( table2Slot32, BfmeSnapshotBase, "?addProp@W3DTerrainVisual@@UAEXPBVThingTemplate@@PBUCoord3D@@MM@Z" )
	BFME_TABLE_SLOT( table2Slot33, BfmeSnapshotBase, "?bfmeFwdUB@BfmeOwnUB@@QAEXPAXVBfmeVecUB@@0000000@Z" )
	BFME_TABLE_SLOT( table2Slot34, BfmeSnapshotBase, "?bfmeForward@Gen_00730E00@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot35, BfmeSnapshotBase, "?forward@Gen_00730e20@@QAEXURva006CB1E0Value@@M@Z" )
	BFME_TABLE_SLOT( table2Slot36, BfmeSnapshotBase, "?bfmeForward@Gen_00730E60@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot37, BfmeSnapshotBase, "?bfmeGoELGb@BfmeThingELGb@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot38, BfmeSnapshotBase, "?bfmeFwdUC@W3DTerrainVisual@@QAEXPAXVCoord3D@@0000000@Z" )
	BFME_TABLE_SLOT( table2Slot39, BfmeSnapshotBase, "?bfmeForward@Gen_00730F50@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot40, BfmeSnapshotBase, "?bfmeForward@Gen_00730EB0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot41, BfmeSnapshotBase, "?bfmeForward@Gen_00730ED0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot42, BfmeSnapshotBase, "?bfmeForward@Gen_00730EF0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot43, BfmeSnapshotBase, "?bfmeForward@Gen_00730F10@@QAE_NPAX@Z" )
	BFME_TABLE_SLOT( table2Slot44, BfmeSnapshotBase, "?call@Gen_00730f30@@QAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot45, BfmeSnapshotBase, "?go@Rva00730C70@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot46, BfmeSnapshotBase, "?setRawMapHeight@W3DTerrainVisual@@UAEXPBUICoord2D@@H@Z" )
	BFME_TABLE_SLOT( table2Slot47, BfmeSnapshotBase, "?bfmeSetBK@BfmeForwarderBK@@QAEXABVAsciiStringBK@@H0@Z" )
};

W3DTerrainVisual::~W3DTerrainVisual()
{
	if (TheTerrainRenderObject == m_terrainRenderObject)
		TheTerrainRenderObject = 0;

	if (TheTerrainTracksRenderObjClassSystem) {
		delete TheTerrainTracksRenderObjClassSystem;
		TheTerrainTracksRenderObjClassSystem = 0;
	}

	if (TheW3DShadowManager) {
		delete TheW3DShadowManager;
		TheW3DShadowManager = 0;
	}

	if (TheSmudgeManager) {
		delete TheSmudgeManager;
		TheSmudgeManager = 0;
	}

	if (m_waterRenderObject) {
		m_waterRenderObject->Release_Ref();
		m_waterRenderObject = 0;
	}
	TheWaterRenderObj = 0;

	if (m_terrainRenderObject) {
		m_terrainRenderObject->Release_Ref();
		m_terrainRenderObject = 0;
	}

	if (m_logicHeightMap) {
		m_logicHeightMap->Release_Ref();
		m_logicHeightMap = 0;
	}
}
