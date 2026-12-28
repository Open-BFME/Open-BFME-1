// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: lift ModuleData dtor MASM dump to clean C++.
// Retail SEH dtor stores the derived vftable at entry, destroys two adjacent
// 4-byte string members at this+0x1C then this+0x18 (reverse declaration
// order), then stores the base vftable. Member names are inferred from the
// byte evidence (8 base bytes + four ints + two strings).

#include "ascii_string.h"

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
	virtual ~ModuleData() {}
	unsigned int m_moduleTagNameKey;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleData : public ModuleData
{
public:
	virtual ~DieModuleData();

private:
	int m_field08;
	int m_field0c;
	int m_field10;
	int m_field14;
	AsciiString m_deathName;
	AsciiString m_deathSound;
};

// ??1DieModuleData@@UAE@XZ
DieModuleData::~DieModuleData()
{
}
