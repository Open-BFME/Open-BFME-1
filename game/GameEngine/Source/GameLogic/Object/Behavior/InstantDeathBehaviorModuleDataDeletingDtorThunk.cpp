// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/InstantDeathBehavior.h
class InstantDeathBehaviorModuleData
{
public:
    virtual ~InstantDeathBehaviorModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( InstantDeathBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( InstantDeathBehaviorModuleData )
};

// The scalar destructor is matched out of line in
// InstantDeathBehaviorModuleDataDestructorThunk.cpp. The implicit copy
// constructor (no retail twin) emits the vftable and with it the
// compiler-owned deleting destructor, without a second destructor body.
void forceInstantDeathBehaviorModuleDataDeletingDestructor(const InstantDeathBehaviorModuleData &that)
{
	InstantDeathBehaviorModuleData value(that);
}
