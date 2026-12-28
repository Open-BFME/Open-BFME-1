// cl: /DNDEBUG /MD /EHsc

// No intermediate class here: retail stores exactly one vtable, this class's
// own, and then constructs the member at 0x08 through an out-of-line call
// resolved by the pin for ??0InstantDeathDieMuxData@@QAE@XZ at 0x000071E4.
//
// ModuleData needs a declared destructor: without one MSVC emits no EH frame,
// because a throw out of the member's constructor would have nothing to unwind.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_001253d0@@UAEPAXI@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
	virtual void moduleDataSlot00() = 0;
	~ModuleData();

	int m_04;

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
	unsigned char m_body[0x2c];
};

class KeepObjectDieModuleData : public ModuleData
{
public:
	KeepObjectDieModuleData();


	InstantDeathDieMuxData m_mux;			///< 0x08

public:
	BFME_TABLE_SLOT( moduleDataSlot00, ModuleData, "??_GGen_dtor_001253d0@@UAEPAXI@Z" )
};

// ??0KeepObjectDieModuleData@@QAE@XZ
KeepObjectDieModuleData::KeepObjectDieModuleData()
{
}
