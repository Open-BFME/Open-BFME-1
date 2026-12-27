// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: W3DTerrainVisualBase's constructor, retail 0x00602C70, 92 bytes.
// The body carried only a machine byte-dump row; the symbols.csv pin names it.
//
// Two bases. The first is the root the ledger already sees at vtable
// 0x01073744 across the ModuleData destructors; its constructor is inlined to
// nothing but that store. The second is SubsystemInterface, whose constructor
// at 0x009A1A30 is already ledgered and is called on this + 4. Then the class
// puts its own two vtables over both, the secondary first, and clears the word
// at +0x0C.
//
// The frame carries an unwind state for the first base, which is why the
// constructor has an SEH frame at all: if the SubsystemInterface constructor
// throws, that base has to come down again.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z")() throw(...);
extern "C" void __identifier("??_GW3DTerrainVisualBase@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@W3DTerrainVisualBase@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00602D10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@W3DTerrainVisualBase@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?bfmeStoreXK@Gen_00602DB0@@QAE_NVAsciiStringXK@@H@Z")() throw(...);
extern "C" void __identifier("?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva00602D20@@W3AEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00602c10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00602C30@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00602c20@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class BfmeSnapshotBase
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( snapshot0, BfmeSnapshotBase, "?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z" )
	virtual void snapshot1() = 0;
	virtual void snapshot2() = 0;
	virtual void snapshot3() = 0;
	~BfmeSnapshotBase();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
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
	SubsystemInterface();					// retail 0x009A1A30

private:
	int m_name;
};

class W3DTerrainVisualBase : public BfmeSnapshotBase, public SubsystemInterface
{
public:
	BFME_TABLE_SLOT( snapshot0, BfmeSnapshotBase, "??_GW3DTerrainVisualBase@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( snapshot1, BfmeSnapshotBase, "?loadPostProcess@W3DTerrainVisualBase@@MAEXXZ" )
	BFME_TABLE_SLOT( snapshot2, BfmeSnapshotBase, "?name@Rva00602D10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( snapshot3, BfmeSnapshotBase, "?xfer@W3DTerrainVisualBase@@MAEXPAVXfer@@@Z" )
	virtual void terrain4() = 0;
	BFME_TABLE_SLOT( terrain5, BfmeSnapshotBase, "?bfmeStoreXK@Gen_00602DB0@@QAE_NVAsciiStringXK@@H@Z" )
	virtual void terrain6() = 0;
	virtual void terrain7() = 0;
	virtual void terrain8() = 0;
	BFME_TABLE_SLOT( terrain9, BfmeSnapshotBase, "?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z" )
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
	virtual void terrain20() = 0;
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
	virtual void terrain46() = 0;
	virtual void terrain47() = 0;
	BFME_TABLE_SLOT( subsystem0, SubsystemInterface, "?handle@Rva00602D20@@W3AEXXZ" )
	BFME_TABLE_SLOT( subsystem1, SubsystemInterface, "?m@Gen_00602c10@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem2, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystem3, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem4, SubsystemInterface, "?invoke@Rva00602C30@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem5, SubsystemInterface, "?m@Gen_00602c20@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystem6, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystem7, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystem8, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	W3DTerrainVisualBase();

private:
	int m_bfme0C;						// +0x0C
};

// ??0W3DTerrainVisualBase@@QAE@XZ
W3DTerrainVisualBase::W3DTerrainVisualBase()
{
	m_bfme0C = 0;
}
