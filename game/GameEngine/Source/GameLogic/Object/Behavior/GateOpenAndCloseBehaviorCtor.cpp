// cl: /DNDEBUG /MD /EHsc
//
// GateOpenAndCloseBehavior's constructor, recovered as real C++ in place of
// the byte dump that previously held this address.
//
// Three source-shape choices carry the byte match. The module-data pointer is
// read into a local only where it is first needed, so the shared -1 stays in
// EAX across the inlined UpdateModule constructor and reaches the +0x40 field
// before EAX is reloaded with the module data. The +0x30 flag is assigned
// after the +0x28 mode, which lets MSVC keep the constant 1 in EDX for both
// the +0x44 field and that flag. The remaining fields keep the order in which
// retail stores them.
//
// Field names beyond the recovered base chain are still unknown, so they carry
// their offsets. The base chain itself is real: ObjectModule at 0x00113C60 is
// matched, and BehaviorModule and UpdateModule are inlined here.

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Get_Point_Size@PointGroupClass@@QAEMXZ")() throw(...);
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
extern "C" void __identifier("?Rva0011A190ReturnsFalse@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva0011A1A0False@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva0011A1B0False@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva0011A1C0ReturnsFalse@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AC0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AE0Noop@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeCheck2XO@BfmeOwnerXO@@QAEDPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoAZA@BfmeThingAZA@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoBK@BfmeThingBK@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoYD@BfmeThingYD@@QAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0011A170PointerOffset@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva001FC3B0Float@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva001FC3C0Byte@@QBEEXZ")() throw(...);
extern "C" void __identifier("?getBody@BodyModule@@UAEPAVBodyModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?invokeIgnoringArgument@EmbeddedVirtualSlot1CallFacet@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?is@Rva001FC390@@QBE_NXZ")() throw(...);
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

class Thing;
class ModuleData;
class Object;

// Retail [0x012F0898] is EA's GameLogic *TheGameLogic (see
// game/GameEngine/Source/GameLogic/System/GameLogic.cpp); the canonical
// declaration is what links. GateOpenAndCloseBehavior reads the current
// simulation frame off it; only the +0x3c slot (GameLogic::getFrame's
// m_frame, inlined) is recovered here, so the view is cast at the use.
class GameLogic;
extern GameLogic *TheGameLogic; // retail [0x012F0898]

struct GameLogicFrameView
{
	unsigned char m_pad00[0x3c];
	int m_frame;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();
protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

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
	virtual int update() = 0;
	virtual UnsignedInt getDisabledTypesToProcess() const = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
	}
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
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}
	virtual ~UpdateModule() {}
protected:
	UnsignedInt m_nextCallFrameAndPhase;
	int m_indexInLogic;
	UnsignedInt m_updateState;
public:
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
};

// Address-derived placeholder: a second, otherwise unidentified interface that
// GateOpenAndCloseBehavior implements ahead of UpdateModule (its vtable pointer
// sits at object offset 0, one slot before UpdateModule's own subobject).
class GateOpenAndCloseBehaviorFirstBase
{
public:
	virtual void slot();
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
};

struct GateOpenAndCloseBehaviorModuleDataView
{
	unsigned char m_pad00[8];
	unsigned char m_startsClosed;
	unsigned char m_pad09[3];
	UnsignedInt m_openCloseFrames;
};

class GateOpenAndCloseBehavior : public GateOpenAndCloseBehaviorFirstBase, public UpdateModule
{
public:
	GateOpenAndCloseBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~GateOpenAndCloseBehavior() {}
	virtual void slot();
	virtual void getBehaviorModuleInterface();
	virtual int update();
	virtual UnsignedInt getDisabledTypesToProcess() const;

private:
	int m_field24;
	int m_field28;
	int m_field2c;
	bool m_field30;
	float m_field34;
	float m_field38;
	int m_field3c;
	int m_field40;
	int m_field44;
	unsigned char m_field48;
public:
	BFME_TABLE_SLOT( tableSlot01, BehaviorModuleInterface, "?get@Rva0011A170PointerOffset@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getBody@BodyModule@@UAEPAVBodyModuleInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot39, BehaviorModuleInterface, "?invokeIgnoringArgument@EmbeddedVirtualSlot1CallFacet@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot01, GateOpenAndCloseBehaviorFirstBase, "?bfmeCheck2XO@BfmeOwnerXO@@QAEDPAVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot02, GateOpenAndCloseBehaviorFirstBase, "?Rva0011A190ReturnsFalse@@YA_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, GateOpenAndCloseBehaviorFirstBase, "?Rva0011A1A0False@@YA_NXZ" )
	BFME_TABLE_SLOT( table2Slot04, GateOpenAndCloseBehaviorFirstBase, "?Rva0011A1B0False@@YA_NXZ" )
	BFME_TABLE_SLOT( table2Slot05, GateOpenAndCloseBehaviorFirstBase, "?Rva0011A1C0ReturnsFalse@@YA_NXZ" )
	BFME_TABLE_SLOT( table2Slot06, GateOpenAndCloseBehaviorFirstBase, "?is@Rva001FC390@@QBE_NXZ" )
	BFME_TABLE_SLOT( table2Slot07, GateOpenAndCloseBehaviorFirstBase, "?bfmeGoAZA@BfmeThingAZA@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, GateOpenAndCloseBehaviorFirstBase, "?bfmeGoYD@BfmeThingYD@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot09, GateOpenAndCloseBehaviorFirstBase, "?bfmeGoBK@BfmeThingBK@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot10, GateOpenAndCloseBehaviorFirstBase, "?get@Rva001FC3C0Byte@@QBEEXZ" )
	BFME_TABLE_SLOT( table2Slot11, GateOpenAndCloseBehaviorFirstBase, "?Get_Point_Size@PointGroupClass@@QAEMXZ" )
	BFME_TABLE_SLOT( table2Slot12, GateOpenAndCloseBehaviorFirstBase, "?get@Rva001FC3B0Float@@QBEMXZ" )
};

// ??0GateOpenAndCloseBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
GateOpenAndCloseBehavior::GateOpenAndCloseBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	m_field40 = -1;
	m_field44 = 1;
	m_field48 = 0;
	const GateOpenAndCloseBehaviorModuleDataView *data =
		reinterpret_cast<const GateOpenAndCloseBehaviorModuleDataView *>(m_moduleData);
	m_field28 = (data->m_startsClosed == 0) ? 3 : 1;
	m_field30 = true;
	m_field38 = 100.0f / (float)data->m_openCloseFrames;
	m_field34 = 100.0f;
	m_field3c = ((GameLogicFrameView *)TheGameLogic)->m_frame;
	m_field2c = 0;
	m_field24 = 0;
}
