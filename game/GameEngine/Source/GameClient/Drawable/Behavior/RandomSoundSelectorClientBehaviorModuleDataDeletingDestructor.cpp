// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: RandomSoundSelectorClientBehaviorModuleData scalar-deleting
// destructor at retail RVA 0x0012BDA0 (30 bytes). The matched constructor at
// 0x0012BCC0, factory at 0x0012BE60, and matched complete destructor at
// 0x0012BDD0 establish the class. This wrapper calls the destructor through
// ILT 0x0002D84E before operator delete.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) ModuleData
{
public:
	virtual ~ModuleData();
private:
	unsigned int m_moduleTagNameKey;
public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class RandomSoundSelectorClientBehaviorModuleData : public ModuleData
{
public:
	virtual ~RandomSoundSelectorClientBehaviorModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002d84e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1RandomSoundSelectorClientBehaviorModuleData@@UAE@XZ=?j_0002d84e@@YAXXZ")
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceRandomSoundSelectorClientBehaviorModuleDataDeletingDestructor(const RandomSoundSelectorClientBehaviorModuleData &that)
{
	RandomSoundSelectorClientBehaviorModuleData value(that);
}
