// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SquishCollideModuleData constructor lifted from retail.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SquishCollideModuleData
{
public:
	SquishCollideModuleData();
	virtual ~SquishCollideModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SquishCollideModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SquishCollideModuleData )
};

// ??0SquishCollideModuleData@@QAE@XZ
SquishCollideModuleData::SquishCollideModuleData()
{
}
