// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for FXListAtBonePosFXNugget.
// Vtable 0x00CF3508 slots name this class (?doFXObj@FXListAtBonePosFXNugget@@UBEXPBVObject@@0@Z); its slot zero routes
// through ILT 0x00007D79 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00009F6B reaches cleanup body 0x00429EF0.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?method@Rva00429EB0Owner@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@FXListAtBonePosFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_00429F60@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class FXListAtBonePosFXNugget
{
protected:
	virtual ~FXListAtBonePosFXNugget();
private:
	friend void forceFXListAtBonePosFXNuggetDeletingDestructor(const FXListAtBonePosFXNugget &);
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( fXListAtBonePosFXNuggetSlot01, FXListAtBonePosFXNugget, "?method@Rva00429EB0Owner@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( fXListAtBonePosFXNuggetSlot02, FXListAtBonePosFXNugget, "?doFXObj@FXListAtBonePosFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( fXListAtBonePosFXNuggetSlot03, FXListAtBonePosFXNugget, "?bfmeForward@Gen_00429F60@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( fXListAtBonePosFXNuggetSlot04, FXListAtBonePosFXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceFXListAtBonePosFXNuggetDeletingDestructor(const FXListAtBonePosFXNugget &that)
{
	FXListAtBonePosFXNugget value(that);
}
