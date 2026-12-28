// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyWarehouseCripplingBehavior.h
// Slot zero of the dedicated table 0x00CA7048 is this class's scalar deleting
// destructor (ILT 0x0000D10C -> 0x0020D8F0): the module data's virtual
// destructor, as in BFME2-Rebuild's ModuleData-derived declaration.
class SupplyWarehouseCripplingBehaviorModuleData
{
	unsigned int m_padding;
	unsigned int m_first;
	unsigned int m_second;
	unsigned int m_third;

public:
	SupplyWarehouseCripplingBehaviorModuleData( void );
	virtual ~SupplyWarehouseCripplingBehaviorModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SupplyWarehouseCripplingBehaviorModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SupplyWarehouseCripplingBehaviorModuleData )
};

SupplyWarehouseCripplingBehaviorModuleData::SupplyWarehouseCripplingBehaviorModuleData( void )
{
	m_first = 0;
	m_second = 0;
	m_third = 0;
}
