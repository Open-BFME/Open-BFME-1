// cl: /DNDEBUG /MD /EHsc

// HordeGarrisonContainModuleData's constructor, retail 0x0024D190. Eighteen bytes: the
// base's constructor and then this class's own vftable pointer, nothing else.
//
// The name used to sit on 0x00852130, which is INI::initFromINIMultiProc - a
// seventy-nine byte function that clears two sixteen-entry tables and is not a
// module-data constructor at all. It was one of seven names aliased onto those
// bytes; that claim is retracted here.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??0HordeSiegeEngineContainModuleDataBase@@QAE@XZ" )() throw( ... );
extern "C" void __identifier( "??_GHordeGarrisonContainModuleData@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

// Retail folds this base constructor with the matched one named here.
class __declspec( novtable ) HordeGarrisonContainFoldedBase
{
public:
	__forceinline HordeGarrisonContainFoldedBase()
	{
		union { void (*symbol)(); void (HordeGarrisonContainFoldedBase::*member)(); } call;
		call.symbol = &__identifier( "??0HordeSiegeEngineContainModuleDataBase@@QAE@XZ" );
		(this->*call.member)();
	}

	virtual void moduleDataSlot00() = 0;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeGarrisonContainFoldedBase )
	BFME_MODULE_DATA_OWN_SLOTS( HordeGarrisonContainFoldedBase )
};

class HordeGarrisonContainModuleData : public HordeGarrisonContainFoldedBase
{
public:
	HordeGarrisonContainModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, HordeGarrisonContainFoldedBase, "??_GHordeGarrisonContainModuleData@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeGarrisonContainFoldedBase, "?m@Gen_00115f10@@QAE_NXZ" )
};

HordeGarrisonContainModuleData::HordeGarrisonContainModuleData()
{
}
