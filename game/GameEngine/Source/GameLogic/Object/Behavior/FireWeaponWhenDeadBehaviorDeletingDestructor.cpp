// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for FireWeaponWhenDeadBehavior.
// Vtable 0x00CA405C slots name this class (?getClassMemoryPool@FireWeaponWhenDeadBehavior@@CAPAVMemoryPool@@XZ); its slot zero routes
// through ILT 0x00022679 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0002D6FA reaches cleanup body 0x001FBFC0.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeReload@Gen_001fbc40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001FBE60Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSendAR@BfmeHostAR@@QAEXPAVBfmeAgentAR@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@FireWeaponWhenDeadBehavior@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );

class FireWeaponWhenDeadBehavior
{
protected:
	virtual ~FireWeaponWhenDeadBehavior();
private:
	friend void forceFireWeaponWhenDeadBehaviorDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot01, FireWeaponWhenDeadBehavior, "?bfmeReload@Gen_001fbc40@@QAEXXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot02, FireWeaponWhenDeadBehavior, "?name@Rva001FBE60Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot03, FireWeaponWhenDeadBehavior, "?bfmeSendAR@BfmeHostAR@@QAEXPAVBfmeAgentAR@@@Z" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot04, FireWeaponWhenDeadBehavior, "?getClassMemoryPool@FireWeaponWhenDeadBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot05, FireWeaponWhenDeadBehavior, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot06, FireWeaponWhenDeadBehavior, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot07, FireWeaponWhenDeadBehavior, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot08, FireWeaponWhenDeadBehavior, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot09, FireWeaponWhenDeadBehavior, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( fireWeaponWhenDeadBehaviorSlot10, FireWeaponWhenDeadBehavior, "?m@Gen_0011a120@@QAEIXZ" )
};

void forceFireWeaponWhenDeadBehaviorDeletingDestructor()
{
	FireWeaponWhenDeadBehavior value;
}
