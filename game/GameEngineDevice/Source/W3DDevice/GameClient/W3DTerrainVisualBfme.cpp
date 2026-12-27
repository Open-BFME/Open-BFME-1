// cl: /DNDEBUG /MD /EHsc
// readable body of ??0W3DTerrainVisual@@: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
// readable body of ?getWaterGridHeight@W3DTerrainVisual@@: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
// readable body of ?setRawMapHeight@W3DTerrainVisual@@: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
//
// The constructor (retail 0x007304E0) and the two overrides that use what it
// sets up: getWaterGridHeight (0x00730B60) and setRawMapHeight (0x00730BD0).
// Three files carried three copies of a class 0x20 bytes long, and only the
// constructor's copy said where the 0x10 bytes ahead of the members come from --
// the other two spelled them `unsigned char m_basePadding[0x0C]` after a lone
// virtual, which is the same 0x10 bytes and says nothing about them. One
// declaration, with the bases the constructor proves and the member types the
// two overrides prove.
//
// Identity of the constructor is settled by the base call through the
// incremental-link thunk to 0x00602C70 (already pinned as
// ??0W3DTerrainVisualBase), by the member offsets +0x10/+0x14/+0x18 and the
// Bool at +0x1C, and by the global zeroed at 0x01306D7C (TheWaterRenderObj).
//
// The three bodies get their own TU rather than joining W3DTerrainVisual.cpp
// because BFME's W3DTerrainVisual is 0x20 bytes -- the size check in
// W3DGameClient.cpp asserts that -- while Zero Hour's header adds ten
// AsciiString skybox names whose constructors would put an EH frame on the
// constructor. Zero Hour's TerrainVisual derives from Snapshot AND
// SubsystemInterface, which is where the two vftable stores at +0x00 and +0x04
// come from, so the base stand-in reproduces that pair of polymorphic bases at
// retail offsets.
//
// STATEMENT ORDER IS THE WHOLE CONSTRUCTOR. It was closed before on "retail
// writes both vftable pointers AFTER the four cleared fields and MSVC writes
// them first". MSVC 7.1 does not pin the vftable stores to the top of the
// constructor: it sinks them to just before the first store that leaves the
// object. Member stores through `this` that precede that statement in SOURCE
// ORDER float above the vftable stores; everything after it stays below. Zero
// Hour's constructor assigns TheWaterRenderObj third, which splits the member
// group around the vftable pair; retail assigns it last, so the whole member
// group comes first. No novtable, no volatile, no inlined intermediate base --
// just moving one statement to the end.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GW3DTerrainVisual@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@W3DTerrainVisual@@MAEXXZ")() throw(...);
extern "C" void __identifier("?get_00730520@@YAPADXZ")() throw(...);
extern "C" void __identifier("?xfer@W3DTerrainVisual@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?loadRva00731190@W3DTerrainVisual@@UAE_NVAsciiString@@PAVChunkInputStream@@@Z")() throw(...);
extern "C" void __identifier("?call@Gen_007309b0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getTerrainColorAt@W3DTerrainVisual@@UAEXMMPAURGBColor@@@Z")() throw(...);
extern "C" void __identifier("?getTerrainTile@W3DTerrainVisual@@UAEPAVTerrainType@@MM@Z")() throw(...);
extern "C" void __identifier("?intersectTerrain@W3DTerrainVisual@@UAE_NPAUCoord3D@@00@Z")() throw(...);
extern "C" void __identifier("?enableWaterGrid@W3DTerrainVisual@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setWaterGridHeightClamps@W3DTerrainVisual@@UAEXPBVWaterHandle@@MM@Z")() throw(...);
extern "C" void __identifier("?setWaterAttenuationFactors@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z")() throw(...);
extern "C" void __identifier("?setWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?setWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMM@Z")() throw(...);
extern "C" void __identifier("?getWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAM11@Z")() throw(...);
extern "C" void __identifier("?changeWaterHeight@W3DTerrainVisual@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?addWaterVelocity@W3DTerrainVisual@@UAEXMMMM@Z")() throw(...);
extern "C" void __identifier("?Rva00730FE0@@YAXXZ")() throw(...);
extern "C" void __identifier("?removeAllBibs@W3DTerrainVisual@@UAEXXZ")() throw(...);
extern "C" void __identifier("?addFactionBib@W3DTerrainVisual@@UAEXPAVObject@@_NM@Z")() throw(...);
extern "C" void __identifier("?removeFactionBib@W3DTerrainVisual@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?addFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@_NM@Z")() throw(...);
extern "C" void __identifier("?removeFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@@Z")() throw(...);
extern "C" void __identifier("?run@Rva00730CF0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva00730D10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?forward@Rva00730D30Owner@@QAEXPBUCoord3D@@MPAX@Z")() throw(...);
extern "C" void __identifier("?forward@Rva00730D50Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z")() throw(...);
extern "C" void __identifier("?forward@Rva00730D70Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z")() throw(...);
extern "C" void __identifier("?addProp@W3DTerrainVisual@@UAEXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
extern "C" void __identifier("?bfmeFwdUB@BfmeOwnUB@@QAEXPAXVBfmeVecUB@@0000000@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730E00@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?forward@Gen_00730e20@@QAEXURva006CB1E0Value@@M@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730E60@@QAEHPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeGoELGb@BfmeThingELGb@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeFwdUC@W3DTerrainVisual@@QAEXPAXVCoord3D@@0000000@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730F50@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730EB0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730ED0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730EF0@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00730F10@@QAE_NPAX@Z")() throw(...);
extern "C" void __identifier("?call@Gen_00730f30@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?go@Rva00730C70@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSetBK@BfmeForwarderBK@@QAEXABVAsciiStringBK@@H0@Z")() throw(...);
extern "C" void __identifier("?handle@Rva00731040@@W3AEXXZ")() throw(...);
extern "C" void __identifier("?init@Rva00730590@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@W3DTerrainVisual@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoQE@BfmeThingQE@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DWater.h
class WaterRenderObjClass
{
public:
	Bool worldToGridSpace(float worldX, float worldY, float &gridX, float &gridY);
	void getGridVertexHeight(int x, int y, float *height);
};

extern WaterRenderObjClass *TheWaterRenderObj;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/WorldHeightMap.h
class WorldHeightMap
{
public:
	int getBorderSizeInline() const { return m_borderSize; }

	unsigned short getHeight(int x, int y) const
	{
		int index = x + y * m_width;
		if (index < 0 || index >= m_dataSize || !m_data) {
			return 0;
		}
		return m_data[index];
	}

	void setRawHeight(int x, int y, int height)
	{
		int index = x + y * m_width;
		if (index >= 0 && index < m_dataSize && m_data) {
			m_data[index] = static_cast<unsigned short>(height);
		}
	}

private:
	unsigned char m_padding0[0x08];
	int m_width;
	unsigned char m_padding0C[0x04];
	int m_borderSize;
	unsigned char m_padding14[0x0C];
	int m_dataSize;
	unsigned short *m_data;
};

#define BFME_VIRTUAL_SLOT(n) virtual void slot##n();

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/BaseHeightMap.h
class BaseHeightMapRenderObjClass
{
public:
	BFME_VIRTUAL_SLOT(0)   BFME_VIRTUAL_SLOT(1)   BFME_VIRTUAL_SLOT(2)   BFME_VIRTUAL_SLOT(3)
	BFME_VIRTUAL_SLOT(4)   BFME_VIRTUAL_SLOT(5)   BFME_VIRTUAL_SLOT(6)   BFME_VIRTUAL_SLOT(7)
	BFME_VIRTUAL_SLOT(8)   BFME_VIRTUAL_SLOT(9)   BFME_VIRTUAL_SLOT(10)  BFME_VIRTUAL_SLOT(11)
	BFME_VIRTUAL_SLOT(12)  BFME_VIRTUAL_SLOT(13)  BFME_VIRTUAL_SLOT(14)  BFME_VIRTUAL_SLOT(15)
	BFME_VIRTUAL_SLOT(16)  BFME_VIRTUAL_SLOT(17)  BFME_VIRTUAL_SLOT(18)  BFME_VIRTUAL_SLOT(19)
	BFME_VIRTUAL_SLOT(20)  BFME_VIRTUAL_SLOT(21)  BFME_VIRTUAL_SLOT(22)  BFME_VIRTUAL_SLOT(23)
	BFME_VIRTUAL_SLOT(24)  BFME_VIRTUAL_SLOT(25)  BFME_VIRTUAL_SLOT(26)  BFME_VIRTUAL_SLOT(27)
	BFME_VIRTUAL_SLOT(28)  BFME_VIRTUAL_SLOT(29)  BFME_VIRTUAL_SLOT(30)  BFME_VIRTUAL_SLOT(31)
	BFME_VIRTUAL_SLOT(32)  BFME_VIRTUAL_SLOT(33)  BFME_VIRTUAL_SLOT(34)  BFME_VIRTUAL_SLOT(35)
	BFME_VIRTUAL_SLOT(36)  BFME_VIRTUAL_SLOT(37)  BFME_VIRTUAL_SLOT(38)  BFME_VIRTUAL_SLOT(39)
	BFME_VIRTUAL_SLOT(40)  BFME_VIRTUAL_SLOT(41)  BFME_VIRTUAL_SLOT(42)  BFME_VIRTUAL_SLOT(43)
	BFME_VIRTUAL_SLOT(44)  BFME_VIRTUAL_SLOT(45)  BFME_VIRTUAL_SLOT(46)  BFME_VIRTUAL_SLOT(47)
	BFME_VIRTUAL_SLOT(48)  BFME_VIRTUAL_SLOT(49)  BFME_VIRTUAL_SLOT(50)  BFME_VIRTUAL_SLOT(51)
	BFME_VIRTUAL_SLOT(52)  BFME_VIRTUAL_SLOT(53)  BFME_VIRTUAL_SLOT(54)  BFME_VIRTUAL_SLOT(55)
	BFME_VIRTUAL_SLOT(56)  BFME_VIRTUAL_SLOT(57)  BFME_VIRTUAL_SLOT(58)  BFME_VIRTUAL_SLOT(59)
	BFME_VIRTUAL_SLOT(60)  BFME_VIRTUAL_SLOT(61)  BFME_VIRTUAL_SLOT(62)  BFME_VIRTUAL_SLOT(63)
	BFME_VIRTUAL_SLOT(64)  BFME_VIRTUAL_SLOT(65)  BFME_VIRTUAL_SLOT(66)  BFME_VIRTUAL_SLOT(67)
	BFME_VIRTUAL_SLOT(68)  BFME_VIRTUAL_SLOT(69)  BFME_VIRTUAL_SLOT(70)  BFME_VIRTUAL_SLOT(71)
	BFME_VIRTUAL_SLOT(72)  BFME_VIRTUAL_SLOT(73)  BFME_VIRTUAL_SLOT(74)  BFME_VIRTUAL_SLOT(75)
	BFME_VIRTUAL_SLOT(76)  BFME_VIRTUAL_SLOT(77)  BFME_VIRTUAL_SLOT(78)  BFME_VIRTUAL_SLOT(79)
	BFME_VIRTUAL_SLOT(80)  BFME_VIRTUAL_SLOT(81)  BFME_VIRTUAL_SLOT(82)  BFME_VIRTUAL_SLOT(83)
	BFME_VIRTUAL_SLOT(84)  BFME_VIRTUAL_SLOT(85)  BFME_VIRTUAL_SLOT(86)  BFME_VIRTUAL_SLOT(87)
	BFME_VIRTUAL_SLOT(88)  BFME_VIRTUAL_SLOT(89)  BFME_VIRTUAL_SLOT(90)  BFME_VIRTUAL_SLOT(91)
	BFME_VIRTUAL_SLOT(92)  BFME_VIRTUAL_SLOT(93)  BFME_VIRTUAL_SLOT(94)  BFME_VIRTUAL_SLOT(95)
	BFME_VIRTUAL_SLOT(96)  BFME_VIRTUAL_SLOT(97)  BFME_VIRTUAL_SLOT(98)  BFME_VIRTUAL_SLOT(99)
	BFME_VIRTUAL_SLOT(100) BFME_VIRTUAL_SLOT(101) BFME_VIRTUAL_SLOT(102) BFME_VIRTUAL_SLOT(103)
	BFME_VIRTUAL_SLOT(104) BFME_VIRTUAL_SLOT(105) BFME_VIRTUAL_SLOT(106) BFME_VIRTUAL_SLOT(107)
	BFME_VIRTUAL_SLOT(108) BFME_VIRTUAL_SLOT(109) BFME_VIRTUAL_SLOT(110) BFME_VIRTUAL_SLOT(111)
	BFME_VIRTUAL_SLOT(112) BFME_VIRTUAL_SLOT(113) BFME_VIRTUAL_SLOT(114) BFME_VIRTUAL_SLOT(115)
	BFME_VIRTUAL_SLOT(116) BFME_VIRTUAL_SLOT(117) BFME_VIRTUAL_SLOT(118) BFME_VIRTUAL_SLOT(119)
	BFME_VIRTUAL_SLOT(120) BFME_VIRTUAL_SLOT(121) BFME_VIRTUAL_SLOT(122) BFME_VIRTUAL_SLOT(123)
	BFME_VIRTUAL_SLOT(124) BFME_VIRTUAL_SLOT(125) BFME_VIRTUAL_SLOT(126) BFME_VIRTUAL_SLOT(127)
	BFME_VIRTUAL_SLOT(128) BFME_VIRTUAL_SLOT(129) BFME_VIRTUAL_SLOT(130) BFME_VIRTUAL_SLOT(131)
	BFME_VIRTUAL_SLOT(132) BFME_VIRTUAL_SLOT(133) BFME_VIRTUAL_SLOT(134) BFME_VIRTUAL_SLOT(135)
	BFME_VIRTUAL_SLOT(136) BFME_VIRTUAL_SLOT(137)
	virtual void staticLightingChanged(int partialUpdate);
};

#undef BFME_VIRTUAL_SLOT

class W3DTerrainVisualSnapshot
{
public:
	BFME_TABLE_BASE
	virtual void snapshot0() = 0;
	virtual void snapshot1() = 0;
	virtual void snapshot2() = 0;
	virtual void snapshot3() = 0;
};

class W3DTerrainVisualSubsystem
{
public:
	BFME_TABLE_BASE
	virtual void subsystem0() = 0;
	virtual void subsystem1() = 0;
	virtual void subsystem2() = 0;
	virtual void subsystem3() = 0;
	virtual void subsystem4() = 0;
	virtual void subsystem5() = 0;
	virtual void subsystem6() = 0;
	virtual void subsystem7() = 0;
	virtual void subsystem8() = 0;
};

class W3DTerrainVisualBase : public W3DTerrainVisualSnapshot, public W3DTerrainVisualSubsystem
{
public:
	W3DTerrainVisualBase();
	virtual void terrain4() = 0;
	virtual void terrain5() = 0;
	virtual void terrain6() = 0;
	virtual void terrain7() = 0;
	virtual void terrain8() = 0;
	virtual void terrain9() = 0;
	virtual void terrain10() = 0;
	virtual void terrain11() = 0;
	virtual void terrain12() = 0;
	virtual void terrain13() = 0;
	virtual void terrain14() = 0;
	virtual void terrain15() = 0;
	virtual void terrain16() = 0;
	virtual void terrain17() = 0;
	virtual void terrain18() = 0;
	virtual void terrain19() = 0;
	virtual Bool getWaterGridHeight(float worldX, float worldY, float *height) = 0;
	virtual void terrain21() = 0;
	virtual void terrain22() = 0;
	virtual void terrain23() = 0;
	virtual void terrain24() = 0;
	virtual void terrain25() = 0;
	virtual void terrain26() = 0;
	virtual void terrain27() = 0;
	virtual void terrain28() = 0;
	virtual void terrain29() = 0;
	virtual void terrain30() = 0;
	virtual void terrain31() = 0;
	virtual void terrain32() = 0;
	virtual void terrain33() = 0;
	virtual void terrain34() = 0;
	virtual void terrain35() = 0;
	virtual void terrain36() = 0;
	virtual void terrain37() = 0;
	virtual void terrain38() = 0;
	virtual void terrain39() = 0;
	virtual void terrain40() = 0;
	virtual void terrain41() = 0;
	virtual void terrain42() = 0;
	virtual void terrain43() = 0;
	virtual void terrain44() = 0;
	virtual void terrain45() = 0;
	virtual void setRawMapHeight(const ICoord2D *gridPos, int height) = 0;
	virtual void terrain47() = 0;
private:
	char m_baseFields[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DTerrainVisual.h
class W3DTerrainVisual : public W3DTerrainVisualBase
{
public:
	W3DTerrainVisual();
	BFME_TABLE_SLOT( snapshot0, W3DTerrainVisualSnapshot, "??_GW3DTerrainVisual@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( snapshot1, W3DTerrainVisualSnapshot, "?loadPostProcess@W3DTerrainVisual@@MAEXXZ" )
	BFME_TABLE_SLOT( snapshot2, W3DTerrainVisualSnapshot, "?get_00730520@@YAPADXZ" )
	BFME_TABLE_SLOT( snapshot3, W3DTerrainVisualSnapshot, "?xfer@W3DTerrainVisual@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( terrain4, W3DTerrainVisualSnapshot, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( terrain5, W3DTerrainVisualSnapshot, "?loadRva00731190@W3DTerrainVisual@@UAE_NVAsciiString@@PAVChunkInputStream@@@Z" )
	BFME_TABLE_SLOT( terrain6, W3DTerrainVisualSnapshot, "?call@Gen_007309b0@@QAEHXZ" )
	BFME_TABLE_SLOT( terrain7, W3DTerrainVisualSnapshot, "?getTerrainColorAt@W3DTerrainVisual@@UAEXMMPAURGBColor@@@Z" )
	BFME_TABLE_SLOT( terrain8, W3DTerrainVisualSnapshot, "?getTerrainTile@W3DTerrainVisual@@UAEPAVTerrainType@@MM@Z" )
	BFME_TABLE_SLOT( terrain9, W3DTerrainVisualSnapshot, "?intersectTerrain@W3DTerrainVisual@@UAE_NPAUCoord3D@@00@Z" )
	BFME_TABLE_SLOT( terrain10, W3DTerrainVisualSnapshot, "?enableWaterGrid@W3DTerrainVisual@@UAEX_N@Z" )
	BFME_TABLE_SLOT( terrain11, W3DTerrainVisualSnapshot, "?setWaterGridHeightClamps@W3DTerrainVisual@@UAEXPBVWaterHandle@@MM@Z" )
	BFME_TABLE_SLOT( terrain12, W3DTerrainVisualSnapshot, "?setWaterAttenuationFactors@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z" )
	BFME_TABLE_SLOT( terrain13, W3DTerrainVisualSnapshot, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( terrain14, W3DTerrainVisualSnapshot, "?setWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMMM@Z" )
	BFME_TABLE_SLOT( terrain15, W3DTerrainVisualSnapshot, "?getWaterTransform@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( terrain16, W3DTerrainVisualSnapshot, "?setWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@MMM@Z" )
	BFME_TABLE_SLOT( terrain17, W3DTerrainVisualSnapshot, "?getWaterGridResolution@W3DTerrainVisual@@UAEXPBVWaterHandle@@PAM11@Z" )
	BFME_TABLE_SLOT( terrain18, W3DTerrainVisualSnapshot, "?changeWaterHeight@W3DTerrainVisual@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( terrain19, W3DTerrainVisualSnapshot, "?addWaterVelocity@W3DTerrainVisual@@UAEXMMMM@Z" )
	BFME_TABLE_SLOT( terrain21, W3DTerrainVisualSnapshot, "?Rva00730FE0@@YAXXZ" )
	BFME_TABLE_SLOT( terrain22, W3DTerrainVisualSnapshot, "?removeAllBibs@W3DTerrainVisual@@UAEXXZ" )
	BFME_TABLE_SLOT( terrain23, W3DTerrainVisualSnapshot, "?addFactionBib@W3DTerrainVisual@@UAEXPAVObject@@_NM@Z" )
	BFME_TABLE_SLOT( terrain24, W3DTerrainVisualSnapshot, "?removeFactionBib@W3DTerrainVisual@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( terrain25, W3DTerrainVisualSnapshot, "?addFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@_NM@Z" )
	BFME_TABLE_SLOT( terrain26, W3DTerrainVisualSnapshot, "?removeFactionBibDrawable@W3DTerrainVisual@@UAEXPAVDrawable@@@Z" )
	BFME_TABLE_SLOT( terrain27, W3DTerrainVisualSnapshot, "?run@Rva00730CF0@@QAEXXZ" )
	BFME_TABLE_SLOT( terrain28, W3DTerrainVisualSnapshot, "?run@Rva00730D10@@QAEXXZ" )
	BFME_TABLE_SLOT( terrain29, W3DTerrainVisualSnapshot, "?forward@Rva00730D30Owner@@QAEXPBUCoord3D@@MPAX@Z" )
	BFME_TABLE_SLOT( terrain30, W3DTerrainVisualSnapshot, "?forward@Rva00730D50Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z" )
	BFME_TABLE_SLOT( terrain31, W3DTerrainVisualSnapshot, "?forward@Rva00730D70Owner@@QAEXPBUCoord3D@@ABVGeometryInfo@@M@Z" )
	BFME_TABLE_SLOT( terrain32, W3DTerrainVisualSnapshot, "?addProp@W3DTerrainVisual@@UAEXPBVThingTemplate@@PBUCoord3D@@MM@Z" )
	BFME_TABLE_SLOT( terrain33, W3DTerrainVisualSnapshot, "?bfmeFwdUB@BfmeOwnUB@@QAEXPAXVBfmeVecUB@@0000000@Z" )
	BFME_TABLE_SLOT( terrain34, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730E00@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( terrain35, W3DTerrainVisualSnapshot, "?forward@Gen_00730e20@@QAEXURva006CB1E0Value@@M@Z" )
	BFME_TABLE_SLOT( terrain36, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730E60@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( terrain37, W3DTerrainVisualSnapshot, "?bfmeGoELGb@BfmeThingELGb@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( terrain38, W3DTerrainVisualSnapshot, "?bfmeFwdUC@W3DTerrainVisual@@QAEXPAXVCoord3D@@0000000@Z" )
	BFME_TABLE_SLOT( terrain39, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730F50@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( terrain40, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730EB0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( terrain41, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730ED0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( terrain42, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730EF0@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( terrain43, W3DTerrainVisualSnapshot, "?bfmeForward@Gen_00730F10@@QAE_NPAX@Z" )
	BFME_TABLE_SLOT( terrain44, W3DTerrainVisualSnapshot, "?call@Gen_00730f30@@QAE_NH@Z" )
	BFME_TABLE_SLOT( terrain45, W3DTerrainVisualSnapshot, "?go@Rva00730C70@@QAEXXZ" )
	BFME_TABLE_SLOT( terrain47, W3DTerrainVisualSnapshot, "?bfmeSetBK@BfmeForwarderBK@@QAEXABVAsciiStringBK@@H0@Z" )
	BFME_TABLE_SLOT( subsystem0, W3DTerrainVisualSubsystem, "?handle@Rva00731040@@W3AEXXZ" )
	BFME_TABLE_SLOT( subsystem1, W3DTerrainVisualSubsystem, "?init@Rva00730590@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem2, W3DTerrainVisualSubsystem, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystem3, W3DTerrainVisualSubsystem, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem4, W3DTerrainVisualSubsystem, "?reset@W3DTerrainVisual@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem5, W3DTerrainVisualSubsystem, "?bfmeGoQE@BfmeThingQE@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem6, W3DTerrainVisualSubsystem, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystem7, W3DTerrainVisualSubsystem, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem8, W3DTerrainVisualSubsystem, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	virtual Bool getWaterGridHeight(float worldX, float worldY, float *height);
	virtual void setRawMapHeight(const ICoord2D *gridPos, int height);

private:
	BaseHeightMapRenderObjClass *m_terrainRenderObject;   // +0x10
	WaterRenderObjClass *m_waterRenderObject;             // +0x14
	WorldHeightMap *m_logicHeightMap;                     // +0x18
	Bool m_isWaterGridRenderingEnabled;                   // +0x1C
};

// ??0W3DTerrainVisual@@QAE@XZ
W3DTerrainVisual::W3DTerrainVisual()
{
	m_terrainRenderObject = 0;
	m_waterRenderObject = 0;
	m_logicHeightMap = 0;
	m_isWaterGridRenderingEnabled = 0;
	TheWaterRenderObj = 0;
}

// ?getWaterGridHeight@W3DTerrainVisual@@UAE_NMMPAM@Z
Bool W3DTerrainVisual::getWaterGridHeight(float worldX, float worldY, float *height)
{
	float gridX;
	float gridY;
	if (m_isWaterGridRenderingEnabled) {
		WaterRenderObjClass *water = m_waterRenderObject;
		if (water && water->worldToGridSpace(worldX, worldY, gridX, gridY)) {
			water->getGridVertexHeight(static_cast<int>(gridX),
				static_cast<int>(gridY), height);
			return 1;
		}
	}
	return 0;
}

// ?setRawMapHeight@W3DTerrainVisual@@UAEXPBUICoord2D@@H@Z
void W3DTerrainVisual::setRawMapHeight(const ICoord2D *gridPos, int height)
{
	if (m_logicHeightMap) {
		int x = gridPos->x + m_logicHeightMap->getBorderSizeInline();
		int y = gridPos->y + m_logicHeightMap->getBorderSizeInline();
		if (m_logicHeightMap->getHeight(x, y) > height) {
			m_logicHeightMap->setRawHeight(x, y, height);
			m_terrainRenderObject->staticLightingChanged(0);
		}
	}
}
