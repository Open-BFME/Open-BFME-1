// cl: /O2 /Ob0

#include "../../../../../Include/Common/bfme_module_data_slots.h"

class MonsterDockUpdateModuleData
{
public:
	virtual ~MonsterDockUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( MonsterDockUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( MonsterDockUpdateModuleData )
};

// ~MonsterDockUpdateModuleData is matched out of line (MonsterDockUpdateModuleDataCtorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceMonsterDockUpdateModuleDataDeletingDestructorCopy(const MonsterDockUpdateModuleData &that)
{
	MonsterDockUpdateModuleData value(that);
}
