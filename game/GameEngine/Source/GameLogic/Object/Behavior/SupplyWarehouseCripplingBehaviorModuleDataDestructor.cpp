// cl: /O2 /Ob1
// Retail 0x0020D920 (7 bytes): the complete destructor of SupplyWarehouseCripplingBehaviorModuleData. Only the
// store of Snapshot's table (0x01073744) survives; the derived and
// ModuleData stores die against that store, written out below. Pinned ILT
// 0x0003C4C0 routes ??1SupplyWarehouseCripplingBehaviorModuleData@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in SupplyWarehouseCripplingBehaviorModuleDataDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
extern "C" void * const __identifier("??_7Snapshot@@6B@");

#define Snapshot Rva0020D920SnapshotBase
class Snapshot
{
public:
	virtual void snapshotAnchor();
};

// Keep a TU-local base name so this TU does not emit a colliding COMDAT copy
// of ??1ModuleData@@UAE@XZ.
#define ModuleData Rva0020D920ModuleDataBase

class ModuleData : public Snapshot
{
public:
	virtual void moduleDataAnchor();
};

class SupplyWarehouseCripplingBehaviorModuleData : public ModuleData
{
public:
	virtual ~SupplyWarehouseCripplingBehaviorModuleData();
};

SupplyWarehouseCripplingBehaviorModuleData::~SupplyWarehouseCripplingBehaviorModuleData()
{
	*(void * const **)this = &__identifier("??_7Snapshot@@6B@");
}
