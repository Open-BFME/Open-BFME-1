// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source/GameLogic/Object
//
// ??_GMobMemberSlavedUpdate@@UAEPAXI@Z, retail 0x001FB900 (30 B, ret 4
// at +0x1B).
//
// BFME 1 retail evidence: slot 0 of the primary vtable at 0x010A3F04, which
// the constructor at 0x001FB5D0 installs, reaches this body through ILT
// 0x00038C8B. It calls the complete destructor at 0x001FB0C0 through ILT
// 0x00010BBD and, when bit 0 of its argument is set, the global operator
// delete at 0x00881EB0 (??3@YAXPAX@Z), not the class's pool operator delete.
//
// The class view is the constructor unit's
// (MobMemberSlavedUpdateConstructor.cpp), declaration for declaration,
// so this unit names the class's five vtables as the constructor and
// destructor units do. The complete destructor is matched out of line
// (MobMemberSlavedUpdateDestructor.cpp).
#include "object.h"

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00119EE0@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F40ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F50ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F60ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F70ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F80ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F90ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FD0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FE0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A000ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A010ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A020ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A030ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A040ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A050ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A060ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A070ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0A0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0B0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0C0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0E0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0F0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A100ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A110NoOp@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva001B2AC0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AE0Noop@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?field@Rva001FB210Part@@QAEPAVRva001FB210Field@@XZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119ed0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f00@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f10@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f20@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fa0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fb0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a080@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a090@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a0d0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001b2ad0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001fb1f0@@QAEPADXZ")() throw(...);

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
	virtual void getBehaviorModuleInterface() = 0;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
	virtual void tableSlot38() = 0;
	virtual void tableSlot39() = 0;
	virtual void tableSlot40() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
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
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModule(Thing *thing, const ModuleData *moduleData) : ObjectModule(thing, moduleData) {}
	virtual ~BehaviorModule() {}
	BFME_TABLE_SLOT( tableSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, BehaviorModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot34, BehaviorModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot37, BehaviorModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot39, BehaviorModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot40, BehaviorModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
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
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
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
	BFME_TABLE_SLOT( tableSlot04, BehaviorModuleInterface, "?field@Rva001FB210Part@@QAEPAVRva001FB210Field@@XZ" )
	BFME_TABLE_SLOT( tableSlot09, BehaviorModuleInterface, "?m@Gen_001fb1f0@@QAEPADXZ" )
};

// A concrete stand-in with no retail twin. Its implicit copy constructor copies
// the MobMemberSlavedUpdate base, which emits that class's five vtables
// and with them ??_G, without a second destructor body. The class itself is
// abstract in this view (the module interfaces keep their pure virtuals), so it
// cannot be copied directly.
class MobMemberSlavedUpdateDeletingDestructorCopy : public MobMemberSlavedUpdate
{
public:
	virtual void getBehaviorModuleInterface();
	virtual void updateModuleInterface();
};

void forceMobMemberSlavedUpdateDeletingDestructorCopy(const MobMemberSlavedUpdateDeletingDestructorCopy &that)
{
	MobMemberSlavedUpdateDeletingDestructorCopy value(that);
}

void Force_MobMemberSlavedUpdate_Deleting_Destructor(
	MobMemberSlavedUpdate *value)
{
	delete value;
}
