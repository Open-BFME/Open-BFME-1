// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: FlammableUpdate scalar-deleting destructor at retail RVA
// 0x002937D0 (30 bytes). Its exact constructor at 0x00293270, complete
// destructor at 0x00293440, factories, pool, module name, and landed update
// methods establish the class. The destructor ILT is 0x0001BADB.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?run@Rva00293390Noop@@SGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?run@Rva002933A0Noop@@SGXPAX00@Z" )() throw( ... );

class FlammableUpdate
{
protected:
	virtual ~FlammableUpdate();
private:
	// Retail's destructor is protected (ILT 0x0001BADB CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceFlammableUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( flammableUpdateSlot01, FlammableUpdate, "?run@Rva00293390Noop@@SGXPAX@Z" )
	BFME_TABLE_SLOT( flammableUpdateSlot02, FlammableUpdate, "?run@Rva002933A0Noop@@SGXPAX00@Z" )
};

void forceFlammableUpdateDeletingDestructor()
{
	FlammableUpdate value;
}
