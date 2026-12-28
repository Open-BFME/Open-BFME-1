// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: empty virtual dtor emits mov [ecx], vtbl; ret (7B).
// No base class: inheritance would emit jmp to base dtor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/OCLUpdate.h
class OCLUpdateModuleData
{
public:
	virtual ~OCLUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( OCLUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( OCLUpdateModuleData )
};

// ??1OCLUpdateModuleData@@UAE@XZ
OCLUpdateModuleData::~OCLUpdateModuleData()
{
}
