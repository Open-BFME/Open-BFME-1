// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SiegeDockingBehaviorModuleData default ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SiegeDockingBehaviorModuleData
{
public:
	SiegeDockingBehaviorModuleData();
	virtual ~SiegeDockingBehaviorModuleData();

private:
	unsigned int m_gap4;
	unsigned int m_08;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SiegeDockingBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SiegeDockingBehaviorModuleData )
};

// ??0SiegeDockingBehaviorModuleData@@QAE@XZ
SiegeDockingBehaviorModuleData::SiegeDockingBehaviorModuleData()
{
	m_08 = 0;
}