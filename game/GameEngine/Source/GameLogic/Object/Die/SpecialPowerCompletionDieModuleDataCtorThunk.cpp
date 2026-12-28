// cl: /DNDEBUG /MD /EHsc

// An intermediate DieModuleData base whose constructor is inlined -- it stores
// its own vptr at 0x00 and constructs the member at 0x08 through an out-of-line
// call, resolved by the existing pin for ??0InstantDeathDieMuxData@@QAE@XZ at
// 0x000071E4. This class then overwrites the vptr with its own and zeroes 0x34.
//
// ModuleData needs a declared destructor: without one MSVC emits no EH frame,
// because a throw out of the member's constructor would have nothing to unwind.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_00125660@@UAEPAXI@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
	virtual void moduleDataSlot00() = 0;
	~ModuleData();

	int m_moduleTagNameKey;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class InstantDeathDieMuxData
{
public:
	InstantDeathDieMuxData();
	~InstantDeathDieMuxData();

private:
	unsigned char m_body[0x2c];				///< 0x08 .. 0x34
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleData : public ModuleData
{
public:
	DieModuleData() {}


	InstantDeathDieMuxData m_mux;			///< 0x08
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerCompletionDie.h
class SpecialPowerCompletionDieModuleData : public DieModuleData
{
public:
	SpecialPowerCompletionDieModuleData();


	int m_34;								///< 0x34

public:
	BFME_TABLE_SLOT( moduleDataSlot00, ModuleData, "??_GGen_dtor_00125660@@UAEPAXI@Z" )
};

// ??0SpecialPowerCompletionDieModuleData@@QAE@XZ
SpecialPowerCompletionDieModuleData::SpecialPowerCompletionDieModuleData()
	: m_34( 0 )
{
}
