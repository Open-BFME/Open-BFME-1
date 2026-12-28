// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: ArmorUpgrade::friend_newModuleData
// Retail: new(0x78); sub at +8; vtbl; bytes +0x70/+0x71=0; dword +0x74=3.

class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class UpgradeModuleDataSub
{
public:
	UpgradeModuleDataSub();

private:
	char opaque[0x68];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_0012ae90@@UAEPAXI@Z" )() throw( ... );

class ArmorUpgradeModuleData
{
public:
	ArmorUpgradeModuleData()
	{
		m_killArmorUpgrade = 0;
		m_ignoreArmorUpgrade = 0;
		m_74 = 3;
	}
	BFME_TABLE_SLOT( moduleDataSlot00, ArmorUpgradeModuleData, "??_GGen_dtor_0012ae90@@UAEPAXI@Z" )

private:
	int m_pad;
	char m_sub_space[0x68];
	unsigned char m_killArmorUpgrade;
	unsigned char m_ignoreArmorUpgrade;
	unsigned char m_pad72;
	unsigned char m_pad73;
	unsigned int m_74;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ArmorUpgradeModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ArmorUpgradeModuleData )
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

extern "C" void __cdecl ArmorUpgradeFieldParse(MultiIniFieldParse &parse);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ArmorUpgrade.h
class ArmorUpgrade
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@ArmorUpgrade@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *ArmorUpgrade::friend_newModuleData(INI *ini)
{
	ArmorUpgradeModuleData *data =
		(ArmorUpgradeModuleData *)operator new(0x78);
	if (data)
	{
		UpgradeModuleDataSub *sub =
			(UpgradeModuleDataSub *)((char *)data + 8);
		sub->UpgradeModuleDataSub::UpgradeModuleDataSub();
		data->ArmorUpgradeModuleData::ArmorUpgradeModuleData();
	}
	else
		data = 0;
	if (ini)
		ini->initFromINIMultiProc(data, &ArmorUpgradeFieldParse);
	return (ModuleData *)data;
}
