// cl: /DNDEBUG /MD /EHsc
//
// Retail's ModelConditionSoundSelectorClientBehaviorModuleData vtable at
// 0x011157C0 names this scalar deleting destructor in slot zero. Its call
// target is the independently matched destructor body at 0x00607710.

class ModelConditionSoundSelectorClientBehaviorModuleDataMember
{
public:
	~ModelConditionSoundSelectorClientBehaviorModuleDataMember();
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

class ModelConditionSoundSelectorClientBehaviorModuleData
	: public ModelConditionSoundSelectorClientBehaviorModuleDataBase
{
public:
	virtual ~ModelConditionSoundSelectorClientBehaviorModuleData();
private:
	ModelConditionSoundSelectorClientBehaviorModuleDataMember m_member;
};

// ~ModelConditionSoundSelectorClientBehaviorModuleData is matched out of line (ModelConditionSoundSelector.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceModelConditionSoundSelectorClientBehaviorModuleDataDeletingDestructorCopy(const ModelConditionSoundSelectorClientBehaviorModuleData &that)
{
	ModelConditionSoundSelectorClientBehaviorModuleData value(that);
}
