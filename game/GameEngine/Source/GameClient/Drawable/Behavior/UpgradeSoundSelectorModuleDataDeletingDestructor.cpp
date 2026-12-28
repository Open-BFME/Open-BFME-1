// cl: /DNDEBUG /MD /EHsc
//
// Retail's UpgradeSoundSelectorClientBehaviorModuleData vtable at 0x01115A38
// names this scalar deleting destructor in slot zero. Its call target is the
// independently matched destructor body at 0x00608F80.

class UpgradeSoundSelectorClientBehaviorModuleDataMember
{
public:
	~UpgradeSoundSelectorClientBehaviorModuleDataMember();
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class UpgradeSoundSelectorClientBehaviorModuleDataBase
{
public:
	virtual ~UpgradeSoundSelectorClientBehaviorModuleDataBase() {}
private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( UpgradeSoundSelectorClientBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( UpgradeSoundSelectorClientBehaviorModuleDataBase )
};

class UpgradeSoundSelectorClientBehaviorModuleData
	: public UpgradeSoundSelectorClientBehaviorModuleDataBase
{
public:
	virtual ~UpgradeSoundSelectorClientBehaviorModuleData();
private:
	UpgradeSoundSelectorClientBehaviorModuleDataMember m_member;
};

// ~UpgradeSoundSelectorClientBehaviorModuleData is matched out of line (UpgradeSoundSelectorClientBehaviorModuleDataDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceUpgradeSoundSelectorClientBehaviorModuleDataDeletingDestructorCopy(const UpgradeSoundSelectorClientBehaviorModuleData &that)
{
	UpgradeSoundSelectorClientBehaviorModuleData value(that);
}
