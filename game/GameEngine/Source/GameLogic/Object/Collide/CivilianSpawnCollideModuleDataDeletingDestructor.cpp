// cl: /DNDEBUG /MD /EHsc

// Open-BFME: CivilianSpawnCollideModuleData scalar-deleting destructor at
// retail 0x00217590 (30 bytes).  The matched module-data constructor at
// 0x00217360, complete destructor at 0x002175C0, and the named
// CivilianSpawnCollide module-data factory establish this class identity.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) ModuleData
{
public:
	virtual ~ModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class CivilianSpawnCollideModuleData : public ModuleData
{
public:
	virtual ~CivilianSpawnCollideModuleData();
};

// ~CivilianSpawnCollideModuleData is matched out of line (CivilianSpawnCollideModuleDataCtorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceCivilianSpawnCollideModuleDataDeletingDestructorCopy(const CivilianSpawnCollideModuleData &that)
{
	CivilianSpawnCollideModuleData value(that);
}

void Force_CivilianSpawnCollideModuleData_Deleting_Destructor(
	CivilianSpawnCollideModuleData *value)
{
	delete value;
}
