// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: clean C++ lift of the retail module-data destructor.

#include <vector>

class EmotionTrackerUpdateName
{
public:
	~EmotionTrackerUpdateName();

private:
	char *m_data;
};

class EmotionTrackerUpdateEntry
{
public:
	~EmotionTrackerUpdateEntry();
};

extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class __declspec(novtable) UpdateModuleDataView
{
public:
	virtual ~UpdateModuleDataView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }

private:
	unsigned char m_data[12];

};

class EmotionTrackerUpdateModuleData : public UpdateModuleDataView
{
public:
	virtual ~EmotionTrackerUpdateModuleData();
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( EmotionTrackerUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( EmotionTrackerUpdateModuleData )

private:
	EmotionTrackerUpdateName m_name0;
	EmotionTrackerUpdateName m_name1;
	EmotionTrackerUpdateName m_name2;
	EmotionTrackerUpdateName m_name3;
	unsigned char m_data[16];
	std::vector<EmotionTrackerUpdateEntry *> m_entries;
};

// ??1EmotionTrackerUpdateModuleData@@UAE@XZ
EmotionTrackerUpdateModuleData::~EmotionTrackerUpdateModuleData()
{
	for (std::vector<EmotionTrackerUpdateEntry *>::iterator it = m_entries.begin(); it != m_entries.end(); ++it) {
		delete *it;
	}
}
