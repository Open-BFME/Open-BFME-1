// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: StopSpecialPowerModuleData ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SpecialPowerModuleData
{
public:
	SpecialPowerModuleData() {}
	virtual ~SpecialPowerModuleData();						///< 0x00258730
private:
	unsigned char m_base[524];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialPowerModuleData )
};

class ModuleDataBase_StopSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	ModuleDataBase_StopSpecialPowerModuleData();
// Nothing defines this name; its pin is the five-byte ILT ?j_00015c44@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base constructor body the
// retail call encodes, so bind it there.
#pragma comment(linker, "/alternatename:??0ModuleDataBase_StopSpecialPowerModuleData@@QAE@XZ=?j_00015c44@@YAXXZ")
};

class StopSpecialPowerModuleData : public ModuleDataBase_StopSpecialPowerModuleData
{
public:
	StopSpecialPowerModuleData();
	// The destructor is implicit: retail's, 0x0026B610, reached from
	// slot 0 of the vtable 0x010B82F0, is a bare jump to ~SpecialPowerModuleData.
private:
	unsigned int m_zero;
};

// ??0StopSpecialPowerModuleData@@QAE@XZ
StopSpecialPowerModuleData::StopSpecialPowerModuleData()
	: ModuleDataBase_StopSpecialPowerModuleData()
{
	m_zero = 0;
}
