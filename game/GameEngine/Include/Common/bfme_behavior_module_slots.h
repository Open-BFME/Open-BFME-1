#ifndef BFME_BEHAVIOR_MODULE_SLOTS_H
#define BFME_BEHAVIOR_MODULE_SLOTS_H

// The 41 table slots of BehaviorModuleInterface, for units that carry their own
// short view of the module classes.  MSVC emits a vftable as a pick-any COMDAT, so
// the linker may keep any unit's copy: a view that declares one slot would leave
// every module with a table that ends after it.
//
// Retail: BehaviorModuleInterface at RVA 0x00C9C9D0 (all pure), BehaviorModule at
// 0x00C9CA98, UpdateModule at 0x00C9CCD0 (as BehaviorModule but for slot 8).
// The slot names are numbers; the ledger holds the bodies under other names.

#include "bfme_table_slot.h"

extern "C" void __identifier("?Rva00119EC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AC0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119ed0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EE0@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f00@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f10@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f20@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001b2ad0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F40ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F50ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F60ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F70ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F80ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F90ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fa0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fb0@@QAEHXZ")() throw(...);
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
extern "C" void __identifier("?m@Gen_0011a080@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a090@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0A0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0B0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0C0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a0d0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0E0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0F0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A100ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AE0Noop@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?Rva0011A110NoOp@@YGXH@Z")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@ObjectModule@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00113D30Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00113D50Caller@@QAEXPAVRva00113D50Target@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113D10@@YGXHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001ef410@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001B2AF0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva001EF3D0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001B3010Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0011a120@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);

// In BehaviorModuleInterface.
#define BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS \
	BFME_TABLE_BASE \
	virtual void behaviorSlot00() = 0; \
	virtual void behaviorSlot01() = 0; \
	virtual void behaviorSlot02() = 0; \
	virtual void behaviorSlot03() = 0; \
	virtual void behaviorSlot04() = 0; \
	virtual void behaviorSlot05() = 0; \
	virtual void behaviorSlot06() = 0; \
	virtual void behaviorSlot07() = 0; \
	virtual void behaviorSlot08() = 0; \
	virtual void behaviorSlot09() = 0; \
	virtual void behaviorSlot10() = 0; \
	virtual void behaviorSlot11() = 0; \
	virtual void behaviorSlot12() = 0; \
	virtual void behaviorSlot13() = 0; \
	virtual void behaviorSlot14() = 0; \
	virtual void behaviorSlot15() = 0; \
	virtual void behaviorSlot16() = 0; \
	virtual void behaviorSlot17() = 0; \
	virtual void behaviorSlot18() = 0; \
	virtual void behaviorSlot19() = 0; \
	virtual void behaviorSlot20() = 0; \
	virtual void behaviorSlot21() = 0; \
	virtual void behaviorSlot22() = 0; \
	virtual void behaviorSlot23() = 0; \
	virtual void behaviorSlot24() = 0; \
	virtual void behaviorSlot25() = 0; \
	virtual void behaviorSlot26() = 0; \
	virtual void behaviorSlot27() = 0; \
	virtual void behaviorSlot28() = 0; \
	virtual void behaviorSlot29() = 0; \
	virtual void behaviorSlot30() = 0; \
	virtual void behaviorSlot31() = 0; \
	virtual void behaviorSlot32() = 0; \
	virtual void behaviorSlot33() = 0; \
	virtual void behaviorSlot34() = 0; \
	virtual void behaviorSlot35() = 0; \
	virtual void behaviorSlot36() = 0; \
	virtual void behaviorSlot37() = 0; \
	virtual void behaviorSlot38() = 0; \
	virtual void behaviorSlot39() = 0; \
	virtual void behaviorSlot40() = 0;

// Shared; a class that overrides slot 0 or 8 itself takes the first or second list.
#define BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40 \
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot12, BehaviorModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot34, BehaviorModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot37, BehaviorModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" ) \
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" ) \
	BFME_TABLE_SLOT( behaviorSlot40, BehaviorModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )

