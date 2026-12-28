// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for EvaEventFXNugget.
// Vtable 0x00CF33C0 slots name this class (?doFXObj@EvaEventFXNugget@@UBEXPBVObject@@0@Z); its slot zero routes
// through ILT 0x0003EDDD to this 30-byte wrapper, whose complete destructor
// route ILT 0x000231C3 reaches cleanup body 0x00427390.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?method@Rva00428870Owner@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@EvaEventFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00428930Owner@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class EvaEventFXNugget
{
public:
	virtual ~EvaEventFXNugget();
private:
	friend void forceEvaEventFXNuggetDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( evaEventFXNuggetSlot01, EvaEventFXNugget, "?method@Rva00428870Owner@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( evaEventFXNuggetSlot02, EvaEventFXNugget, "?doFXObj@EvaEventFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( evaEventFXNuggetSlot03, EvaEventFXNugget, "?method@Rva00428930Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( evaEventFXNuggetSlot04, EvaEventFXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

void forceEvaEventFXNuggetDeletingDestructor()
{
	EvaEventFXNugget value;
}
