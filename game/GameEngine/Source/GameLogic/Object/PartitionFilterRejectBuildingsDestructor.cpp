// cl: /O2 /Ob1
// Retail 0x0014A610 (7 bytes): the complete destructor of PartitionFilterRejectBuildings. Only the
// store of PartitionFilter's table (??_7PartitionFilter@@6B@) survives; the
// derived store dies against the inlined ~PartitionFilter. Pinned ILT
// 0x0002C9AD routes ??1PartitionFilterRejectBuildings@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in PartitionFilterRejectBuildingsDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class Object;

extern "C" const void *__identifier("??_7PartitionFilter@@6B@")[];

class __declspec(novtable) PartitionFilterView
{
public:
	virtual bool allow(Object *other) = 0;
	virtual ~PartitionFilterView()
	{
		*(const void ***)this = __identifier("??_7PartitionFilter@@6B@");
	}
};

class PartitionFilterRejectBuildings : public PartitionFilterView
{
public:
	virtual ~PartitionFilterRejectBuildings();
};

PartitionFilterRejectBuildings::~PartitionFilterRejectBuildings()
{
}
