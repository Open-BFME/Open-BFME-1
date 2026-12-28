// cl: /DNDEBUG /MD /EHsc
// ModuleFactory's verified friend allocator fixes the 0xB4-byte BFME layout.
// EA's header and the clean destructor independently locate the mux members.
//
// m_initiallyActive is retail's own name for +0x70: its INI field table at
// 0x00C8B468 puts the StartsActive key there, and upstream's parse table for
// this same class writes that key to m_initiallyActive with parseBool -- which
// is the bool declared here, zeroed by this constructor exactly as upstream's
// zeroes m_initiallyActive. m_deathWeapon at +0xB0 was already the table's
// name. The two remaining keys are BFME's own (ActiveDuringConstruction at
// +0x71, WeaponOffset at +0x78); Zero Hour has no member for either, so those
// stay offset-named.

// Retail destroys the same +0x08 storage through ILT 0x0001B97D; this
// already-pinned ABI view avoids inventing a separate mux-destructor identity.
class UpgradeModuleDataSub
{
public:
    ~UpgradeModuleDataSub();
};

class FWWDead_UpgradeMuxData
{
public:
    FWWDead_UpgradeMuxData();
    ~FWWDead_UpgradeMuxData()
    {
        reinterpret_cast<UpgradeModuleDataSub *>(this)->~UpgradeModuleDataSub();
    }

private:
    unsigned char m_storage[0x68];
};

class FWWDead_DieMuxData
{
public:
    FWWDead_DieMuxData();

private:
    unsigned char m_storage[0x2c];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ModuleData
{
public:
    virtual ~ModuleData() {}

private:
    unsigned int m_moduleTagNameKey;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FireWeaponWhenDeadBehavior.h
class FireWeaponWhenDeadBehaviorModuleData : public ModuleData
{
public:
    FireWeaponWhenDeadBehaviorModuleData();
    virtual ~FireWeaponWhenDeadBehaviorModuleData();

private:
    FWWDead_UpgradeMuxData m_upgradeMuxData;
    bool m_initiallyActive;
    bool m_activeDuringConstruction;
    unsigned int m_field74;
    unsigned int m_field78;
    unsigned int m_field7c;
    unsigned int m_field80;
    FWWDead_DieMuxData m_dieMuxData;
    void *m_deathWeapon;
};

// ??0FireWeaponWhenDeadBehaviorModuleData@@QAE@XZ
FireWeaponWhenDeadBehaviorModuleData::FireWeaponWhenDeadBehaviorModuleData()
{
    m_initiallyActive = false;
    m_activeDuringConstruction = false;
    m_field74 = 0;
    m_deathWeapon = 0;
    m_field78 = 0;
    m_field7c = 0;
    m_field80 = 0;
}

// Retail begins teardown with the UpgradeMuxData at +0x08.
class __declspec(novtable) FireWeaponWhenDeadBehaviorModuleData;

// ??1FireWeaponWhenDeadBehaviorModuleData@@UAE@XZ
FireWeaponWhenDeadBehaviorModuleData::~FireWeaponWhenDeadBehaviorModuleData()
{
}
