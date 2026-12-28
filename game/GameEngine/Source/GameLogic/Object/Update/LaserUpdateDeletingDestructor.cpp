// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: LaserUpdate scalar-deleting destructor.
// LaserUpdate's complete destructor is emitted by
// LaserUpdateDestructorAndRadius.cpp.  This declaration-only TU makes MSVC
// emit the exact retail scalar wrapper while binding its dtor call to that
// matched class body.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00603B80Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00603810Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@LaserUpdate@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@LaserUpdate@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00602eb0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?clientUpdate@LaserUpdate@@UAEXXZ" )() throw( ... );

class LaserUpdate
{
public:
	virtual ~LaserUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( laserUpdateSlot01, LaserUpdate, "?Rva00603B80Noop@@YAXXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot02, LaserUpdate, "?name@Rva00603810Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot03, LaserUpdate, "?xfer@LaserUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( laserUpdateSlot04, LaserUpdate, "?getClassMemoryPool@LaserUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( laserUpdateSlot05, LaserUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot06, LaserUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot07, LaserUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot08, LaserUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot09, LaserUpdate, "?m@Gen_00602eb0@@QAE_NXZ" )
	BFME_TABLE_SLOT( laserUpdateSlot10, LaserUpdate, "?clientUpdate@LaserUpdate@@UAEXXZ" )
};

// ??_GLaserUpdate@@UAEPAXI@Z
void forceLaserUpdateDeletingDestructor()
{
	LaserUpdate value;
}
