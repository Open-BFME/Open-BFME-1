// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// BuildingBehaviorModuleData::~BuildingBehaviorModuleData at retail
// 0x001F6D40, 90 bytes. Its only caller is the class's scalar deleting
// destructor 0x001F6D10 (vtable 0x00CA2C88 slot 0), through ILT 0x00016A13.
// It destroys the vector<AsciiString> at +0x18 (ILT 0x00026AB2), then the
// four-name array at +0x08 through the eh vector destructor iterator (element
// dtor ILT 0x0000D828), then restores the Snapshot vtable 0x00C73744 without
// a base call. Open-BFME-2's 0x004564E6 dtor has the same array-then-Snapshot
// teardown. The layout follows the matched ctor 0x001F6C70.
#include <vector>

#include "ascii_string.h"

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

class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class __declspec(novtable) BuildingBehaviorModuleData : public Snapshot
{
public:
	virtual ~BuildingBehaviorModuleData();

private:
	unsigned int m_unused04;
	AsciiString m_names[4];
	_STL::vector<AsciiString> m_list;
public:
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
};

// ??1BuildingBehaviorModuleData@@UAE@XZ
BuildingBehaviorModuleData::~BuildingBehaviorModuleData()
{
}
