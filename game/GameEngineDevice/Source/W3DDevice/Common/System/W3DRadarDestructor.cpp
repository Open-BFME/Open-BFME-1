// ??1W3DRadar@@UAE@XZ
//
// BFME stores four Coord2D view-box entries with destructors and five counted
// texture references in the W3DRadar tail.  The public Zero Hour header uses
// POD ICoord2D entries, so this TU keeps the BFME layout local to the
// destructor that proves it.

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?clearShroud@W3DRadar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?init@W3DRadar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Radar@@MAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva006C3500W3DRadar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva006C4A50Owner@@QAEXHHHHH@Z")() throw(...);
extern "C" void __identifier("?name@Rva001076D0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?newMap@W3DRadar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?queueTerrainRefresh@Radar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?refreshTerrain@W3DRadar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?reset@W3DRadar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva006C2710@W3DRadar@@UAEXHHE@Z")() throw(...);
extern "C" void __identifier("?setShroudLevel@W3DRadar@@UAEXHHW4CellShroudStatus@@@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva001077D0Radar@@QAEXXZ")() throw(...);
extern "C" void __identifier("?xfer@Radar@@MAEXPAVXfer@@@Z")() throw(...);

class Snapshot
{
public:
	virtual ~Snapshot();
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Radar : public Snapshot, public SubsystemInterface
{
public:
	virtual ~Radar();
};

class Coord2D
{
public:
	Coord2D();
	~Coord2D();

	float x;
	float y;
};

class TextureClass
{
public:
	void Release_Ref();
};

class TextureRef
{
public:
	TextureRef() : m_texture(0) {}

	~TextureRef()
	{
		if (m_texture)
		{
			m_texture->Release_Ref();
		}
	}

	TextureClass *m_texture;
};

class W3DRadar : public Radar
{
public:
	virtual ~W3DRadar();

private:
	char m_pad1470[0x1470];
	TextureRef m_texture1478;
	TextureRef m_texture147c;
	char m_pad1480[8];
	TextureRef m_texture1488;
	char m_pad148c[8];
	TextureRef m_texture1494;
	char m_pad1498[8];
	TextureRef m_texture14a0;
	char m_pad14a4[0x44];
	Coord2D m_viewBox[4];
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@W3DRadar@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@W3DRadar@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@Rva001077D0Radar@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot01, Snapshot, "?loadPostProcess@Radar@@MAEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, Snapshot, "?name@Rva001076D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot03, Snapshot, "?xfer@Radar@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, Snapshot, "?refreshTerrain@W3DRadar@@UAEXPAVTerrainLogic@@@Z" )
	BFME_TABLE_SLOT( table2Slot05, Snapshot, "?queueTerrainRefresh@Radar@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot06, Snapshot, "?newMap@W3DRadar@@UAEXPAVTerrainLogic@@@Z" )
	BFME_TABLE_SLOT( table2Slot07, Snapshot, "?method@Rva006C4A50Owner@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( table2Slot08, Snapshot, "?method@Rva006C3500W3DRadar@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot09, Snapshot, "?setShroudLevel@W3DRadar@@UAEXHHW4CellShroudStatus@@@Z" )
	BFME_TABLE_SLOT( table2Slot10, Snapshot, "?clearShroud@W3DRadar@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot11, Snapshot, "?rva006C2710@W3DRadar@@UAEXHHE@Z" )
};

extern void j_00011207();

W3DRadar::~W3DRadar()
{
	j_00011207();
}
