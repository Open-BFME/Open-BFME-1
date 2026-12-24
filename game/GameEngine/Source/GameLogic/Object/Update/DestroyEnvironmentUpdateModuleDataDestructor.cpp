// cl: /O2 /Ob1
// Retail 0x0028CF20 (7 bytes): the complete destructor of DestroyEnvironmentUpdateModuleData. Only the
// store of Snapshot's table (0x01073744) survives; the derived and
// ModuleData stores die against that store, written out below. Pinned ILT
// 0x00024181 routes ??1DestroyEnvironmentUpdateModuleData@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in DestroyEnvironmentUpdateModuleDataDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
extern "C" void * const __identifier("??_7Snapshot@@6B@");

#define Snapshot Rva0028CF20SnapshotBase
class Snapshot
{
public:
	virtual void snapshotAnchor();
};

// Keep a TU-local base name so this TU does not emit a colliding COMDAT copy
// of ??1ModuleData@@UAE@XZ.
#define ModuleData Rva0028CF20ModuleDataBase

class ModuleData : public Snapshot
{
public:
	virtual void moduleDataAnchor();
};

class DestroyEnvironmentUpdateModuleData : public ModuleData
{
public:
	virtual ~DestroyEnvironmentUpdateModuleData();
};

DestroyEnvironmentUpdateModuleData::~DestroyEnvironmentUpdateModuleData()
{
	*(void * const **)this = &__identifier("??_7Snapshot@@6B@");
}
