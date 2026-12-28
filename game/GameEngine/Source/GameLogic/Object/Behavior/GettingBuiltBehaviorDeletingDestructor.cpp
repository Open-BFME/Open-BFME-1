// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for GettingBuiltBehavior.
// Vtable 0x00CA46F4 slots name this class (?getModuleNameKey@GettingBuiltBehavior@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x00022309 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0004186C reaches cleanup body 0x001FEB50.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva001FF360@GettingBuiltBehavior@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?updateClampedValue@Rva001FE5A0Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001FF1C0@GettingBuiltBehavior@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva001FECD0@GettingBuiltBehavior@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva001FE4A0Byte@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?canAffordCost@Rva001FE670ValueInterface@@QAE_NPAVPlayer@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva001FE7C0@GettingBuiltBehavior@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?hasNoBlockingChild@Rva001FE600Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001fe4e0@@QAEXD@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001fe4f0@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?rva001FE8A0@GettingBuiltBehavior@@UBEMPBVPlayer@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva001FE4B0FloatFromInt@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001FE4C0Byte@@QBE_NXZ" )() throw( ... );

class GettingBuiltBehavior
{
protected:
	virtual ~GettingBuiltBehavior();
private:
	friend void forceGettingBuiltBehaviorDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot01, GettingBuiltBehavior, "?rva001FF360@GettingBuiltBehavior@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot02, GettingBuiltBehavior, "?updateClampedValue@Rva001FE5A0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot03, GettingBuiltBehavior, "?rva001FF1C0@GettingBuiltBehavior@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot04, GettingBuiltBehavior, "?rva001FECD0@GettingBuiltBehavior@@UAEX_N@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot05, GettingBuiltBehavior, "?get@Rva001FE4A0Byte@@QBE_NXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot06, GettingBuiltBehavior, "?canAffordCost@Rva001FE670ValueInterface@@QAE_NPAVPlayer@@@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot07, GettingBuiltBehavior, "?rva001FE7C0@GettingBuiltBehavior@@UAE_NXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot08, GettingBuiltBehavior, "?hasNoBlockingChild@Rva001FE600Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot09, GettingBuiltBehavior, "?m@Gen_001fe4e0@@QAEXD@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot10, GettingBuiltBehavior, "?m@Gen_001fe4f0@@QAEDXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot11, GettingBuiltBehavior, "?rva001FE8A0@GettingBuiltBehavior@@UBEMPBVPlayer@@@Z" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot12, GettingBuiltBehavior, "?get@Rva001FE4B0FloatFromInt@@QBEMXZ" )
	BFME_TABLE_SLOT( gettingBuiltBehaviorSlot13, GettingBuiltBehavior, "?get@Rva001FE4C0Byte@@QBE_NXZ" )
};

void forceGettingBuiltBehaviorDeletingDestructor()
{
	GettingBuiltBehavior value;
}
