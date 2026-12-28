// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DestroyEnvironmentUpdateModuleData default ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class DestroyEnvironmentUpdateModuleData
{
public:
	DestroyEnvironmentUpdateModuleData();
	virtual ~DestroyEnvironmentUpdateModuleData();

private:
	unsigned int m_gap4;
	unsigned int m_08;
	unsigned int m_0c;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DestroyEnvironmentUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DestroyEnvironmentUpdateModuleData )
};

// ??0DestroyEnvironmentUpdateModuleData@@QAE@XZ
DestroyEnvironmentUpdateModuleData::DestroyEnvironmentUpdateModuleData()
{
	m_08 = 0;
	m_0c = 100;
}