// cl: /DNDEBUG /MD /GX- /O2 /Ob2


class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

// Retail constructs this at this+8 after installing the outer vtable.
class UpgradeModuleDataSub
{
public:
	UpgradeModuleDataSub();

private:
	char opaque[0x68];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_0012a8b0@@UAEPAXI@Z" )() throw( ... );

class StealthUpgradeModuleData
{
public:
	StealthUpgradeModuleData() {}
	BFME_TABLE_SLOT( moduleDataSlot00, StealthUpgradeModuleData, "??_GGen_dtor_0012a8b0@@UAEPAXI@Z" )

private:
	int m_pad;
	UpgradeModuleDataSub m_sub;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( StealthUpgradeModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( StealthUpgradeModuleData )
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

extern "C" void __cdecl StealthUpgradeFieldParse(MultiIniFieldParse &parse);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StealthUpgrade.h
class StealthUpgrade
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@StealthUpgrade@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *StealthUpgrade::friend_newModuleData(INI *ini)
{
	StealthUpgradeModuleData *data = new StealthUpgradeModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, &StealthUpgradeFieldParse);
	return (ModuleData *)data;
}
