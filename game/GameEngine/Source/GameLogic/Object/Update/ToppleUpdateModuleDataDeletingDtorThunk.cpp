// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ToppleUpdate.h
class __declspec(novtable) ModuleData
{
public:
	virtual ~ModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class ToppleUpdateModuleData : public ModuleData
{
public:
	virtual ~ToppleUpdateModuleData();
};

// The scalar destructor remains ledger-backed by its retail MASM dump; this
// definition emits the compiler-owned deleting destructor at the vtable slot.
// ~ToppleUpdateModuleData is matched out of line (ToppleUpdateModuleDataDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceToppleUpdateModuleDataDeletingDestructorCopy(const ToppleUpdateModuleData &that)
{
	ToppleUpdateModuleData value(that);
}
