// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DetachableRiderBody.
// Vtable 0x00CA81A8 slots name this class (?getModuleNameKey@DetachableRiderBody@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x00032DC1 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00016469 reaches cleanup body 0x00212D30.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?isSubObjectsUpgrade@DetachableRiderBody@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva001EE7C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?removeUpgrade@DetachableRiderBody@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?upgradeImplementation@DetachableRiderBody@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_00212E50@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDSN@BfmeThingDSN@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00212E90BackChain@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDSO@BfmeThingDSN@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9b20@@QAEXXZ" )() throw( ... );

class DetachableRiderBody
{
protected:
	virtual ~DetachableRiderBody();
private:
	friend void forceDetachableRiderBodyDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( detachableRiderBodySlot01, DetachableRiderBody, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( detachableRiderBodySlot02, DetachableRiderBody, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( detachableRiderBodySlot03, DetachableRiderBody, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( detachableRiderBodySlot04, DetachableRiderBody, "?isSubObjectsUpgrade@DetachableRiderBody@@MAE_NXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot05, DetachableRiderBody, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot06, DetachableRiderBody, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot07, DetachableRiderBody, "?removeUpgrade@DetachableRiderBody@@UAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot08, DetachableRiderBody, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( detachableRiderBodySlot09, DetachableRiderBody, "?upgradeImplementation@DetachableRiderBody@@MAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot10, DetachableRiderBody, "?bfmeForward@Gen_00212E50@@QAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot11, DetachableRiderBody, "?bfmeGoDSN@BfmeThingDSN@@QAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot12, DetachableRiderBody, "?get@Rva00212E90BackChain@@QBEEXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot13, DetachableRiderBody, "?bfmeGoDSO@BfmeThingDSN@@QAEXXZ" )
	BFME_TABLE_SLOT( detachableRiderBodySlot14, DetachableRiderBody, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( detachableRiderBodySlot15, DetachableRiderBody, "?m@Gen_002d9b20@@QAEXXZ" )
};

void forceDetachableRiderBodyDeletingDestructor()
{
	DetachableRiderBody value;
}
