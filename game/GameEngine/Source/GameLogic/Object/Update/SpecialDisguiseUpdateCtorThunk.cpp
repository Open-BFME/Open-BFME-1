// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SpecialDisguiseUpdate module ctor.
//
// Five vtbls at +0/+0xC/+0x10/+0x20/+0xE8. Only the one at +0xE8 is written
// twice, so that interface base alone is non-novtable, and the two members it
// zeroes at +0xEC/+0xF0 land between the two writes -- base-subobject
// initialisers, which is why the derived body is empty.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00267640@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
};

class __declspec(novtable) SpecialDisguiseUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef SpecialDisguiseUpdateIface1 BehaviorModuleInterface;

typedef class SpecialDisguiseUpdateIface2 UpdateModuleInterface;
class __declspec(novtable) SpecialDisguiseUpdateIface2
{
public:
	virtual void updateSlot00() = 0;

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class __declspec(novtable) SpecialDisguiseUpdateIface3
{
public:
	virtual void specialDisguiseIface3Anchor();

	unsigned char m_unreconstructed_24[0xC4];	///< retail this+0x24 .. +0xE8
};

class SpecialDisguiseUpdateIface4
{
public:
	SpecialDisguiseUpdateIface4() : m_ec(0), m_f0(false) {}
	virtual void specialDisguiseIface4Anchor();

	unsigned int m_ec;							///< retail this+0xEC
	bool m_f0;									///< retail this+0xF0
};

class SpecialDisguiseUpdateBase : public BehaviorModule
{
public:
	SpecialDisguiseUpdateBase(Thing *thing, const ModuleData *moduleData);
};

class SpecialDisguiseUpdate : public SpecialDisguiseUpdateBase,
	public SpecialDisguiseUpdateIface1,
	public SpecialDisguiseUpdateIface2,
	public SpecialDisguiseUpdateIface3,
	public SpecialDisguiseUpdateIface4
{
public:
	SpecialDisguiseUpdate(Thing *thing, const ModuleData *moduleData);
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?get@Rva00267640@@QAEPAXXZ" )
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

// ??0SpecialDisguiseUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SpecialDisguiseUpdate::SpecialDisguiseUpdate(Thing *thing, const ModuleData *moduleData)
	: SpecialDisguiseUpdateBase(thing, moduleData)
{
}
