// cl: /DNDEBUG /MD /EHs-
// Open-BFME5: lift GiveUpgradeUpdate ctor __emit thunk to clean C++.
// Retail shape: out-of-line base ctor call with both args, zero the three
// fields at +0xE8/+0xE9/+0xEC, then the four most-derived vtable stores at
// +0x00/+0x0C/+0x10/+0x20. The +0x20 subobject is a polymorphic member.
// /EHs- because retail has no unwind frame.

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?get@Rva002577F0True@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257800ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257850Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00257810False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00257820Pop4@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )() throw( ... );
extern "C" void __identifier( "?eq@Rva00257880@@QBE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0025DDB0@BfmeOwnerXR@@QAE_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0025DA00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0025DA40@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@GiveUpgradeUpdate@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeResetAS@BfmeHostAS@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo940B@BfmeThing940B@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?continuePreparation@SpecialAbilityUpdate@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?runAt0025E610@Rva0025E610Owner@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00257860Dword@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )() throw( ... );

class GiveUpgradeUpdateGrandBase
{
public:
    GiveUpgradeUpdateGrandBase(Thing *, const ModuleData *);
    virtual ~GiveUpgradeUpdateGrandBase();

private:
    unsigned char m_pad[8];
public:
	BFME_TABLE_BASE
	virtual void giveUpgradeUpdateGrandBaseSlot01() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot02() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot03() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot04() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot05() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot06() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot07() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot08() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot09() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot10() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot11() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot12() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot13() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot14() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot15() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot16() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot17() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot18() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot19() = 0;
	virtual void giveUpgradeUpdateGrandBaseSlot20() = 0;
};

class GiveUpgradeUpdateIface1
{
public:
    virtual ~GiveUpgradeUpdateIface1();
public:
	BFME_TABLE_BASE
	virtual void giveUpgradeUpdateIface1Slot01() = 0;
	virtual void giveUpgradeUpdateIface1Slot02() = 0;
	virtual void giveUpgradeUpdateIface1Slot03() = 0;
	virtual void giveUpgradeUpdateIface1Slot04() = 0;
	virtual void giveUpgradeUpdateIface1Slot05() = 0;
	virtual void giveUpgradeUpdateIface1Slot06() = 0;
	virtual void giveUpgradeUpdateIface1Slot07() = 0;
	virtual void giveUpgradeUpdateIface1Slot08() = 0;
	virtual void giveUpgradeUpdateIface1Slot09() = 0;
	virtual void giveUpgradeUpdateIface1Slot10() = 0;
	virtual void giveUpgradeUpdateIface1Slot11() = 0;
	virtual void giveUpgradeUpdateIface1Slot12() = 0;
	virtual void giveUpgradeUpdateIface1Slot13() = 0;
	virtual void giveUpgradeUpdateIface1Slot14() = 0;
	virtual void giveUpgradeUpdateIface1Slot15() = 0;
	virtual void giveUpgradeUpdateIface1Slot16() = 0;
	virtual void giveUpgradeUpdateIface1Slot17() = 0;
	virtual void giveUpgradeUpdateIface1Slot18() = 0;
	virtual void giveUpgradeUpdateIface1Slot19() = 0;
	virtual void giveUpgradeUpdateIface1Slot20() = 0;
	virtual void giveUpgradeUpdateIface1Slot21() = 0;
	virtual void giveUpgradeUpdateIface1Slot22() = 0;
	virtual void giveUpgradeUpdateIface1Slot23() = 0;
	virtual void giveUpgradeUpdateIface1Slot24() = 0;
	virtual void giveUpgradeUpdateIface1Slot25() = 0;
	virtual void giveUpgradeUpdateIface1Slot26() = 0;
	virtual void giveUpgradeUpdateIface1Slot27() = 0;
	virtual void giveUpgradeUpdateIface1Slot28() = 0;
	virtual void giveUpgradeUpdateIface1Slot29() = 0;
	virtual void giveUpgradeUpdateIface1Slot30() = 0;
	virtual void giveUpgradeUpdateIface1Slot31() = 0;
	virtual void giveUpgradeUpdateIface1Slot32() = 0;
	virtual void giveUpgradeUpdateIface1Slot33() = 0;
	virtual void giveUpgradeUpdateIface1Slot34() = 0;
	virtual void giveUpgradeUpdateIface1Slot35() = 0;
	virtual void giveUpgradeUpdateIface1Slot36() = 0;
	virtual void giveUpgradeUpdateIface1Slot37() = 0;
	virtual void giveUpgradeUpdateIface1Slot38() = 0;
	virtual void giveUpgradeUpdateIface1Slot39() = 0;
	virtual void giveUpgradeUpdateIface1Slot40() = 0;
};

class GiveUpgradeUpdateIface2
{
public:
    virtual ~GiveUpgradeUpdateIface2();

private:
    unsigned char m_pad[0xC];
public:
	BFME_TABLE_BASE
	virtual void giveUpgradeUpdateIface2Slot01() = 0;
};

class GiveUpgradeUpdateIface3
{
public:
    GiveUpgradeUpdateIface3() {}
    virtual ~GiveUpgradeUpdateIface3();
public:
	BFME_TABLE_BASE
	virtual void giveUpgradeUpdateIface3Slot01() = 0;
	virtual void giveUpgradeUpdateIface3Slot02() = 0;
	virtual void giveUpgradeUpdateIface3Slot03() = 0;
	virtual void giveUpgradeUpdateIface3Slot04() = 0;
	virtual void giveUpgradeUpdateIface3Slot05() = 0;
	virtual void giveUpgradeUpdateIface3Slot06() = 0;
	virtual void giveUpgradeUpdateIface3Slot07() = 0;
	virtual void giveUpgradeUpdateIface3Slot08() = 0;
};

class SpecialAbilityUpdate : public GiveUpgradeUpdateGrandBase, public GiveUpgradeUpdateIface1, public GiveUpgradeUpdateIface2, public GiveUpgradeUpdateIface3
{
public:
    SpecialAbilityUpdate(Thing *, const ModuleData *);
    virtual ~SpecialAbilityUpdate();

private:
    unsigned char m_pad[0xC4];
};

class GiveUpgradeUpdate : public SpecialAbilityUpdate
{
public:
    GiveUpgradeUpdate(Thing *, const ModuleData *);

protected:
    __declspec(noinline) virtual ~GiveUpgradeUpdate();

private:
    bool m_e8;
    bool m_e9;
    unsigned char m_pad2[2];
    unsigned int m_ec;
public:
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot01, GiveUpgradeUpdateGrandBase, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot02, GiveUpgradeUpdateGrandBase, "?name@Rva0025DA00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot03, GiveUpgradeUpdateGrandBase, "?bfmeSeed@Gen_0025DA40@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot04, GiveUpgradeUpdateGrandBase, "?getModuleNameKey@GiveUpgradeUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot05, GiveUpgradeUpdateGrandBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot06, GiveUpgradeUpdateGrandBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot07, GiveUpgradeUpdateGrandBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot08, GiveUpgradeUpdateGrandBase, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot09, GiveUpgradeUpdateGrandBase, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot10, GiveUpgradeUpdateGrandBase, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot11, GiveUpgradeUpdateGrandBase, "?bfmeResetAS@BfmeHostAS@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot12, GiveUpgradeUpdateGrandBase, "?bfmeGo940B@BfmeThing940B@@QAEDXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot13, GiveUpgradeUpdateGrandBase, "?startPreparation@SpecialAbilityUpdate@@QAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot14, GiveUpgradeUpdateGrandBase, "?continuePreparation@SpecialAbilityUpdate@@MAE_NXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot15, GiveUpgradeUpdateGrandBase, "?runAt0025E610@Rva0025E610Owner@@UAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot16, GiveUpgradeUpdateGrandBase, "?clear@Rva00257860Dword@@QAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot17, GiveUpgradeUpdateGrandBase, "?finishAbility@SpecialAbilityUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot18, GiveUpgradeUpdateGrandBase, "?bfmeAdvance@Rva0026C7C0Owner@@QAE_NXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot19, GiveUpgradeUpdateGrandBase, "?startPacking@SpecialAbilityUpdate@@QAEX_N@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateGrandBaseSlot20, GiveUpgradeUpdateGrandBase, "?startUnpacking@SpecialAbilityUpdate@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot01, GiveUpgradeUpdateIface1, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot02, GiveUpgradeUpdateIface1, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot03, GiveUpgradeUpdateIface1, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot04, GiveUpgradeUpdateIface1, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot05, GiveUpgradeUpdateIface1, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot06, GiveUpgradeUpdateIface1, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot07, GiveUpgradeUpdateIface1, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot08, GiveUpgradeUpdateIface1, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot09, GiveUpgradeUpdateIface1, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot10, GiveUpgradeUpdateIface1, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot11, GiveUpgradeUpdateIface1, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot12, GiveUpgradeUpdateIface1, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot13, GiveUpgradeUpdateIface1, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot14, GiveUpgradeUpdateIface1, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot15, GiveUpgradeUpdateIface1, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot16, GiveUpgradeUpdateIface1, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot17, GiveUpgradeUpdateIface1, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot18, GiveUpgradeUpdateIface1, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot19, GiveUpgradeUpdateIface1, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot20, GiveUpgradeUpdateIface1, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot21, GiveUpgradeUpdateIface1, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot22, GiveUpgradeUpdateIface1, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot23, GiveUpgradeUpdateIface1, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot24, GiveUpgradeUpdateIface1, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot25, GiveUpgradeUpdateIface1, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot26, GiveUpgradeUpdateIface1, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot27, GiveUpgradeUpdateIface1, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot28, GiveUpgradeUpdateIface1, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot29, GiveUpgradeUpdateIface1, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot30, GiveUpgradeUpdateIface1, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot31, GiveUpgradeUpdateIface1, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot32, GiveUpgradeUpdateIface1, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot33, GiveUpgradeUpdateIface1, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot34, GiveUpgradeUpdateIface1, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot35, GiveUpgradeUpdateIface1, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot36, GiveUpgradeUpdateIface1, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot37, GiveUpgradeUpdateIface1, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot38, GiveUpgradeUpdateIface1, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot39, GiveUpgradeUpdateIface1, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface1Slot40, GiveUpgradeUpdateIface1, "?Rva0011A110NoOp@@YGXH@Z" )
public:
	BFME_TABLE_SLOT( giveUpgradeUpdateIface2Slot01, GiveUpgradeUpdateIface2, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot01, GiveUpgradeUpdateIface3, "?get@Rva002577F0True@@SA_NXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot02, GiveUpgradeUpdateIface3, "?get@Rva00257800ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot03, GiveUpgradeUpdateIface3, "?Rva00257850Zero@@YAHXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot04, GiveUpgradeUpdateIface3, "?get@Rva00257810False@@SA_NXZ" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot05, GiveUpgradeUpdateIface3, "?Rva00257820Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot06, GiveUpgradeUpdateIface3, "?isPowerCurrentlyInUse@SpecialAbilityUpdate@@UBE_NPBVCommandButton@@@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot07, GiveUpgradeUpdateIface3, "?eq@Rva00257880@@QBE_NH@Z" )
	BFME_TABLE_SLOT( giveUpgradeUpdateIface3Slot08, GiveUpgradeUpdateIface3, "?Rva0025DDB0@BfmeOwnerXR@@QAE_NPAX@Z" )
};

// ??0GiveUpgradeUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
GiveUpgradeUpdate::GiveUpgradeUpdate(Thing *t, const ModuleData *m)
    : SpecialAbilityUpdate(t, m), m_e8(false), m_e9(false), m_ec(0)
{
}

GiveUpgradeUpdate::~GiveUpgradeUpdate()
{
}
