// cl: /DNDEBUG /MD /EHsc
// Retail 0x0024FB30 (67 bytes): the complete destructor of GrantUpgradeCreateModuleData. The pinned
// ILT 0x0003DEF1, which the scalar deleting destructor 0x0024FB00 calls, routes here. It destroys the
// upgrade name at +0x08; of the vftable stores only Snapshot's (0x01073744) survives.

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class CreateModuleData : public Snapshot
{
public:
	virtual void moduleDataAnchor() = 0;

private:
	int m_moduleDataBase_04;							// +0x04
};

// Retail's destructor does not store the class's own vftable, as a compiler-generated one does not;
// novtable gives the written-out definition the same shape.
class __declspec(novtable) GrantUpgradeCreateModuleData : public CreateModuleData
{
public:
	virtual ~GrantUpgradeCreateModuleData();

private:
	AsciiString m_upgradeName;							// +0x08
	unsigned int m_exemptStatus[3];						// +0x0C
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

GrantUpgradeCreateModuleData::~GrantUpgradeCreateModuleData()
{
}
