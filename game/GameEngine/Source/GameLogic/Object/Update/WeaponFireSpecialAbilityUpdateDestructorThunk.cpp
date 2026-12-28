// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift WeaponFireSpecialAbilityUpdate dtor __emit thunk to clean
// C++. Four entry vtables (+0x00/+0x0C/+0x10/+0x20), virtual-delete of the
// heap pointer at +0xE8 with clear-to-zero, out-of-line SpecialAbilityUpdate
// base dtor.

#include "../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?bfmeTickD820@BfmeTailD820@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class WFS_RootBase
{
public:
    virtual ~WFS_RootBase();

private:
    unsigned char m_pad[8];
};

class WFS_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef WFS_Iface1 BehaviorModuleInterface;
typedef class WFS_Iface2 UpdateModuleInterface;
class WFS_Iface2 { public: virtual void updateSlot00() = 0; private: unsigned char m_pad[0xC];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};
class WFS_Iface3 { public: virtual void slot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialAbilityUpdate.h
class SpecialAbilityUpdate : public WFS_RootBase, public WFS_Iface1, public WFS_Iface2, public WFS_Iface3
{
public:
    virtual ~SpecialAbilityUpdate();

private:
    unsigned char m_pad[0xC4];
public:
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

class WFS_HeapObj
{
public:
    virtual ~WFS_HeapObj();
};

class WeaponFireSpecialAbilityUpdate : public SpecialAbilityUpdate
{
protected:
    virtual ~WeaponFireSpecialAbilityUpdate();

private:
    WFS_HeapObj *m_ptr;
public:
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?bfmeTickD820@BfmeTailD820@@QAEXXZ" )
};

// ??1WeaponFireSpecialAbilityUpdate@@MAE@XZ
WeaponFireSpecialAbilityUpdate::~WeaponFireSpecialAbilityUpdate()
{
    delete m_ptr;
    m_ptr = 0;
}
