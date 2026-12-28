// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DelayedLuaEventUpdateModuleData constructor lifted from retail.

#include "../../../Include/Common/bfme_module_data_slots.h"

class DelayedLuaEventUpdateModuleData
{
public:
	DelayedLuaEventUpdateModuleData();
	virtual ~DelayedLuaEventUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DelayedLuaEventUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DelayedLuaEventUpdateModuleData )
};

// ??0DelayedLuaEventUpdateModuleData@@QAE@XZ
DelayedLuaEventUpdateModuleData::DelayedLuaEventUpdateModuleData()
{
}
