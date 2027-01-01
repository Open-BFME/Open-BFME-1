// cl: /DNDEBUG /MD /EHsc

// DeflectSpecialPowerModuleData's constructor, retail 0x0025A600. Eighteen bytes: the
// base's constructor and then this class's own vftable pointer, nothing else.
//
// The name used to sit on 0x00852130, which is INI::initFromINIMultiProc - a
// seventy-nine byte function that clears two sixteen-entry tables and is not a
// module-data constructor at all. It was one of seven names aliased onto those
// bytes; that claim is retracted here.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??0WeaponModeSpecialPowerUpdateModuleDataBase@@QAE@XZ" )() throw( ... );
extern "C" void __identifier( "??_GDeflectSpecialPowerModuleData@@UAEPAXI@Z" )() throw( ... );

// Retail calls the constructor body named here.
class __declspec( novtable ) DeflectSpecialPowerFoldedBase
{
public:
	__forceinline DeflectSpecialPowerFoldedBase()
	{
		union { void (*symbol)(); void (DeflectSpecialPowerFoldedBase::*member)(); } call;
		call.symbol = &__identifier( "??0WeaponModeSpecialPowerUpdateModuleDataBase@@QAE@XZ" );
		(this->*call.member)();
	}

	virtual void moduleDataSlot00() = 0;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DeflectSpecialPowerFoldedBase )
	BFME_MODULE_DATA_OWN_SLOTS( DeflectSpecialPowerFoldedBase )
};

class DeflectSpecialPowerModuleData : public DeflectSpecialPowerFoldedBase
{
public:
	DeflectSpecialPowerModuleData();

public:
	BFME_TABLE_SLOT( moduleDataSlot00, DeflectSpecialPowerFoldedBase, "??_GDeflectSpecialPowerModuleData@@UAEPAXI@Z" )
};

DeflectSpecialPowerModuleData::DeflectSpecialPowerModuleData()
{
}
