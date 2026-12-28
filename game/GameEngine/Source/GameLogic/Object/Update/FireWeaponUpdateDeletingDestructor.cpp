// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: FireWeaponUpdate scalar-deleting destructor at retail RVA
// 0x00292DD0 (30 bytes). The exact constructor at 0x00292CF0, complete
// destructor at 0x00292B50, factories, update method, and vtable 0x00CBED34
// establish the class. The destructor ILT is 0x00030111.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );

class FireWeaponUpdate
{
protected:
	virtual ~FireWeaponUpdate();
private:
	// Retail's destructor is protected (ILT 0x00030111 CONFIRMS @@MAE and
	// contradicts @@UAE), so only a friend can instantiate the class to make
	// MSVC emit the scalar-deleting destructor. A friend declaration changes
	// no code; ilt_repair.py moves the declaration to protected: itself.
	friend void forceFireWeaponUpdateDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( fireWeaponUpdateSlot01, FireWeaponUpdate, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

void forceFireWeaponUpdateDeletingDestructor()
{
	FireWeaponUpdate value;
}
