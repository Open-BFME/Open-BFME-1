// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

// Open-BFME5: constructor at retail 0x009F2730, 146 bytes. The address-derived
// owner is shared with the matched destructor at 0x009F2800; that destructor
// proves the SubsystemInterface/Snapshot layout and owned 0xF4-byte state.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?invoke@Rva009F2630@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_009F28B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva009F2620@@UAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva009F27E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva009F27F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribe@Gen_009F2880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

private:
	void *m_name;
public:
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

class Xfer;
class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot() {}
	BFME_TABLE_BASE

protected:
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
};

class Rva009F5970State
{
public:
	Rva009F5970State();

private:
	unsigned char m_storage[0xF4];
};

class Rva009F2730Owner : public SubsystemInterface, public Snapshot
{
public:
	Rva009F2730Owner();
	virtual ~Rva009F2730Owner();

private:
	Rva009F5970State *m_ownedState;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?m@Gen_009F28B0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?method@Rva009F2620@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?invoke@Rva009F2630@@QAEXXZ" )
	BFME_TABLE_SLOT( crc, Snapshot, "?Rva009F27E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( xfer, Snapshot, "?name@Rva009F27F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( loadPostProcess, Snapshot, "?bfmeDescribe@Gen_009F2880@@QAEXPAVBfmeFlagTarget@@@Z" )
};

// ??0Rva009F2730Owner@@QAE@XZ
Rva009F2730Owner::Rva009F2730Owner()
	: m_ownedState(new Rva009F5970State)
{
}
