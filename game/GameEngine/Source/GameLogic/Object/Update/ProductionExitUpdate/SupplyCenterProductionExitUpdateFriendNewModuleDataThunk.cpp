// cl: /DNDEBUG /MD /GX- /O2 /Ob2


class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

#include "../../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyCenterProductionExitUpdate.h
class SupplyCenterProductionExitUpdateModuleData
{
public:
	SupplyCenterProductionExitUpdateModuleData();
	virtual ~SupplyCenterProductionExitUpdateModuleData();

private:
	int m_pad;
	int m0, m1, m2, m3, m4, m5;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SupplyCenterProductionExitUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SupplyCenterProductionExitUpdateModuleData )
};

class MultiIniFieldParse;

// Retail's module-data factories reach INI through initFromINIMultiProc
// (0x00852130), which takes the class's buildFieldParse proc; the
// FieldParse-table overload this TU used to name lives at 0x008520A0.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

extern "C" void __cdecl SupplyCenterProductionExitUpdateFieldParse(MultiIniFieldParse &parse);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyCenterProductionExitUpdate.h
class SupplyCenterProductionExitUpdate
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

SupplyCenterProductionExitUpdateModuleData::SupplyCenterProductionExitUpdateModuleData()
	: m0(0), m1(0), m2(0), m3(0), m4(0), m5(0)
{
}

ModuleData *SupplyCenterProductionExitUpdate::friend_newModuleData(INI *ini)
{
	SupplyCenterProductionExitUpdateModuleData *data = new SupplyCenterProductionExitUpdateModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, &SupplyCenterProductionExitUpdateFieldParse);
	return (ModuleData *)data;
}
