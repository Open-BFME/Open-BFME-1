// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

class BaseModuleData
{
public:
	BaseModuleData();
	virtual ~BaseModuleData();

private:
	unsigned char m_pad[0x60];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( BaseModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( BaseModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/TensileFormationUpdate.h
class TensileFormationUpdateModuleData : public BaseModuleData
{
public:
	TensileFormationUpdateModuleData();
	virtual ~TensileFormationUpdateModuleData();

private:
	unsigned int m_64;
	unsigned int m_68;
	unsigned int m_6c;

public:
	BFME_TABLE_SLOT( moduleDataSlot04, BaseModuleData, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )
};

// ??0TensileFormationUpdateModuleData@@QAE@XZ
TensileFormationUpdateModuleData::TensileFormationUpdateModuleData()
{
	m_64 = 0;
	m_68 = 0;
	m_6c = 0;
}
