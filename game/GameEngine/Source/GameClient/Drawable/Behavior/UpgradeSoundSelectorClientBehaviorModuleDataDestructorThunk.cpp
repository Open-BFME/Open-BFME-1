// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: UpgradeSoundSelectorClientBehaviorModuleData dtor. PropagandaTower SEH pattern.


// ??1UpgradeSoundSelectorClientBehaviorModuleDataMember@@QAE@XZ is pinned at ILT 0x0001EA97, the 5-byte row ?j_0001ea97@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??1UpgradeSoundSelectorClientBehaviorModuleDataMember@@QAE@XZ=?j_0001ea97@@YAXXZ")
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

class __declspec(novtable) UpgradeSoundSelectorClientBehaviorModuleData : public UpgradeSoundSelectorClientBehaviorModuleDataBase
{
public:
	virtual ~UpgradeSoundSelectorClientBehaviorModuleData();
private:
	UpgradeSoundSelectorClientBehaviorModuleDataMember m_member;
};

// ??1UpgradeSoundSelectorClientBehaviorModuleData@@UAE@XZ
UpgradeSoundSelectorClientBehaviorModuleData::~UpgradeSoundSelectorClientBehaviorModuleData()
{
}
