// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GDeflectSpecialPower@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_0025A590@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?get@Rva0025A300@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@DeflectSpecialPower@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva0025A2F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@DeflectSpecialPower@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

class DeflectSpecialPowerIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DeflectSpecialPowerIface1 BehaviorModuleInterface;

typedef class DeflectSpecialPowerIface2 UpdateModuleInterface;
class DeflectSpecialPowerIface2
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned char m_pad[0xC];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class DeflectSpecialPowerIface3
{
public:
	virtual void deflectSpecialPowerIface3Anchor();
};

class DeflectSpecialPowerIface4
{
public:
	virtual void deflectSpecialPowerIface4Anchor();

private:
	unsigned char m_pad[0x10];
};

class SpecialPowerUpdateModule : public BehaviorModule,
	public DeflectSpecialPowerIface1,
	public DeflectSpecialPowerIface2,
	public DeflectSpecialPowerIface3,
	public DeflectSpecialPowerIface4
{
public:
	SpecialPowerUpdateModule(Thing *, const ModuleData *);
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( BehaviorModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class DeflectSpecialPowerIface5
{
public:
	virtual void deflectSpecialPowerIface5Anchor();
};

class DeflectSpecialPower : public SpecialPowerUpdateModule,
	public DeflectSpecialPowerIface5
{
public:
	DeflectSpecialPower(Thing *, const ModuleData *);

private:
	unsigned char m_byte3C;
	unsigned char m_byte3D;
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?get@Rva0025A300@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot00, BehaviorModule, "??_GDeflectSpecialPower@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot02, BehaviorModule, "?name@Rva0025A2F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, BehaviorModule, "?bfmeSeed@Gen_0025A590@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, BehaviorModule, "?getModuleNameKey@DeflectSpecialPower@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@DeflectSpecialPower@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0DeflectSpecialPower@@QAE@PAVThing@@PBVModuleData@@@Z
DeflectSpecialPower::DeflectSpecialPower(Thing *thing, const ModuleData *moduleData)
	: SpecialPowerUpdateModule(thing, moduleData)
{
	m_byte3C = 0;
	m_byte3D = 0;
}
