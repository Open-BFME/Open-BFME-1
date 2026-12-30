// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: ObjectSMCHelper constructor, retail 0x001C54A0.
//
// The identity is fixed by the three ObjectSMCHelper vftables installed here,
// the timer-list member at +0x20 used by setModelConditionState, and the
// matched ObjectSMCHelper destructor that clears that same list.

#include <list>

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
extern "C" void __identifier("?getDisabledTypesToProcess@ObjectDefectionHelper@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@ObjectSMCHelper@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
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
extern "C" void __identifier("?m@Gen_0011a120@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001c55c0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001ef410@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?xfer@ObjectSMCHelper@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor();

private:
	unsigned char m_moduleData[8];
public:
	BFME_TABLE_BASE
	virtual void table3Slot01() = 0;
	virtual void table3Slot02() = 0;
	virtual void table3Slot03() = 0;
	virtual void table3Slot04() = 0;
	virtual void table3Slot05() = 0;
	virtual void table3Slot06() = 0;
	virtual void table3Slot07() = 0;
	virtual void table3Slot08() = 0;
	virtual void table3Slot09() = 0;
	virtual void table3Slot10() = 0;
};

class BehaviorModuleInterface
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

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
};

class ObjectHelper : public ModuleInterface,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
public:
	ObjectHelper(Thing *, const ModuleData *);
protected:
	virtual ~ObjectHelper();
public:
	virtual void moduleInterfaceAnchor();
	virtual void behaviorModuleInterfaceAnchor();
	virtual void updateModuleInterfaceAnchor();

private:
	unsigned char m_helperData[0xc];
};

// Named setModelConditionState (0x002572A0) stores the condition argument
// and current frame + duration in this eight-byte element before push_back
// at 0x002571A0. Its original C++ type name is unknown.
// Preserve the existing Gen_p8pod template ABI: its list-base destructor
// already routes through ILT 0x00027854 to 0x001C3C70. The address-qualified
// local alias identifies this element without inventing an original type.
struct Gen_p8pod
{
	unsigned int m_condition;
	unsigned int m_frame;
};

typedef Gen_p8pod Rva002571A0Elem;

class ObjectSMCHelper : public ObjectHelper
{
public:
	ObjectSMCHelper(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ObjectSMCHelper();
public:
	virtual void moduleInterfaceAnchor();
	virtual void behaviorModuleInterfaceAnchor();
	virtual void updateModuleInterfaceAnchor();

private:
	_STL::list<Rva002571A0Elem> m_timers;
public:
	BFME_TABLE_SLOT( tableSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@ObjectDefectionHelper@@UBE?AV?$BitFlags@$0N@@@XZ" )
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
	BFME_TABLE_SLOT( table3Slot01, ModuleInterface, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( table3Slot02, ModuleInterface, "?m@Gen_001c55c0@@QAEIXZ" )
	BFME_TABLE_SLOT( table3Slot03, ModuleInterface, "?xfer@ObjectSMCHelper@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table3Slot04, ModuleInterface, "?getModuleNameKey@ObjectSMCHelper@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( table3Slot05, ModuleInterface, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( table3Slot06, ModuleInterface, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table3Slot07, ModuleInterface, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( table3Slot08, ModuleInterface, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( table3Slot09, ModuleInterface, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( table3Slot10, ModuleInterface, "?m@Gen_0011a120@@QAEIXZ" )
};

ObjectSMCHelper::ObjectSMCHelper(Thing *thing, const ModuleData *moduleData)
	: ObjectHelper(thing, moduleData)
{
}

// Complete destructor at 0x002570C0 clears the same +0x20 list.
ObjectSMCHelper::~ObjectSMCHelper()
{
	m_timers.clear();
}
