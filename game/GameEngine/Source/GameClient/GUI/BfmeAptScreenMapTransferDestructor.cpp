// cl: /DNDEBUG /MD /EHsc
//
// ??1BfmeAptScreenMapTransfer@@MAE@XZ at RVA 0x00510310 (7 bytes).
// The scalar-deleting wrapper in BfmeAptScreenMapTransferDeletingDestructor.cpp
// reaches this body through ILT 0x0000118B. The class adds no cleanup; only the
// base vtable 0x010EAD58 (recorded as Inner010EAD58) is restored.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_003850f0@@UAEPAXI@Z" )() throw( ... );

class Inner010EAD58
{
public:
	virtual ~Inner010EAD58() {}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( inner010EAD58Slot01, Inner010EAD58, "??_GGen_dtor_003850f0@@UAEPAXI@Z" )
	virtual void inner010EAD58Slot02() = 0;
};

class BfmeAptScreenMapTransfer : public Inner010EAD58
{
protected:
	virtual ~BfmeAptScreenMapTransfer();
};

BfmeAptScreenMapTransfer::~BfmeAptScreenMapTransfer()
{
}
