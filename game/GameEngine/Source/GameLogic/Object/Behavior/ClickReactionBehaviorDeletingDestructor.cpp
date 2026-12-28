// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ClickReactionBehavior.
// Vtable 0x00CA33CC slots name this class (?getModuleNameKey@ClickReactionBehavior@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x000125DF to this 30-byte wrapper, whose complete destructor
// route ILT 0x00013B6F reaches cleanup body 0x001F7790.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva001F7B10@ClickReactionBehavior@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001F7CC0@ClickReactionBehavior@@UAEX_N@Z" )() throw( ... );

class ClickReactionBehavior
{
protected:
	virtual ~ClickReactionBehavior();
private:
	friend void forceClickReactionBehaviorDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( clickReactionBehaviorSlot01, ClickReactionBehavior, "?rva001F7B10@ClickReactionBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( clickReactionBehaviorSlot02, ClickReactionBehavior, "?rva001F7CC0@ClickReactionBehavior@@UAEX_N@Z" )
};

void forceClickReactionBehaviorDeletingDestructor()
{
	ClickReactionBehavior value;
}
