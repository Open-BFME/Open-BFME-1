// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: EvacuateDamageModuleData's constructor, retail 0x00250C20, 101
// bytes. The body carried only a machine byte-dump row; targets/game/reverse/reloc_names.csv
// holds the name with identity=real.
//
// The base leaves no call of its own, only the derived vtable store. The
// AsciiString at +0x08 is constructed -- its null -- and then cleared, which is
// an explicit call in the body: both land on the same address, and the unwind
// slot separates them, standing at 0 while only the base is up and stepping to
// 1 once the string is.
//
// Three fields follow: three at +0x0C, 0.1f at +0x10 and six at +0x14.

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

#include "ascii_string.h"

class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;

private:
	char m_bfmePad[0x08 - 0x04];
};

class EvacuateDamageModuleData : public Snapshot
{
public:
	EvacuateDamageModuleData();

	virtual ~EvacuateDamageModuleData();
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Snapshot, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Snapshot, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Snapshot, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Snapshot, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, Snapshot, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, Snapshot, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, Snapshot, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Snapshot, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, Snapshot, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, Snapshot, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Snapshot, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, Snapshot, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, Snapshot, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Snapshot, "?Rva00113AA0@@YA_NXZ" )

private:
	AsciiString m_bfmeName;					// +0x08
	Int m_bfme0C;						// +0x0C
	Real m_bfme10;						// +0x10
	Int m_bfme14;						// +0x14
};

// ??0EvacuateDamageModuleData@@QAE@XZ
EvacuateDamageModuleData::EvacuateDamageModuleData()
{
	((StringBase<char> *)&m_bfmeName)->clear();

	m_bfme0C = 3;
	m_bfme10 = 0.1f;
	m_bfme14 = 6;
}
