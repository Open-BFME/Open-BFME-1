// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: UpgradeSoundSelectorClientBehaviorModuleData default ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class UpgradeSoundSelectorClientBehaviorModuleData
{
public:
	UpgradeSoundSelectorClientBehaviorModuleData();
	virtual ~UpgradeSoundSelectorClientBehaviorModuleData();

private:
	unsigned int m_gap4;
	unsigned int m_08;
	unsigned int m_0c;
	unsigned int m_10;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( UpgradeSoundSelectorClientBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( UpgradeSoundSelectorClientBehaviorModuleData )
};

// ??0UpgradeSoundSelectorClientBehaviorModuleData@@QAE@XZ
UpgradeSoundSelectorClientBehaviorModuleData::UpgradeSoundSelectorClientBehaviorModuleData()
{
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
}