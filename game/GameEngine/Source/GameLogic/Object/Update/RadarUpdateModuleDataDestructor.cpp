// cl: /O2 /Ob1
// Retail 0x002A03D0 (7 bytes): the complete destructor of RadarUpdateModuleData. Only the
// store of Snapshot's table (0x01073744) survives; the derived and
// ModuleData stores die against the inlined ~Snapshot. Pinned ILT
// 0x00041BF5 routes ??1RadarUpdateModuleData@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in RadarUpdateModuleDataDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

class __declspec(novtable) SnapshotView
{
public:
	virtual ~SnapshotView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }
};

class ModuleData : public SnapshotView
{
public:
	virtual void moduleDataAnchor();
};

class RadarUpdateModuleData : public ModuleData
{
public:
	virtual ~RadarUpdateModuleData();
};

RadarUpdateModuleData::~RadarUpdateModuleData()
{
}
