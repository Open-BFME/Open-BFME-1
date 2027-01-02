// cl: /O2 /Ob1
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

// Retail 0x0029A640 (7 bytes): the complete destructor of PhysicsBehaviorModuleData. Only the
// store of Snapshot's table (0x01073744) survives; the derived store dies against the
// inlined ~Snapshot. The ModuleData level between the two is left out on purpose: a local
// one would emit a second ??1ModuleData. Pinned ILT
// 0x00041425 routes ??1PhysicsBehaviorModuleData@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in PhysicsBehaviorModuleDataDeletingDestructor.cpp.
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

class PhysicsBehaviorModuleData : public Snapshot
{
public:
	virtual ~PhysicsBehaviorModuleData();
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

PhysicsBehaviorModuleData::~PhysicsBehaviorModuleData()
{
}
