// cl: /DNDEBUG /MD /EHsc /O2
//
// Open-BFME: W3DRenderObjectSnapshot scalar-deleting destructor at retail RVA
// 0x006BCE10 (30 bytes).  The exact constructor at 0x006BCD80 installs
// vtable 0x0111D024, and the matched complete destructor at 0x006BCE40
// owns the +0x4 reference-counted member before chaining through the
// BfmeBaseVUQ base.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@W3DRenderObjectSnapshot@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_006bce00@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@W3DRenderObjectSnapshot@@MAEXPAVXfer@@@Z" )() throw( ... );

class W3DRenderObjectSnapshot
{
private:
	virtual ~W3DRenderObjectSnapshot();
private:
	// Retail's destructor is private: ILT 0x00045966 CONFIRMS the @@EAE spelling
	// and contradicts @@UAE. Only a friend can instantiate the class to make MSVC
	// emit the scalar-deleting destructor; a friend declaration changes no code.
	friend void forceRva006BCE40DeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( w3DRenderObjectSnapshotSlot01, W3DRenderObjectSnapshot, "?loadPostProcess@W3DRenderObjectSnapshot@@MAEXXZ" )
	BFME_TABLE_SLOT( w3DRenderObjectSnapshotSlot02, W3DRenderObjectSnapshot, "?m@Gen_006bce00@@QAEIXZ" )
	BFME_TABLE_SLOT( w3DRenderObjectSnapshotSlot03, W3DRenderObjectSnapshot, "?xfer@W3DRenderObjectSnapshot@@MAEXPAVXfer@@@Z" )
};

void forceRva006BCE40DeletingDestructor()
{
	W3DRenderObjectSnapshot value;
}
