// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ToggleMountedSpecialAbilityUpdate.
// Vtable 0x00CB88E8 slots name this class (?getModuleNameKey@ToggleMountedSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x000301F2 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0003E5E5 reaches cleanup body 0x0026C550.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoCH@BfmeSubCH@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getByte@Rva0026C5C0@@QBEEXZ" )() throw( ... );

class ToggleMountedSpecialAbilityUpdate
{
protected:
	virtual ~ToggleMountedSpecialAbilityUpdate();
private:
	friend void forceToggleMountedSpecialAbilityUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( toggleMountedSpecialAbilityUpdateSlot01, ToggleMountedSpecialAbilityUpdate, "?bfmeGoCH@BfmeSubCH@@QAEXXZ" )
	BFME_TABLE_SLOT( toggleMountedSpecialAbilityUpdateSlot02, ToggleMountedSpecialAbilityUpdate, "?getByte@Rva0026C5C0@@QBEEXZ" )
};

void forceToggleMountedSpecialAbilityUpdateDeletingDestructor()
{
	ToggleMountedSpecialAbilityUpdate value;
}
