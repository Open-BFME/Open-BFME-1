// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeTickD820@BfmeTailD820@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class WeaponTemplate;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva002577F0True@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257800ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257850Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257810False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257820Pop4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )() throw( ... );
extern "C" void __identifier( "?eq@Rva00257880@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeInRangeD4F0@BfmeWeapD4F0@@QAE_NPBUBfmePt951@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GWeaponFireSpecialAbilityUpdate@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0026D3C0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@WeaponFireSpecialAbilityUpdate@@QAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@WeaponFireSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?clearAbilityBits@SpecialAbilityUpdate@@QAEX_N0@Z" )() throw( ... );
extern "C" void __identifier( "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?checkCondition@BfmeThingD4C@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?triggerAbilityEffect@WeaponFireSpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00257860Dword@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva0026D3D0@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?setAbilityBits@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleSlot01() = 0;
	virtual void behaviorModuleSlot02() = 0;
	virtual void behaviorModuleSlot03() = 0;
	virtual void behaviorModuleSlot04() = 0;
	virtual void behaviorModuleSlot05() = 0;
	virtual void behaviorModuleSlot06() = 0;
	virtual void behaviorModuleSlot07() = 0;
	virtual void behaviorModuleSlot08() = 0;
	virtual void behaviorModuleSlot09() = 0;
	virtual void behaviorModuleSlot10() = 0;
	virtual void behaviorModuleSlot11() = 0;
	virtual void behaviorModuleSlot12() = 0;
	virtual void behaviorModuleSlot13() = 0;
	virtual void behaviorModuleSlot14() = 0;
	virtual void behaviorModuleSlot15() = 0;
	virtual void behaviorModuleSlot16() = 0;
	virtual void behaviorModuleSlot17() = 0;
	virtual void behaviorModuleSlot18() = 0;
	virtual void behaviorModuleSlot19() = 0;
	virtual void behaviorModuleSlot20() = 0;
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
	virtual void moduleInterfaceAnchor() = 0;

private:
	unsigned char m_data[196];
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
	virtual void moduleInterfaceSlot02() = 0;
	virtual void moduleInterfaceSlot03() = 0;
	virtual void moduleInterfaceSlot04() = 0;
	virtual void moduleInterfaceSlot05() = 0;
	virtual void moduleInterfaceSlot06() = 0;
	virtual void moduleInterfaceSlot07() = 0;
	virtual void moduleInterfaceSlot08() = 0;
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
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GWeaponFireSpecialAbilityUpdate@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva0026D3C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?xfer@WeaponFireSpecialAbilityUpdate@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getModuleNameKey@WeaponFireSpecialAbilityUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?clearAbilityBits@SpecialAbilityUpdate@@QAEX_N0@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot12, BehaviorModule, "?approachTarget@SpecialAbilityUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot13, BehaviorModule, "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot14, BehaviorModule, "?checkCondition@BfmeThingD4C@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot15, BehaviorModule, "?triggerAbilityEffect@WeaponFireSpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot16, BehaviorModule, "?clear@Rva00257860Dword@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot17, BehaviorModule, "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot18, BehaviorModule, "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot19, BehaviorModule, "?method@Rva0026D3D0@@UAEXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot20, BehaviorModule, "?setAbilityBits@SpecialAbilityUpdate@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?bfmeSend1011@BfmeA1011@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?get@Rva002577F0True@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?get@Rva00257800ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?Rva00257850Zero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?get@Rva00257810False@@SA_NXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?Rva00257820Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot06, ModuleInterface, "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot07, ModuleInterface, "?eq@Rva00257880@@QBE_NH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot08, ModuleInterface, "?bfmeInRangeD4F0@BfmeWeapD4F0@@QAE_NPBUBfmePt951@@@Z" )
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
