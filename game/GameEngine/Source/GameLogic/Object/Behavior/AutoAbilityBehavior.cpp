// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: AutoAbilityBehaviorModuleData default ctor.
// This constructor also emits the public scalar-deleting destructor at
// 0x001ED860 (30 bytes), selected by vtable 0x010A1A70 slot zero via
// ILT 0x0002775F. Keep that wrapper here: a separate default-construction
// forcing TU otherwise emits a competing, vptr-only default constructor.


// ??1AutoAbilityBehaviorModuleData@@UAE@XZ is pinned at ILT 0x00003C51, the 5-byte row ?j_00003c51@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??1AutoAbilityBehaviorModuleData@@UAE@XZ=?j_00003c51@@YAXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class AutoAbilityBehaviorModuleData
{
public:
	AutoAbilityBehaviorModuleData();
	virtual ~AutoAbilityBehaviorModuleData();

private:
	unsigned int m_gap4;
	unsigned int m_08;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( AutoAbilityBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( AutoAbilityBehaviorModuleData )
};

// ??0AutoAbilityBehaviorModuleData@@QAE@XZ
AutoAbilityBehaviorModuleData::AutoAbilityBehaviorModuleData()
{
	m_08 = 0;
}