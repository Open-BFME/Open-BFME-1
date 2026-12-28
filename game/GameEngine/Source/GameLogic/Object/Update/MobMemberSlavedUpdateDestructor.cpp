// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source/GameLogic/Object
//
// ??1MobMemberSlavedUpdate@@UAE@XZ, retail 0x001FB0C0 (226 B, ret at
// +0xE1).
//
// BFME 1 retail evidence: the body restores the five vtables the constructor
// at 0x001FB5D0 installs (0x010A3F04, 0x010A3E40, 0x010A3E34, 0x010A3DE8,
// 0x010A3DD4), and the scalar deleting destructor at 0x001FB900, slot 0 of
// that primary table, calls it through ILT 0x00010BBD. It deletes the eight
// Weapon pointers at +0x2C..+0x48 through their vtable slot 0, then runs the
// inline UpdateModule and BehaviorModule destructors and the out-of-line base
// destructor at 0x00113D40. The two interface bases at +0x20 and +0x28 have
// no destructor of their own.
//
// Zero Hour MobMemberSlavedUpdate::~MobMemberSlavedUpdate
// (GeneralsMD MobMemberSlavedUpdate.cpp) releases the same eight
// weapons in the same order with deleteInstance(); retail's null check plus
// slot-0 call with flag 1 is what `delete` compiles to here.
//
// The class view is the constructor unit's
// (MobMemberSlavedUpdateConstructor.cpp), declaration for declaration.
#include "object.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@FireWeaponWhenDamagedBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@FireWeaponWhenDamagedBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@FireWeaponWhenDamagedBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001FB1E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_001fb490@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001fb1f0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?field@Rva001FB210Part@@QAEPAVRva001FB210Field@@XZ")() throw(...);

class ModuleData;
class WeaponTemplate;

enum WeaponSlotType
{
	PRIMARY_WEAPON = 0,
	SECONDARY_WEAPON,
	TERTIARY_WEAPON
};

enum UpdateSleepTime
{
	UPDATE_SLEEP_INVALID	= 0,
	UPDATE_SLEEP_NONE		= 1,
	UPDATE_SLEEP_FOREVER	= 0x3fffffff
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
// Only what this unit touches: the virtual destructor the owner's `delete`
// reaches through slot 0, and the word at +0x08 that receives the owner's ID.
class Weapon
{
public:
	virtual ~Weapon();
	void reloadAmmo(const Object *sourceObj);

	unsigned char m_unmodelled004[4];
	Int m_unmodelled008;								///< retail this+0x08: the owning object's ID
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponStore
{
public:
	Weapon *allocateNewWeapon(const WeaponTemplate *tmpl, WeaponSlotType wslot) const;
};

extern WeaponStore *TheWeaponStore;

// --- the module base chain, as modelled by the module constructor/destructor units ---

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
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ObjectModule();

protected:
	const void *m_moduleData;							///< retail this+0x04

protected:
	Object *m_object;									///< retail this+0x08
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *moduleData) : ObjectModule(thing, moduleData) {}
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData) :
		BehaviorModule(thing, moduleData),
		m_nextCallFrameAndPhase(0),
		m_indexInLogic(-1),
		m_updateState(-1)
	{
	}
	virtual ~UpdateModule() {}

protected:
	void setWakeFrame(Object *obj, UpdateSleepTime wakeDelay);

private:
	unsigned int m_nextCallFrameAndPhase;				///< retail this+0x14
	int m_indexInLogic;									///< retail this+0x18
	unsigned int m_updateState;							///< retail this+0x1C, out to sizeof() == 0x20
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpgradeModule.h
// BFME's UpgradeMux table has 16 slots (this class's is at 0x010A3DE8). Slots
// are named where the function ledger names the body this class installs;
// the rest carry their slot number and that body's address.
class MobMemberSlavedUpdateSecondaryBase1
{
public:
	MobMemberSlavedUpdateSecondaryBase1();

	virtual bool upgradeMuxSlot00_002D9AB0() const;		// slot 0: the byte at +0x04
	virtual void upgradeMuxSlot01_002D9AD0();
	virtual void wouldUpgrade();						// slot 2: ?wouldUpgrade@UpgradeMux@@...
	virtual void resetUpgrade();						// slot 3: ?resetUpgrade@UpgradeMux@@...
	virtual bool isSubObjectsUpgrade();					// slot 4
	virtual void upgradeMuxSlot05_002D9AC0();
	virtual void upgradeMuxSlot06_001EE7C0();
	virtual void removeUpgrade();						// slot 7
	virtual void upgradeMuxSlot08_001EE7D0(bool value);	// slot 8: stores its argument at +0x04
	virtual void upgradeImplementation();				// slot 9
	virtual void upgradeMuxSlot10_001FB570();
	virtual void upgradeMuxSlot11_001FB580();
	virtual void upgradeMuxSlot12_001FB5A0();
	virtual void upgradeMuxSlot13_001FB5B0();
	virtual void upgradeMuxXfer();						// slot 14: ?upgradeMuxXfer@UpgradeMux@@...
	virtual void upgradeMuxSlot15_002D9B20();

