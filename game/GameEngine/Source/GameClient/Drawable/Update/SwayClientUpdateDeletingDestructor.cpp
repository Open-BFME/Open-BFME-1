// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: SwayClientUpdate scalar-deleting destructor at retail RVA
// 0x006045F0 (30 bytes). The exact constructor at 0x006044E0 installs vtable
// 0x011154F0, whose slot zero routes through ILT 0x0003C420 to this wrapper.
// The named module factory at 0x00121AF0 corroborates identity; the complete
// destructor is called through ILT 0x00044035.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?updateSway@SwayClientUpdate@@IAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00604540@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00604760@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@SwayClientUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00602eb0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?clientUpdate@SwayClientUpdate@@UAEXXZ" )() throw( ... );

class SwayClientUpdate
{
public:
	virtual ~SwayClientUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( swayClientUpdateSlot01, SwayClientUpdate, "?updateSway@SwayClientUpdate@@IAEXXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot02, SwayClientUpdate, "?m@Gen_00604540@@QAEIXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot03, SwayClientUpdate, "?bfmeSeed@Gen_00604760@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( swayClientUpdateSlot04, SwayClientUpdate, "?getModuleNameKey@SwayClientUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot05, SwayClientUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot06, SwayClientUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot07, SwayClientUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot08, SwayClientUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot09, SwayClientUpdate, "?m@Gen_00602eb0@@QAE_NXZ" )
	BFME_TABLE_SLOT( swayClientUpdateSlot10, SwayClientUpdate, "?clientUpdate@SwayClientUpdate@@UAEXXZ" )
};

void forceSwayClientUpdateDeletingDestructor()
{
	SwayClientUpdate value;
}
