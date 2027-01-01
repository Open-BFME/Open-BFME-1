// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: LevelUpUpgrade::friend_newModuleData
// Retail: new(0x78); sub-ctor at +8; outer vtbl; dword +0x70/+0x74 = 0.

class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

extern "C" void __identifier( "??0ArmorUpgradeModuleData@@QAE@XZ" )() throw( ... );

// Retail calls the constructor body named here.
class UpgradeModuleDataSub
{
public:
	__forceinline void construct()
	{
		union { void (*symbol)(); void (UpgradeModuleDataSub::*member)(); } call;
		call.symbol = &__identifier( "??0ArmorUpgradeModuleData@@QAE@XZ" );
		(this->*call.member)();
	}

private:
	char opaque[0x68];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_0012b290@@UAEPAXI@Z" )() throw( ... );

class LevelUpUpgradeModuleData
{
public:
	LevelUpUpgradeModuleData()
	{
		m_extra0 = 0;
		m_extra1 = 0;
	}
	BFME_TABLE_SLOT( moduleDataSlot00, LevelUpUpgradeModuleData, "??_GGen_dtor_0012b290@@UAEPAXI@Z" )

private:
	int m_pad;
	char m_sub_space[0x68];
	unsigned int m_extra0;
	unsigned int m_extra1;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( LevelUpUpgradeModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( LevelUpUpgradeModuleData )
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

// The jump to Rva002D5EE0::buildFieldParse, whose address retail passes.
extern "C" void __identifier( "?j_0001cff8@@YAXXZ" )() throw( ... );

class LevelUpUpgrade
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@LevelUpUpgrade@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *LevelUpUpgrade::friend_newModuleData(INI *ini)
{
	LevelUpUpgradeModuleData *data =
		(LevelUpUpgradeModuleData *)operator new(0x78);
	if (data)
	{
		UpgradeModuleDataSub *sub =
			(UpgradeModuleDataSub *)((char *)data + 8);
		sub->construct();
		data->LevelUpUpgradeModuleData::LevelUpUpgradeModuleData();
	}
	else
		data = 0;
	if (ini)
		ini->initFromINIMultiProc(data,
			(void (__cdecl *)(MultiIniFieldParse &))&__identifier( "?j_0001cff8@@YAXXZ" ));
	return (ModuleData *)data;
}
