// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeStoreXK@Gen_00602DB0@@QAE_NVAsciiStringXK@@H@Z")() throw(...);
extern "C" void __identifier("?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00602C30@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00602c20@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?xfer@W3DTerrainVisualBase@@MAEXPAVXfer@@@Z")() throw(...);

// BFME's TerrainVisual base is Snapshot + SubsystemInterface followed by the
// filename string.  The empty body is the Generals/Zero Hour source shape;
// the implicit destruction order produces the filename release, secondary
// base destruction, and final Snapshot vtable restoration seen in retail.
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
	virtual void tableSlot03() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;

private:
	AsciiString m_name;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class W3DTerrainVisualBase : public BfmeSnapshotBase, public SubsystemInterface
{
public:
	virtual ~W3DTerrainVisualBase();

private:
	AsciiString m_filenameString;
public:
	BFME_TABLE_SLOT( tableSlot03, BfmeSnapshotBase, "?xfer@W3DTerrainVisualBase@@MAEXPAVXfer@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeSnapshotBase, "?bfmeStoreXK@Gen_00602DB0@@QAE_NVAsciiStringXK@@H@Z" )
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	BFME_TABLE_SLOT( tableSlot09, BfmeSnapshotBase, "?canBribeUnit@ActionManager@@QAE_NPBVObject@@0W4CommandSourceType@@@Z" )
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
	virtual void tableSlot42() = 0;
	virtual void tableSlot43() = 0;
	virtual void tableSlot44() = 0;
	virtual void tableSlot45() = 0;
	virtual void tableSlot46() = 0;
	virtual void tableSlot47() = 0;
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?invoke@Rva00602C30@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?m@Gen_00602c20@@QAEXXZ" )
};

// ??1W3DTerrainVisualBase@@UAE@XZ
W3DTerrainVisualBase::~W3DTerrainVisualBase()
{
}
