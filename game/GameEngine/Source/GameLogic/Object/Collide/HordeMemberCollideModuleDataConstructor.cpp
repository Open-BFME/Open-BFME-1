// cl: /DNDEBUG /MD /EHsc

// HordeMemberCollideModuleData's constructor, retail 0x00216790. Nine bytes:
// no base constructor call, no members, just this class's own vftable pointer
// at +0x00. The base's word at +0x04 is left alone, which is what an implicit
// base constructor looks like.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GHordeMemberCollideModuleData@@UAEPAXI@Z" )() throw( ... );

class HordeMemberCollideModuleDataBase
{
public:
	virtual void moduleDataSlot00() = 0;

private:
	unsigned char m_unmodelled_04[4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeMemberCollideModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( HordeMemberCollideModuleDataBase )
};

class HordeMemberCollideModuleData : public HordeMemberCollideModuleDataBase
{
public:
	HordeMemberCollideModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, HordeMemberCollideModuleDataBase, "??_GHordeMemberCollideModuleData@@UAEPAXI@Z" )
};

HordeMemberCollideModuleData::HordeMemberCollideModuleData()
{
}
