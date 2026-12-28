// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: DefectorSpecialPowerModuleData ctor.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class SpecialPowerModuleData
{
public:
	virtual ~SpecialPowerModuleData(); // retail 0x00258730

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialPowerModuleData )
};

class ModuleDataBase_DefectorSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	ModuleDataBase_DefectorSpecialPowerModuleData();
// Nothing defines this name; its pin is the five-byte ILT ?j_00015c44@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base constructor body the
// retail call encodes, so bind it there.
#pragma comment(linker, "/alternatename:??0ModuleDataBase_DefectorSpecialPowerModuleData@@QAE@XZ=?j_00015c44@@YAXXZ")
private:
	unsigned char m_base[524];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DefectorSpecialPower.h
class DefectorSpecialPowerModuleData : public ModuleDataBase_DefectorSpecialPowerModuleData
{
public:
	DefectorSpecialPowerModuleData();
	// Implicit destructor 0x0025A170: a jump to the base destructor 0x00258730.
private:
	unsigned int m_field;
};

// ??0DefectorSpecialPowerModuleData@@QAE@XZ
DefectorSpecialPowerModuleData::DefectorSpecialPowerModuleData()
	: ModuleDataBase_DefectorSpecialPowerModuleData()
{
	m_field = 0;
}
