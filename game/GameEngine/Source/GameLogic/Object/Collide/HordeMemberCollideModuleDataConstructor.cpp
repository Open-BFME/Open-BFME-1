// cl: /DNDEBUG /MD /EHsc

// HordeMemberCollideModuleData's constructor, retail 0x00216790. Nine bytes:
// no base constructor call, no members, just this class's own vftable pointer
// at +0x00. The base's word at +0x04 is left alone, which is what an implicit
// base constructor looks like.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec( novtable ) HordeMemberCollideModuleDataBase
{
public:
	virtual ~HordeMemberCollideModuleDataBase();

private:
	unsigned char m_unmodelled_04[4];
};

class HordeMemberCollideModuleData : public HordeMemberCollideModuleDataBase
{
public:
	HordeMemberCollideModuleData();

public:
	virtual ~HordeMemberCollideModuleData();
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeMemberCollideModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( HordeMemberCollideModuleData )
};

HordeMemberCollideModuleData::HordeMemberCollideModuleData()
{
}
