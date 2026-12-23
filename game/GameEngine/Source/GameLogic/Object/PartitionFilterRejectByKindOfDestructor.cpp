// cl: /O2 /Ob1
// Retail 0x00160C60 (7 bytes): the complete destructor of PartitionFilterRejectByKindOf. Only the
// store of PartitionFilter's table (??_7PartitionFilter@@6B@) survives; the
// derived store dies against the inlined ~PartitionFilter. Pinned ILT
// 0x00034F04 routes ??1PartitionFilterRejectByKindOf@@UAE@XZ here, and tools/ilt_oracle.py confirms the
// decoration; the scalar deleting destructor lives in PartitionFilterRejectByKindOfDeletingDestructor.cpp.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class Object;

// Declaration order follows retail's ??_7PartitionFilter@@6B@ (0x00C83B5C):
// deleting destructor, purecall allow, getPlayerMask. The old local order
// (allow first, no getPlayerMask) emitted an 8-byte slot-swapped copy that
// lost the COMDAT battle against the retail-proven 12-byte tables.
extern "C" const void *__identifier("??_7PartitionFilter@@6B@")[];

class __declspec(novtable) PartitionFilterView
{
public:
	virtual ~PartitionFilterView()
	{
		*(const void ***)this = __identifier("??_7PartitionFilter@@6B@");
	}
	virtual bool allow(Object *other) = 0;
	virtual int getPlayerMask();
};

class PartitionFilterRejectByKindOf : public PartitionFilterView
{
public:
	virtual ~PartitionFilterRejectByKindOf();
};

PartitionFilterRejectByKindOf::~PartitionFilterRejectByKindOf()
{
}
