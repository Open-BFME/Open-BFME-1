// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: LocomotorSetUpgrade::friend_newModuleData
// Retail: new(0x74); sub-ctor at +8; outer vtbl; byte +0x70 = 0.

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
extern "C" void __identifier( "??_GGen_dtor_0012b3a0@@UAEPAXI@Z" )() throw( ... );

class LocomotorSetUpgradeModuleData
{
public:
	LocomotorSetUpgradeModuleData()
	{
		m_flag = 0;
	}
	BFME_TABLE_SLOT( moduleDataSlot00, LocomotorSetUpgradeModuleData, "??_GGen_dtor_0012b3a0@@UAEPAXI@Z" )

private:
	int m_pad;
	char m_sub_space[0x68];
	unsigned char m_flag;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( LocomotorSetUpgradeModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( LocomotorSetUpgradeModuleData )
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

// The jump to Rva001246A0::buildFieldParse, whose address retail passes.
extern "C" void __identifier( "?j_0004a30e@@YAXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/LocomotorSetUpgrade.h
class LocomotorSetUpgrade
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@LocomotorSetUpgrade@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *LocomotorSetUpgrade::friend_newModuleData(INI *ini)
{
	LocomotorSetUpgradeModuleData *data =
		(LocomotorSetUpgradeModuleData *)operator new(0x74);
	if (data)
	{
		UpgradeModuleDataSub *sub =
			(UpgradeModuleDataSub *)((char *)data + 8);
		sub->construct();
		data->LocomotorSetUpgradeModuleData::LocomotorSetUpgradeModuleData();
	}
	else
		data = 0;
	if (ini)
		ini->initFromINIMultiProc(data,
			(void (__cdecl *)(MultiIniFieldParse &))&__identifier( "?j_0004a30e@@YAXXZ" ));
	return (ModuleData *)data;
}