#define BFME_BEHAVIOR_MODULE_COMMON_SLOTS \
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" ) \
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40

// In BehaviorModule.
#define BFME_BEHAVIOR_MODULE_SLOTS \
	BFME_BEHAVIOR_MODULE_COMMON_SLOTS \
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )

// In UpdateModule.
#define BFME_UPDATE_MODULE_SLOTS \
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )

// In an UpdateModule that a view derives from BehaviorModuleInterface directly.
#define BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS \
	BFME_BEHAVIOR_MODULE_COMMON_SLOTS \
	BFME_UPDATE_MODULE_SLOTS

// The table of the primary base: BehaviorModule at RVA 0x00C9CB5C (10 slots) and
// UpdateModule at 0x00C9CD94 (11 slots).  Slot 0 is the destructor or the view's
// anchor.  Slot 4 is pure in retail too; each concrete class has its own.
// BASE is the class at the root of the view, ObjectModule or Module.

// At the end of a BASE that is ObjectModule (RVA 0x00C89774).
#define BFME_OBJECT_MODULE_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@ObjectModule@@MAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00113D30Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?invoke@Rva00113D50Caller@@QAEXPAVRva00113D50Target@@@Z" ) \
	virtual void moduleSlot04() = 0; \
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )

// At the end of a BASE that is Module.
#define BFME_MODULE_SLOTS \
	BFME_TABLE_BASE \
	virtual void moduleSlot01() = 0; \
	virtual void moduleSlot02() = 0; \
	virtual void moduleSlot03() = 0; \
	virtual void moduleSlot04() = 0; \
	virtual void moduleSlot05() = 0; \
	virtual void moduleSlot06() = 0; \
	virtual void moduleSlot07() = 0; \
	virtual void moduleSlot08() = 0; \
	virtual void moduleSlot09() = 0;

#define BFME_MODULE_PRIMARY_COMMON_SLOTS( BASE ) \
	BFME_TABLE_SLOT( moduleSlot01, BASE, "?m@Gen_001ef410@@QAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot05, BASE, "?m@Gen_00113b40@@QAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot06, BASE, "?Rva00113B50Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot07, BASE, "?rva00113B60@W3DLightDraw@@UAEXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot08, BASE, "?b_00113b70@@YAXXZ" ) \
	BFME_TABLE_SLOT( moduleSlot09, BASE, "?Rva00113D10@@YGXHH@Z" )

// In BehaviorModule.
#define BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( BASE ) \
	BFME_MODULE_PRIMARY_COMMON_SLOTS( BASE ) \
	BFME_TABLE_SLOT( moduleSlot02, BASE, "?name@Rva001B2AF0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( moduleSlot03, BASE, "?invoke@Rva001EF3D0Caller@@QAEXPAVFlagPairTarget@@@Z" )

// In UpdateModule, whose own first virtual is slot 10.
#define BFME_UPDATE_MODULE_PRIMARY_SLOTS( BASE ) \
	BFME_TABLE_SLOT( moduleSlot02, BASE, "?name@Rva001B3010Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( moduleSlot03, BASE, "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" ) \
	BFME_TABLE_SLOT( moduleSlot10, BASE, "?m@Gen_0011a120@@QAEIXZ" )

// In an UpdateModule that a view derives from BASE directly.
#define BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( BASE ) \
	BFME_MODULE_PRIMARY_COMMON_SLOTS( BASE ) \
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( BASE )

// UpdateModuleInterface has two pure slots (RVA 0x00C9CBA0); this is the second.
#define BFME_UPDATE_MODULE_INTERFACE_SLOT_01 \
	BFME_TABLE_BASE \
	virtual void updateSlot01() = 0;

// In UpdateModule (RVA 0x00C9CBAC), which fills it.
#define BFME_UPDATE_MODULE_SLOT_01 \
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )

#endif
