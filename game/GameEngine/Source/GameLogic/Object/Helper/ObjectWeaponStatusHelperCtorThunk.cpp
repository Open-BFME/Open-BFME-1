// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: ObjectWeaponStatusHelper module ctor.
//
// Zero Hour has this one inline in ObjectWeaponStatusHelper.h and BFME kept it:
// delegate to the ObjectHelper base, then wake the helper up immediately, since
// unlike the other helpers this one has to run every frame.
//
// Base call then three most-derived vtbls at +0/+0xC/+0x10, so the class carries
// two single-virtual interface bases behind the module base. getObject() reads
// this+8, and UPDATE_SLEEP_NONE is the pushed 1.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113D10@@YGXHH@Z")() throw(...);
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
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@AIUpdateInterface@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@ObjectWeaponStatusHelper@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00257530Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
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
extern "C" void __identifier("?name@Rva001C1460Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva_115580_constant_three@@YAIXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class UpdateModule
{
public:
	virtual void updateModuleAnchor();
	virtual ~UpdateModule();

protected:
	void setWakeFrame(Object *obj, UpdateSleepTime when);

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
public:
	BFME_TABLE_BASE
};

class __declspec(novtable) BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor();
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	virtual void table2Slot06() = 0;
	virtual void table2Slot07() = 0;
	virtual void table2Slot08() = 0;
	virtual void table2Slot09() = 0;
	virtual void table2Slot10() = 0;
	virtual void table2Slot11() = 0;
	virtual void table2Slot12() = 0;
	virtual void table2Slot13() = 0;
	virtual void table2Slot14() = 0;
	virtual void table2Slot15() = 0;
	virtual void table2Slot16() = 0;
	virtual void table2Slot17() = 0;
	virtual void table2Slot18() = 0;
	virtual void table2Slot19() = 0;
	virtual void table2Slot20() = 0;
	virtual void table2Slot21() = 0;
	virtual void table2Slot22() = 0;
	virtual void table2Slot23() = 0;
	virtual void table2Slot24() = 0;
	virtual void table2Slot25() = 0;
	virtual void table2Slot26() = 0;
	virtual void table2Slot27() = 0;
	virtual void table2Slot28() = 0;
	virtual void table2Slot29() = 0;
	virtual void table2Slot30() = 0;
	virtual void table2Slot31() = 0;
	virtual void table2Slot32() = 0;
	virtual void table2Slot33() = 0;
	virtual void table2Slot34() = 0;
	virtual void table2Slot35() = 0;
	virtual void table2Slot36() = 0;
	virtual void table2Slot37() = 0;
	virtual void table2Slot38() = 0;
	virtual void table2Slot39() = 0;
	virtual void table2Slot40() = 0;
};

class __declspec(novtable) UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
};

class ObjectHelper : public UpdateModule
{
public:
	ObjectHelper(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ObjectHelper();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ObjectWeaponStatusHelper.h
class ObjectWeaponStatusHelper : public ObjectHelper,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
public:
	ObjectWeaponStatusHelper(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ObjectWeaponStatusHelper();

protected:
	Object *getObject(void) const { return m_object; }
public:
	BFME_TABLE_SLOT( tableSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@AIUpdateInterface@@UBE?AV?$BitFlags@$0N@@@XZ" )
	BFME_TABLE_SLOT( table2Slot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot12, BehaviorModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot34, BehaviorModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot37, BehaviorModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot39, BehaviorModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot40, BehaviorModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )
	BFME_TABLE_SLOT( table3Slot02, UpdateModule, "?name@Rva001C1460Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( table3Slot03, UpdateModule, "?invoke@Rva00257530Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( table3Slot04, UpdateModule, "?getModuleNameKey@ObjectWeaponStatusHelper@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( table3Slot05, UpdateModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( table3Slot06, UpdateModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table3Slot07, UpdateModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( table3Slot08, UpdateModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( table3Slot09, UpdateModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( table3Slot10, UpdateModule, "?rva_115580_constant_three@@YAIXZ" )
};

// ??0ObjectWeaponStatusHelper@@QAE@PAVThing@@PBVModuleData@@@Z
ObjectWeaponStatusHelper::ObjectWeaponStatusHelper(Thing *thing, const ModuleData *moduleData)
	: ObjectHelper(thing, moduleData)
{
	// Unlike other helpers, this one needs to start active.
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}

ObjectWeaponStatusHelper::~ObjectWeaponStatusHelper()
{
}
