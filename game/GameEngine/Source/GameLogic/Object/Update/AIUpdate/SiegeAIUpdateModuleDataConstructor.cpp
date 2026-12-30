// cl: /DNDEBUG /MD /EHsc

// SiegeAIUpdateModuleData's constructor, retail 0x002C52E0. Eighteen bytes: the
// base's constructor and then this class's own vftable pointer, nothing else.
//
// The name used to sit on 0x00852130, which is INI::initFromINIMultiProc - a
// seventy-nine byte function that clears two sixteen-entry tables and is not a
// module-data constructor at all. It was one of seven names aliased onto those
// bytes; that claim is retracted here.

#include "../../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_002c5460@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

// 0x0027EAE0 (via ILT 0x00048A3B) is ??0AIUpdateInterfaceModuleData@@QAE@XZ
// (and 10 identical module-data ctors).
class AIUpdateInterfaceModuleData
{
public:
	AIUpdateInterfaceModuleData();

	virtual void moduleDataSlot00() = 0;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( AIUpdateInterfaceModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( AIUpdateInterfaceModuleData )
};

class SiegeAIUpdateModuleData : public AIUpdateInterfaceModuleData
{
public:
	SiegeAIUpdateModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, AIUpdateInterfaceModuleData, "??_GGen_dtor_002c5460@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleDataSlot04, AIUpdateInterfaceModuleData, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )
};

SiegeAIUpdateModuleData::SiegeAIUpdateModuleData()
{
}