	// Zero Hour's UpgradeMux::isUpgradeActive and giveSelfUpgrade (performUpgradeFX,
	// processUpgradeRemoval, upgradeImplementation, setUpgradeExecuted(true)), in
	// BFME's slots.
	bool isUpgradeActive() const { return upgradeMuxSlot00_002D9AB0(); }
	void giveSelfUpgrade()
	{
		upgradeMuxSlot11_001FB580();
		upgradeMuxSlot13_001FB5B0();
		upgradeImplementation();
		upgradeMuxSlot08_001EE7D0(true);
	}

private:
	bool m_upgradeExecuted;								///< retail this+0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DamageModule.h
// A plain virtual rather than a virtual destructor: retail gives this
// subobject a vptr write and no unwind state.
class MobMemberSlavedUpdateSecondaryBase2
{
public:
	virtual void onDamage();
	virtual void onHealing();
	virtual void onBodyDamageStateChange();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/MobMemberSlavedUpdate.h
// BFME's module data: the flag at +0x70 and the eight templates at +0x7C..+0x98
// are the fields the module's FieldParse table names (tools/name_oracle.py).
class MobMemberSlavedUpdateModuleData
{
public:
	unsigned char m_unmodelled000[0x70];
	bool m_initiallyActive;								///< +0x70
	unsigned char m_unmodelled071[0x0B];
	const WeaponTemplate *m_reactionWeaponPristine;		///< +0x7C
	const WeaponTemplate *m_reactionWeaponDamaged;		///< +0x80
	const WeaponTemplate *m_reactionWeaponReallyDamaged;	///< +0x84
	const WeaponTemplate *m_reactionWeaponRubble;		///< +0x88
	const WeaponTemplate *m_continuousWeaponPristine;	///< +0x8C
	const WeaponTemplate *m_continuousWeaponDamaged;	///< +0x90
	const WeaponTemplate *m_continuousWeaponReallyDamaged;	///< +0x94
	const WeaponTemplate *m_continuousWeaponRubble;		///< +0x98
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/MobMemberSlavedUpdate.h
class MobMemberSlavedUpdate
	: public UpdateModule,
	  public MobMemberSlavedUpdateSecondaryBase1,								///< vptr at 0x20
	  public MobMemberSlavedUpdateSecondaryBase2						///< vptr at 0x28
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?field@Rva001FB210Part@@QAEPAVRva001FB210Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_001fb1f0@@QAEPADXZ" )
	MobMemberSlavedUpdate(Thing *thing, const ModuleData *moduleData);
	virtual ~MobMemberSlavedUpdate();

private:
	const MobMemberSlavedUpdateModuleData *getMobMemberSlavedUpdateModuleData() const
	{
		return (const MobMemberSlavedUpdateModuleData *)m_moduleData;
	}
	const Object *getObject() const { return m_object; }
	Object *getObject() { return m_object; }

	Weapon *m_reactionWeaponPristine;					///< retail this+0x2C
	Weapon *m_reactionWeaponDamaged;					///< retail this+0x30
	Weapon *m_reactionWeaponReallyDamaged;				///< retail this+0x34
	Weapon *m_reactionWeaponRubble;						///< retail this+0x38
	Weapon *m_continuousWeaponPristine;					///< retail this+0x3C
	Weapon *m_continuousWeaponDamaged;					///< retail this+0x40
	Weapon *m_continuousWeaponReallyDamaged;			///< retail this+0x44
	Weapon *m_continuousWeaponRubble;					///< retail this+0x48
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@Gen_001fb490@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001FB1E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@FireWeaponWhenDamagedBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@FireWeaponWhenDamagedBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@FireWeaponWhenDamagedBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1MobMemberSlavedUpdate@@UAE@XZ
MobMemberSlavedUpdate::~MobMemberSlavedUpdate()
{
	delete m_reactionWeaponPristine;
	delete m_reactionWeaponDamaged;
	delete m_reactionWeaponReallyDamaged;
	delete m_reactionWeaponRubble;
	delete m_continuousWeaponPristine;
	delete m_continuousWeaponDamaged;
	delete m_continuousWeaponReallyDamaged;
	delete m_continuousWeaponRubble;
}
