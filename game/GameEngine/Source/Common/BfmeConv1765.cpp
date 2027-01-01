#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@GameStateMap@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@GameStateMap@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@GameStateMap@@UAEXXZ")() throw(...);

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface(void);

	unsigned char m_bfmeHeadCE[4];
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

// Second base: the cleanup funclet 0x00BFDF78 destroys this+8 through
// ??1Snapshot@@UAE@XZ (ILT 0x00001C80, named by the PE export table).
// Retail ??_7BfmeOwnCE@@6BSnapshot@@@ (VA 0x01089630, 4 slots):
// 0x00112A30, 0x00112A10, 0x00112A20, 0x00113280.
extern "C" void __identifier("?Rva00112A10Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@GameStateMap@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@GameStateMap@@UAEXAAVXfer@@@Z")() throw(...);
class Snapshot
{
public:
	virtual ~Snapshot(void) {}
	BFME_TABLE_BASE
	virtual void snapSlot01() = 0;
	virtual void snapSlot02() = 0;
	virtual void snapSlot03() = 0;
};

class GameStateMap
{
public:
	void clearScratchPadMaps(void);
};

class BfmeOwnCE : public SubsystemInterface, public Snapshot
{
public:
	virtual ~BfmeOwnCE(void);

	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@GameStateMap@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@GameStateMap@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@GameStateMap@@UAEXXZ" )
	BFME_TABLE_SLOT( snapSlot01, Snapshot, "?Rva00112A10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( snapSlot02, Snapshot, "?GetSnapshotName@GameStateMap@@UAEPBDXZ" )
	BFME_TABLE_SLOT( snapSlot03, Snapshot, "?DoXfer@GameStateMap@@UAEXAAVXfer@@@Z" )
};

BfmeOwnCE::~BfmeOwnCE(void)
{
	reinterpret_cast<GameStateMap *>(this)->clearScratchPadMaps();
}
