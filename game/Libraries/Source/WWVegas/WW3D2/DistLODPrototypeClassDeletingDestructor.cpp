// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: DistLODPrototypeClass scalar-deleting destructor at retail RVA
// 0x0014AAE0 (30 bytes). The exact constructor at 0x00149E30 installs vtable
// 0x010956B0, whose slot zero routes through ILT 0x000169F5 to this wrapper.
// The DistLOD loader's concrete allocation corroborates identity; the complete
// destructor is called through ILT 0x00012B16.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Allow@PartitionFilterLineOfSight@@UBE_NABVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?AllowPlayer@PartitionFilter@@UBEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTestHN@BfmeCheckHN@@QAE_NPAVBfmeVec3HN@@@Z" )() throw( ... );

class DistLODPrototypeClass
{
public:
	virtual ~DistLODPrototypeClass();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( distLODPrototypeClassSlot01, DistLODPrototypeClass, "?Allow@PartitionFilterLineOfSight@@UBE_NABVObject@@@Z" )
	BFME_TABLE_SLOT( distLODPrototypeClassSlot02, DistLODPrototypeClass, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
	BFME_TABLE_SLOT( distLODPrototypeClassSlot03, DistLODPrototypeClass, "?bfmeTestHN@BfmeCheckHN@@QAE_NPAVBfmeVec3HN@@@Z" )
};

void forceDistLODPrototypeClassDeletingDestructor()
{
	DistLODPrototypeClass value;
}
