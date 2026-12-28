// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SupplyCenterDockUpdateModuleData ctor.
// Base size 0x10; then float@10, int@14=-1, float@18.

#include "../../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DockUpdate.h
class DockUpdateModuleData
{
public:
	DockUpdateModuleData();
	virtual ~DockUpdateModuleData();

private:
	unsigned char m_pad[0x0c];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DockUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DockUpdateModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyCenterDockUpdate.h
class SupplyCenterDockUpdateModuleData : public DockUpdateModuleData
{
public:
	SupplyCenterDockUpdateModuleData();
	virtual ~SupplyCenterDockUpdateModuleData();

private:
	float m_valueMultiplier;
	int m_bonusScience;
	float m_bonusScienceMultiplier;
};

// ??0SupplyCenterDockUpdateModuleData@@QAE@XZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in SupplyCenterDockUpdateModuleDataDestructor.cpp.
inline __declspec(noinline) SupplyCenterDockUpdateModuleData::SupplyCenterDockUpdateModuleData()
{
	m_valueMultiplier = 1.0f;
	m_bonusScienceMultiplier = 1.0f;
	m_bonusScience = -1;
}

struct ForceSupplyCenterDockUpdateModuleDataSupplyCenterDockUpdateModuleDataTag {};
inline void *operator new(unsigned int, void *memory, ForceSupplyCenterDockUpdateModuleDataSupplyCenterDockUpdateModuleDataTag *)
{
	return memory;
}

// ?forceSupplyCenterDockUpdateModuleDataSupplyCenterDockUpdateModuleData@@YAXPAX@Z absent-from-retail
void forceSupplyCenterDockUpdateModuleDataSupplyCenterDockUpdateModuleData(void *memory)
{
	new (memory, (ForceSupplyCenterDockUpdateModuleDataSupplyCenterDockUpdateModuleDataTag *)0) SupplyCenterDockUpdateModuleData();
}
