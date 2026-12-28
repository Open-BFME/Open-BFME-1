// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ParticleEmitterPrototypeClass scalar-deleting destructor at retail
// RVA 0x0014ABD0 (30 bytes). The exact constructor at 0x00149F90 installs
// vtable 0x01095704, whose slot zero routes through ILT 0x00036197 to this
// wrapper. The particle loader's concrete allocation corroborates identity;
// the complete destructor is called through ILT 0x0001BBCB.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Allow@PartitionFilterRepulsor@@MBE_NABVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?AllowPlayer@PartitionFilter@@UBEIXZ" )() throw( ... );

class ParticleEmitterPrototypeClass
{
public:
	virtual ~ParticleEmitterPrototypeClass();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001bbcb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1ParticleEmitterPrototypeClass@@UAE@XZ=?j_0001bbcb@@YAXXZ")
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( particleEmitterPrototypeClassSlot01, ParticleEmitterPrototypeClass, "?Allow@PartitionFilterRepulsor@@MBE_NABVObject@@@Z" )
	BFME_TABLE_SLOT( particleEmitterPrototypeClassSlot02, ParticleEmitterPrototypeClass, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

void forceParticleEmitterPrototypeClassDeletingDestructor()
{
	ParticleEmitterPrototypeClass value;
}
