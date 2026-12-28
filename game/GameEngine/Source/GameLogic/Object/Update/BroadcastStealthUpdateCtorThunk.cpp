// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// Open-BFME5: BroadcastStealthUpdate constructor.  Its module factory and
// destructor establish the class while the two STLport lists fix the tail.

#include <list>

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
extern "C" void __identifier("?Set_Modified@ParameterClass@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00289AA0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva00289AD0@@QAEDXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?go@Rva00289AB0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?go@Rva00289AE0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?isSubObjectsUpgrade@BroadcastStealthUpdate@@MAE_NXZ")() throw(...);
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
extern "C" void __identifier("?m@Gen_002d9b20@@QAEXXZ")() throw(...);
extern "C" void __identifier("?removeUpgrade@BroadcastStealthUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z")() throw(...);
extern "C" void __identifier("?run@Rva002D9AC0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva001EE7C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?upgradeImplementation@BroadcastStealthUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z")() throw(...);

class Thing;
class ModuleData;
class Object;

// UpdateSleepTime is spelled by reference only; its definition is in
// GameLogic/Module/UpdateModule.h, which this TU does not include because its
// prefix view keeps retail's ctor offsets local to this file.
enum UpdateSleepTime;

class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
	virtual ~ObjectModule();
protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};
class BehaviorModuleInterface { public: virtual void slot() = 0;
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
class UpdateModuleInterface { public: virtual void slot() = 0; };

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModule(Thing *thing, const ModuleData *data)
		: ObjectModule(thing, data) {}
	virtual ~BehaviorModule();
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

// The inlined base is UpdateModule, not BehaviorModule: retail stores the three
// tables that ??0UpdateModule (0x001B2FB0) installs, and the unwind action for
// this base calls ~UpdateModule (0x001B2B10).
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *data)
		: BehaviorModule(thing, data), m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_value1c(-1) {}
	virtual ~UpdateModule();

protected:
	void setWakeFrame(Object *, UpdateSleepTime);

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_value1c;
public:
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
};

class SpyVisionUpgradeMux
{
public:
	SpyVisionUpgradeMux();
	virtual void slot();
private:
	bool m_upgradeExecuted;
	unsigned char m_pad[3];
public:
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
};

class BroadcastStealthUpdate : public UpdateModule,
	public SpyVisionUpgradeMux
{
public:
	BroadcastStealthUpdate(Thing *, const ModuleData *);
	virtual ~BroadcastStealthUpdate();
	virtual void slot();
private:
	_STL::list<int> m_broadcastObjects;
	unsigned int m_broadcastObjectCount;
	_STL::list<int> m_pendingObjects;
public:
	BFME_TABLE_SLOT( tableSlot09, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( table2Slot01, SpyVisionUpgradeMux, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( table2Slot02, SpyVisionUpgradeMux, "?wouldUpgrade@UpgradeMux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( table2Slot03, SpyVisionUpgradeMux, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( table2Slot04, SpyVisionUpgradeMux, "?isSubObjectsUpgrade@BroadcastStealthUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot05, SpyVisionUpgradeMux, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot06, SpyVisionUpgradeMux, "?rva001EE7C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot07, SpyVisionUpgradeMux, "?removeUpgrade@BroadcastStealthUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SpyVisionUpgradeMux, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( table2Slot09, SpyVisionUpgradeMux, "?upgradeImplementation@BroadcastStealthUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( table2Slot10, SpyVisionUpgradeMux, "?bfmeForward@Gen_00289AA0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot11, SpyVisionUpgradeMux, "?go@Rva00289AB0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot12, SpyVisionUpgradeMux, "?get@Rva00289AD0@@QAEDXZ" )
	BFME_TABLE_SLOT( table2Slot13, SpyVisionUpgradeMux, "?go@Rva00289AE0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot14, SpyVisionUpgradeMux, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( table2Slot15, SpyVisionUpgradeMux, "?m@Gen_002d9b20@@QAEXXZ" )
};

// ??0BroadcastStealthUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
BroadcastStealthUpdate::BroadcastStealthUpdate(
	Thing *thing, const ModuleData *data)
	: UpdateModule(thing, data), SpyVisionUpgradeMux()
{
	setWakeFrame(m_object, (UpdateSleepTime)0x3fffffff);
	m_broadcastObjectCount = m_broadcastObjects.size();
}
