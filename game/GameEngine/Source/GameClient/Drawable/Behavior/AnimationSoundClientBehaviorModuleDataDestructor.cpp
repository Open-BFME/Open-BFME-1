// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: AnimationSoundClientBehaviorModuleData dtor. PropagandaTower SEH pattern.

class AnimationSoundClientBehaviorModuleDataMember
{
public:
	~AnimationSoundClientBehaviorModuleDataMember();
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class AnimationSoundClientBehaviorModuleDataBase
{
public:
	virtual ~AnimationSoundClientBehaviorModuleDataBase() {}
private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( AnimationSoundClientBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( AnimationSoundClientBehaviorModuleDataBase )
};

class __declspec(novtable) AnimationSoundClientBehaviorModuleData : public AnimationSoundClientBehaviorModuleDataBase
{
public:
	virtual ~AnimationSoundClientBehaviorModuleData();
private:
	AnimationSoundClientBehaviorModuleDataMember m_member;
};

// ??1AnimationSoundClientBehaviorModuleData@@UAE@XZ
AnimationSoundClientBehaviorModuleData::~AnimationSoundClientBehaviorModuleData()
{
}
