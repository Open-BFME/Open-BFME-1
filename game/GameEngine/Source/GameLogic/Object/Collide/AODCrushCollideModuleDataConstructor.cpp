// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: AODCrushCollideModuleData's constructor, retail 0x00215B90, 126
// bytes. The body carried only a machine byte-dump row; targets/game/reverse/reloc_names.csv
// holds the name with identity=real.
//
// The base leaves no call, only the derived vtable store, and it has a
// destructor -- the unwind state is written before anything is built, which is
// what covers it.
//
// Everything from +0x08 to +0x28 is set before the member at +0x2C is
// constructed, so those are initialiser-list entries; everything from +0x30 on
// is set after, so those are body assignments. Within the body the zeros keep
// source order and the two ones follow, which is the order the bytes have.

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

class RS_Member
{
public:
	RS_Member();						// ILT 0x0003747A
	~RS_Member();

private:
	void *m_bfmeData;
};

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

class AODCrushCollideModuleData : public Snapshot
{
public:
	AODCrushCollideModuleData();

	virtual ~AODCrushCollideModuleData();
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
	Int m_bfme08;						// +0x08
	Int m_bfme0C;						// +0x0C
	Int m_bfme10;						// +0x10
	Int m_bfme14;						// +0x14
	Int m_bfme18;						// +0x18
	Int m_bfme1C;						// +0x1C
	Int m_bfme20;						// +0x20
	Int m_bfme24;						// +0x24
	Int m_bfme28;						// +0x28
	RS_Member m_bfmeMember;					// +0x2C
	Int m_bfme30;						// +0x30
	Int m_bfme34;						// +0x34
	Int m_bfme38;						// +0x38
	Int m_bfme3C;						// +0x3C
	Int m_bfme40;						// +0x40
	Int m_bfme44;						// +0x44
};

// ??0AODCrushCollideModuleData@@QAE@XZ
AODCrushCollideModuleData::AODCrushCollideModuleData() :
	m_bfme08(0),
	m_bfme0C(0),
	m_bfme10(0),
	m_bfme14(0),
	m_bfme18(0),
	m_bfme1C(0),
	m_bfme20(1),
	m_bfme24(0),
	m_bfme28(0)
{
	m_bfme34 = 0;
	m_bfme38 = 0;
	m_bfme40 = 0;
	m_bfme44 = 0;
	m_bfme30 = 1;
	m_bfme3C = 1;
}
