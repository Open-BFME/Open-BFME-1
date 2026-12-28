// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: ModelConditionSoundSelectorClientBehaviorModuleData lifecycle.


// ??1ModelConditionSoundSelectorClientBehaviorModuleDataMember@@QAE@XZ is pinned at ILT 0x000241AE, the 5-byte row ?j_000241ae@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??1ModelConditionSoundSelectorClientBehaviorModuleDataMember@@QAE@XZ=?j_000241ae@@YAXXZ")
class ModelConditionSoundSelectorClientBehaviorModuleDataMember
{
public:
	~ModelConditionSoundSelectorClientBehaviorModuleDataMember();

	unsigned int m_00;
	unsigned int m_04;
	unsigned int m_08;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModelConditionSoundSelectorClientBehaviorModuleDataBase
{
public:
	virtual ~ModelConditionSoundSelectorClientBehaviorModuleDataBase() {}

private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModelConditionSoundSelectorClientBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ModelConditionSoundSelectorClientBehaviorModuleDataBase )
};

class ModelConditionSoundSelectorClientBehaviorModuleData : public ModelConditionSoundSelectorClientBehaviorModuleDataBase
{
public:
	ModelConditionSoundSelectorClientBehaviorModuleData();
	virtual ~ModelConditionSoundSelectorClientBehaviorModuleData();

private:
	ModelConditionSoundSelectorClientBehaviorModuleDataMember m_member;
};

// ??0ModelConditionSoundSelectorClientBehaviorModuleData@@QAE@XZ
ModelConditionSoundSelectorClientBehaviorModuleData::ModelConditionSoundSelectorClientBehaviorModuleData()
{
	m_member.m_00 = 0;
	m_member.m_04 = 0;
	m_member.m_08 = 0;
}

class __declspec(novtable) ModelConditionSoundSelectorClientBehaviorModuleData;

// ??1ModelConditionSoundSelectorClientBehaviorModuleData@@UAE@XZ
ModelConditionSoundSelectorClientBehaviorModuleData::~ModelConditionSoundSelectorClientBehaviorModuleData()
{
}
