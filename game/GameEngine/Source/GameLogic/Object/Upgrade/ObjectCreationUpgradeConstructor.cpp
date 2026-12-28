// cl: /DNDEBUG /MD /EHs-
// Open-BFME5: ObjectCreationUpgrade constructor.
// Retail: grandbase ctor call at +0, then the middle base at +8 (args ctor
// call, interface vtable pairs at +0x14/+0x18, middle finals and fields 0,
// -1, -1), then this class's fields (+0x28, byte +0x2C) and the four
// most-derived vtable stores (+0x00, +0x14, +0x18, +0x08).

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva001B2AC0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119ed0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EE0@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f00@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f10@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f20@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F40ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F50ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F60ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F70ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F80ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F90ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fa0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fb0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FC0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FD0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FE0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A000ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A010ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A020ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A030ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A040ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A050ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A060ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A070ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a080@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a090@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0A0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0B0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0C0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a0d0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0E0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0F0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A100ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001B2AE0Noop@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0011A110NoOp@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d6bf0@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva002D6C10@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001B3010Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@Gen_002d6c30@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d6bd0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D6ED0@@QAEXPAVBfmeSeedTarget_NT@@@Z" )() throw( ... );
extern "C" void __identifier( "?getClassMemoryPool@ObjectCreationUpgrade@@CAPAVMemoryPool@@XZ" )() throw( ... );
extern "C" void __identifier( "?Rva002D6C20@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?rva002d70f0@Rva002D70F0Mux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )() throw( ... );
extern "C" void __identifier( "?isSubObjectsUpgrade@ObjectCreationUpgrade@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva002D9AC0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva002D6FE0@ObjectCreationUpgrade@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?removeUpgrade@ObjectCreationUpgrade@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Modified@ParameterClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?upgradeImplementation@ObjectCreationUpgrade@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeForward@Gen_002D6D00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva002D6D10@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002D6D30ChainedByte@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?go@Rva002D6D40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002d9b20@@QAEXXZ" )() throw( ... );

class OCU_GrandBase
{
public:
    OCU_GrandBase();
    virtual ~OCU_GrandBase();

private:
    unsigned int m_04;
public:
	BFME_TABLE_BASE
	virtual void oCU_GrandBaseSlot01() = 0;
	virtual void oCU_GrandBaseSlot02() = 0;
	virtual void oCU_GrandBaseSlot03() = 0;
	virtual void oCU_GrandBaseSlot04() = 0;
	virtual void oCU_GrandBaseSlot05() = 0;
	virtual void oCU_GrandBaseSlot06() = 0;
	virtual void oCU_GrandBaseSlot07() = 0;
	virtual void oCU_GrandBaseSlot08() = 0;
	virtual void oCU_GrandBaseSlot09() = 0;
	virtual void oCU_GrandBaseSlot10() = 0;
	virtual void oCU_GrandBaseSlot11() = 0;
	virtual void oCU_GrandBaseSlot12() = 0;
	virtual void oCU_GrandBaseSlot13() = 0;
	virtual void oCU_GrandBaseSlot14() = 0;
	virtual void oCU_GrandBaseSlot15() = 0;
};

class OCU_MidGrand
{
public:
    OCU_MidGrand(Thing *, const ModuleData *);
    virtual ~OCU_MidGrand();

private:
    // Retail 0x002D6DA8 calls ObjectModule constructor 0x00113C60
    // on the +8 base with the same Thing/ModuleData arguments.
    // Its 0x00113C83 store places ModuleData at this base+4.
    const ModuleData *m_moduleData;
    unsigned char m_pad[4];
public:
	BFME_TABLE_BASE
	virtual void oCU_MidGrandSlot01() = 0;
	virtual void oCU_MidGrandSlot02() = 0;
	virtual void oCU_MidGrandSlot03() = 0;
	virtual void oCU_MidGrandSlot04() = 0;
	virtual void oCU_MidGrandSlot05() = 0;
	virtual void oCU_MidGrandSlot06() = 0;
	virtual void oCU_MidGrandSlot07() = 0;
	virtual void oCU_MidGrandSlot08() = 0;
	virtual void oCU_MidGrandSlot09() = 0;
	virtual void oCU_MidGrandSlot10() = 0;
};

class OCU_Iface1
{
public:
    virtual ~OCU_Iface1();
public:
	BFME_TABLE_BASE
	virtual void oCU_Iface1Slot01() = 0;
	virtual void oCU_Iface1Slot02() = 0;
	virtual void oCU_Iface1Slot03() = 0;
	virtual void oCU_Iface1Slot04() = 0;
	virtual void oCU_Iface1Slot05() = 0;
	virtual void oCU_Iface1Slot06() = 0;
	virtual void oCU_Iface1Slot07() = 0;
	virtual void oCU_Iface1Slot08() = 0;
	virtual void oCU_Iface1Slot09() = 0;
	virtual void oCU_Iface1Slot10() = 0;
	virtual void oCU_Iface1Slot11() = 0;
	virtual void oCU_Iface1Slot12() = 0;
	virtual void oCU_Iface1Slot13() = 0;
	virtual void oCU_Iface1Slot14() = 0;
	virtual void oCU_Iface1Slot15() = 0;
	virtual void oCU_Iface1Slot16() = 0;
	virtual void oCU_Iface1Slot17() = 0;
	virtual void oCU_Iface1Slot18() = 0;
	virtual void oCU_Iface1Slot19() = 0;
	virtual void oCU_Iface1Slot20() = 0;
	virtual void oCU_Iface1Slot21() = 0;
	virtual void oCU_Iface1Slot22() = 0;
	virtual void oCU_Iface1Slot23() = 0;
	virtual void oCU_Iface1Slot24() = 0;
	virtual void oCU_Iface1Slot25() = 0;
	virtual void oCU_Iface1Slot26() = 0;
	virtual void oCU_Iface1Slot27() = 0;
	virtual void oCU_Iface1Slot28() = 0;
	virtual void oCU_Iface1Slot29() = 0;
	virtual void oCU_Iface1Slot30() = 0;
	virtual void oCU_Iface1Slot31() = 0;
	virtual void oCU_Iface1Slot32() = 0;
	virtual void oCU_Iface1Slot33() = 0;
	virtual void oCU_Iface1Slot34() = 0;
	virtual void oCU_Iface1Slot35() = 0;
	virtual void oCU_Iface1Slot36() = 0;
	virtual void oCU_Iface1Slot37() = 0;
	virtual void oCU_Iface1Slot38() = 0;
	virtual void oCU_Iface1Slot39() = 0;
	virtual void oCU_Iface1Slot40() = 0;
};

class OCU_Iface2
{
public:
    virtual ~OCU_Iface2();
public:
	BFME_TABLE_BASE
	virtual void oCU_Iface2Slot01() = 0;
};

class OCU_MiddleBase : public OCU_MidGrand, public OCU_Iface1, public OCU_Iface2
{
public:
    OCU_MiddleBase(Thing *t, const ModuleData *m)
        : OCU_MidGrand(t, m), m_1C(0), m_20(-1), m_24(-1) {}
    virtual ~OCU_MiddleBase();

private:
    unsigned int m_1C;
    int m_20;
    int m_24;
public:
	BFME_TABLE_SLOT( oCU_MidGrandSlot01, OCU_MidGrand, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot02, OCU_MidGrand, "?name@Rva001B3010Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot03, OCU_MidGrand, "?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot05, OCU_MidGrand, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot06, OCU_MidGrand, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot07, OCU_MidGrand, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot08, OCU_MidGrand, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot09, OCU_MidGrand, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot10, OCU_MidGrand, "?m@Gen_0011a120@@QAEIXZ" )
public:
	BFME_TABLE_SLOT( oCU_Iface2Slot01, OCU_Iface2, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( oCU_Iface1Slot01, OCU_Iface1, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot02, OCU_Iface1, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot03, OCU_Iface1, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot04, OCU_Iface1, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot05, OCU_Iface1, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot06, OCU_Iface1, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot07, OCU_Iface1, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot08, OCU_Iface1, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot09, OCU_Iface1, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot10, OCU_Iface1, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot11, OCU_Iface1, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot12, OCU_Iface1, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot13, OCU_Iface1, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot14, OCU_Iface1, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot15, OCU_Iface1, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot16, OCU_Iface1, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot17, OCU_Iface1, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot18, OCU_Iface1, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot19, OCU_Iface1, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot20, OCU_Iface1, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot21, OCU_Iface1, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot22, OCU_Iface1, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot23, OCU_Iface1, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot24, OCU_Iface1, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot25, OCU_Iface1, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot26, OCU_Iface1, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot27, OCU_Iface1, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot28, OCU_Iface1, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot29, OCU_Iface1, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot30, OCU_Iface1, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot31, OCU_Iface1, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot32, OCU_Iface1, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot33, OCU_Iface1, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot34, OCU_Iface1, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot35, OCU_Iface1, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot36, OCU_Iface1, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot37, OCU_Iface1, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot38, OCU_Iface1, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot39, OCU_Iface1, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( oCU_Iface1Slot40, OCU_Iface1, "?Rva0011A110NoOp@@YGXH@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ObjectCreationUpgrade.h
class ObjectCreationUpgrade : public OCU_GrandBase, public OCU_MiddleBase
{
public:
    ObjectCreationUpgrade(Thing *, const ModuleData *);

private:
    unsigned int m_28;
    bool m_2C;
public:
	BFME_TABLE_SLOT( oCU_GrandBaseSlot01, OCU_GrandBase, "?bfmeGoHG@BfmeThingHG@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot02, OCU_GrandBase, "?rva002d70f0@Rva002D70F0Mux@@QBE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot03, OCU_GrandBase, "?resetUpgrade@UpgradeMux@@UAE_NABV?$BitFlags@$0MA@@@@Z" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot04, OCU_GrandBase, "?isSubObjectsUpgrade@ObjectCreationUpgrade@@MAE_NXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot05, OCU_GrandBase, "?run@Rva002D9AC0@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot06, OCU_GrandBase, "?rva002D6FE0@ObjectCreationUpgrade@@UAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot07, OCU_GrandBase, "?removeUpgrade@ObjectCreationUpgrade@@UAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot08, OCU_GrandBase, "?Set_Modified@ParameterClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot09, OCU_GrandBase, "?upgradeImplementation@ObjectCreationUpgrade@@MAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot10, OCU_GrandBase, "?bfmeForward@Gen_002D6D00@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot11, OCU_GrandBase, "?go@Rva002D6D10@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot12, OCU_GrandBase, "?get@Rva002D6D30ChainedByte@@QBEEXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot13, OCU_GrandBase, "?go@Rva002D6D40@@QAEXXZ" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot14, OCU_GrandBase, "?bfmeSeed@Gen_002D9B90@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( oCU_GrandBaseSlot15, OCU_GrandBase, "?m@Gen_002d9b20@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( oCU_MidGrandSlot01, OCU_MidGrand, "?loadPostProcess@Gen_002d6c30@@MAEXXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot02, OCU_MidGrand, "?m@Gen_002d6bd0@@QAEIXZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot03, OCU_MidGrand, "?bfmeSeed@Gen_002D6ED0@@QAEXPAVBfmeSeedTarget_NT@@@Z" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot04, OCU_MidGrand, "?getClassMemoryPool@ObjectCreationUpgrade@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( oCU_MidGrandSlot08, OCU_MidGrand, "?Rva002D6C20@@YAXXZ" )
public:
	BFME_TABLE_SLOT( oCU_Iface1Slot08, OCU_Iface1, "?m@Gen_002d6bf0@@QAEPADXZ" )
	BFME_TABLE_SLOT( oCU_Iface1Slot09, OCU_Iface1, "?method@Rva002D6C10@@QBEPAXXZ" )
};

// ??0ObjectCreationUpgrade@@QAE@PAVThing@@PBVModuleData@@@Z
ObjectCreationUpgrade::ObjectCreationUpgrade(Thing *t, const ModuleData *m)
    : OCU_MiddleBase(t, m), m_28(0), m_2C(false)
{
}
