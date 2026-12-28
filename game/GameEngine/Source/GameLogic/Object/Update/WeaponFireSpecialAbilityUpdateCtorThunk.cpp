// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeTickD820@BfmeTailD820@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class WeaponTemplate;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();

private:
	unsigned char m_data[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;

private:
	unsigned char m_data[12];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();

private:
	unsigned char m_data[196];
};

class SpecialAbilityUpdate : public BehaviorModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface,
	public ModuleInterface
{
public:
	SpecialAbilityUpdate(Thing *thing, const ModuleData *moduleData);
	virtual ~SpecialAbilityUpdate();
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ" )
	BFME_UPDATE_MODULE_SLOT_01
};

template <class T>
class BFMERetailStringBase
{
public:
	BFMERetailStringBase(const BFMERetailStringBase &other);
	~BFMERetailStringBase() { releaseBuffer(); }

private:
	void releaseBuffer();
	T *m_data;
};

class BFMERetailAsciiString : public BFMERetailStringBase<char>
{
};

class WeaponFireSpecialAbilityUpdateModuleData
{
private:
	unsigned char m_pad[0x254];

public:
	BFMERetailAsciiString m_specialWeapon;
};

#include "../../../../Include/Common/Enums/WeaponSlotType.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class Weapon
{
public:
	virtual ~Weapon();
	void loadAmmoNow(const Thing *source);

	unsigned int m_template;
	unsigned int m_attackType;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponStore
{
public:
	const WeaponTemplate *findWeaponTemplate(BFMERetailAsciiString name) const;
	Weapon *allocateNewWeapon(const WeaponTemplate *weaponTemplate, WeaponSlotType slot) const;
};

extern WeaponStore *TheWeaponStore;

class WeaponFireSpecialAbilityUpdate : public SpecialAbilityUpdate
{
public:
	WeaponFireSpecialAbilityUpdate(Thing *thing, const ModuleData *moduleData);

private:
	Weapon *m_weapon;
public:
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?bfmeTickD820@BfmeTailD820@@QAEXXZ" )
};

// ??0WeaponFireSpecialAbilityUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
WeaponFireSpecialAbilityUpdate::WeaponFireSpecialAbilityUpdate(
	Thing *thing, const ModuleData *moduleData)
	: SpecialAbilityUpdate(thing, moduleData),
	  m_weapon(0)
{
	const WeaponFireSpecialAbilityUpdateModuleData *data =
		reinterpret_cast<const WeaponFireSpecialAbilityUpdateModuleData *>(
			*reinterpret_cast<const ModuleData **>(
				reinterpret_cast<unsigned char *>(this) + 4));
	BFMERetailAsciiString specialWeapon(data->m_specialWeapon);
	const WeaponTemplate *weaponTemplate =
		TheWeaponStore->findWeaponTemplate(specialWeapon);
	if (weaponTemplate != 0)
	{
		m_weapon = TheWeaponStore->allocateNewWeapon(weaponTemplate, PRIMARY_WEAPON);
		m_weapon->m_attackType = 0;
		m_weapon->loadAmmoNow(*reinterpret_cast<Thing **>(
			reinterpret_cast<unsigned char *>(this) + 8));
	}
}
