// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: DestroyEnvironmentUpdate scalar-deleting destructor at retail
// RVA 0x0028D090 (30 bytes). Its exact constructor at 0x0028CD70, canonical
// complete destructor at 0x0028CFB0, factories, module name, and update method
// establish the class. The destructor ILT is 0x00007257.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );

class DestroyEnvironmentUpdate
{
protected:
	virtual ~DestroyEnvironmentUpdate();
private:
	// Retail's destructor is protected (ILT 0x00007257 CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceDestroyEnvironmentUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( destroyEnvironmentUpdateSlot01, DestroyEnvironmentUpdate, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

void forceDestroyEnvironmentUpdateDeletingDestructor()
{
	DestroyEnvironmentUpdate value;
}
