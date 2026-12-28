// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ProneUpdate::ProneUpdate(Thing *, const ModuleData *), retail
// 0x0029FE70, 77 bytes.  Until now this file was a naked assembly lift of
// retail; the body below is the real C++ and the lifted function is gone.
//
// IDENTITY.  The byte-true factory
//   ?friend_newModuleInstance@ProneUpdate@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z
// does `new ProneUpdate(thing, data)`, and vtable 0x010C13F4 slot zero routes
// through ILT 0x00012C2E to the already matched protected deleting destructor
// (ProneUpdateDeletingDestructor.cpp, 0x0029FF70), so the class and the
// (Thing *, const ModuleData *) signature are both proven.  The three-base
// module-constructor shape and the `ret 8` tail are shared with
// ??0AssistedTargetingUpdate (0x0027FB60), whose clean source is the donor for
// the class shape below.
//
// FIELDS.  The layout is the UpdateModule shape: ObjectModule at +0x00
// (vptr, m_moduleData +0x04, m_object +0x08 = 0x0C bytes), one-slot
// secondary bases BehaviorModuleInterface at +0x0C and UpdateModuleInterface
// at +0x10, UpdateModule's own m_nextCallFrameAndPhase +0x14,
// m_indexInLogic +0x18, m_pad +0x1C, and ProneUpdate's own m_proneFrames
// (Zero Hour's ProneUpdate.h) at +0x20, which retail zeroes.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?update@ProneUpdate@@UAE?AW4UpdateSleepTime@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001B3010Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0029FED0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0029FFA0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@ProneUpdate@@CAPAVMemoryPool@@XZ" )() throw( ... );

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

class Thing;
class ModuleData;
class Object;

// upstream layout: GameLogic/Module/ObjectModule.h
class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
	virtual ~ObjectModule();

protected:
	void *m_moduleData;
	Object *m_object;
public:
	BFME_TABLE_BASE
	virtual void objectModuleSlot01() = 0;
	virtual void objectModuleSlot02() = 0;
	virtual void objectModuleSlot03() = 0;
	virtual void objectModuleSlot04() = 0;
	virtual void objectModuleSlot05() = 0;
	virtual void objectModuleSlot06() = 0;
	virtual void objectModuleSlot07() = 0;
	virtual void objectModuleSlot08() = 0;
	virtual void objectModuleSlot09() = 0;
	virtual void objectModuleSlot10() = 0;
};

// upstream layout: GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void updateModuleInterfaceSlot01() = 0;
};

// upstream layout: GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorInterfaceAnchor();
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

// upstream layout: GameLogic/Module/UpdateModule.h
// The three subobjects' names are opaque and keep the address of the table
// ProneUpdate installs in each (0x010C13F4 at +0x00, 0x010C1330 at +0x0C,
// 0x010C1324 at +0x10), so MSVC spells its vftables
// ??_7ProneUpdate@@6BVa010C13F4Subobject@@@ and so on. Retail proves which
// table sits at which offset, not what BFME called the base that introduced
// it, and MSVC 7.1 derives that part of the name from the whole declared
// hierarchy. novtable keeps the two interface subobjects from installing
// tables of their own, so the inlined base stores stay
// BehaviorModuleInterface's and UpdateModuleInterface's. This is the same
// pattern AutoFindHealingUpdateConstructor.cpp uses for its three tables.
class Va010C13F4Subobject : public ObjectModule
{
public:
	Va010C13F4Subobject(Thing *thing, const ModuleData *moduleData) : ObjectModule(thing, moduleData) {}
};

class __declspec(novtable) Va010C1330Subobject : public BehaviorModuleInterface
{
};

class __declspec(novtable) Va010C1324Subobject : public UpdateModuleInterface
{
};

class UpdateModule : public Va010C13F4Subobject,
	public Va010C1330Subobject,
	public Va010C1324Subobject
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: Va010C13F4Subobject(thing, moduleData),
		  m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_pad(-1)
	{
	}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_pad;
public:
	BFME_TABLE_SLOT( tableSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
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
public:
	BFME_TABLE_SLOT( objectModuleSlot01, ObjectModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot02, ObjectModule, "?name@Rva001B3010Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( objectModuleSlot03, ObjectModule, "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( objectModuleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( objectModuleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( objectModuleSlot10, ObjectModule, "?m@Gen_0011a120@@QAEIXZ" )
public:
	BFME_TABLE_SLOT( updateModuleInterfaceSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// upstream layout: GameLogic/Module/ProneUpdate.h
class ProneUpdate : public UpdateModule
{
public:
	ProneUpdate(Thing *, const ModuleData *);

private:
	int m_proneFrames;
public:
	BFME_TABLE_SLOT( objectModuleSlot02, ObjectModule, "?name@Rva0029FED0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( objectModuleSlot03, ObjectModule, "?bfmeSeed@Gen_0029FFA0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( objectModuleSlot04, ObjectModule, "?getClassMemoryPool@ProneUpdate@@CAPAVMemoryPool@@XZ" )
public:
	BFME_TABLE_SLOT( updateInterfaceAnchor, UpdateModuleInterface, "?update@ProneUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

ProneUpdate::ProneUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	// Retail writes the trailing field AFTER its own most-derived vftable batch
	// and before the epilogue, which a plain store would sink past the batch;
	// the volatile lvalue is what keeps it in the middle.
	*(volatile int *)&m_proneFrames = 0;
}
