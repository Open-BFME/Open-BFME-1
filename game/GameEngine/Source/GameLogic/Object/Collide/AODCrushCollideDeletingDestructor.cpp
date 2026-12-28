// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for AODCrushCollide.
// Vtable 0x00CA9AC4 slots name this class (?getModuleNameKey@AODCrushCollide@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x0001BEEB to this 30-byte wrapper, whose complete destructor
// route ILT 0x0000F781 reaches cleanup body 0x00215A70.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00215AB0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00215ac0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00215AD0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00215AE0@@YA_NXZ" )() throw( ... );

class AODCrushCollide
{
protected:
	virtual ~AODCrushCollide();
private:
	friend void forceAODCrushCollideDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( aODCrushCollideSlot01, AODCrushCollide, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( aODCrushCollideSlot02, AODCrushCollide, "?Rva00215AB0@@YA_NXZ" )
	BFME_TABLE_SLOT( aODCrushCollideSlot03, AODCrushCollide, "?rva00215ac0@@YA_NXZ" )
	BFME_TABLE_SLOT( aODCrushCollideSlot04, AODCrushCollide, "?Rva00215AD0@@YA_NXZ" )
	BFME_TABLE_SLOT( aODCrushCollideSlot05, AODCrushCollide, "?Rva00215AE0@@YA_NXZ" )
};

void forceAODCrushCollideDeletingDestructor()
{
	AODCrushCollide value;
}
