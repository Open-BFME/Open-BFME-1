// cl: /O2 /Ob1
// Retail 0x00202DE0 (7 bytes): the complete destructor of PoisonedBehaviorModuleData. Only the
// store of Snapshot's table (0x01073744) survives; the derived and
// ModuleData stores die against the inlined ~Snapshot. Pinned ILT
// 0x000443FF routes ??1PoisonedBehaviorModuleData@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in PoisonedBehaviorModuleDataDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot() {}
};

class ModuleData : public Snapshot
{
public:
	virtual void Rva00113AB0Noop();
};

class PoisonedBehaviorModuleData : public ModuleData
{
public:
	virtual ~PoisonedBehaviorModuleData();
};

PoisonedBehaviorModuleData::~PoisonedBehaviorModuleData()
{
}
