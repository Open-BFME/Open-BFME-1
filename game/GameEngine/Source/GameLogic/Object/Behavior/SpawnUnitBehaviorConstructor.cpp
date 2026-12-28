// cl: /DNDEBUG /MD /EHs-
// Open-BFME5: SpawnUnitBehavior constructor.
// Retail shape: grandbase ctor call with both args, interface-base vtable
// stores at +0x0C/+0x10, field inits (+0x18/+0x1C = -1, +0x14 = 0), vtable
// store for this class's own interface base at +0x20, then the four
// most-derived vtable stores and a byte copied from the object at this+4.
// /EHs- because retail has no unwind frame.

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
extern "C" void __identifier( "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )() throw( ... );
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
extern "C" void __identifier( "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020d170@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_0020D2B0@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@SpawnUnitBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );

class SpawnUnitBehaviorGrandBase
{
public:
    SpawnUnitBehaviorGrandBase(Thing *, const ModuleData *);
    virtual ~SpawnUnitBehaviorGrandBase();

protected:
    // ObjectModule constructor 0x00113C60 receives the same ModuleData
    // second argument and stores it at +4 (0x00113C83), as in Module.h.
    const ModuleData *m_moduleData;

private:
    unsigned char m_pad[4];
public:
	BFME_TABLE_BASE
	virtual void spawnUnitBehaviorGrandBaseSlot01() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot02() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot03() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot04() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot05() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot06() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot07() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot08() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot09() = 0;
	virtual void spawnUnitBehaviorGrandBaseSlot10() = 0;
};

class SpawnUnitBehaviorIface1
{
public:
    virtual ~SpawnUnitBehaviorIface1();
public:
	BFME_TABLE_BASE
	virtual void spawnUnitBehaviorIface1Slot01() = 0;
	virtual void spawnUnitBehaviorIface1Slot02() = 0;
	virtual void spawnUnitBehaviorIface1Slot03() = 0;
	virtual void spawnUnitBehaviorIface1Slot04() = 0;
	virtual void spawnUnitBehaviorIface1Slot05() = 0;
	virtual void spawnUnitBehaviorIface1Slot06() = 0;
	virtual void spawnUnitBehaviorIface1Slot07() = 0;
	virtual void spawnUnitBehaviorIface1Slot08() = 0;
	virtual void spawnUnitBehaviorIface1Slot09() = 0;
	virtual void spawnUnitBehaviorIface1Slot10() = 0;
	virtual void spawnUnitBehaviorIface1Slot11() = 0;
	virtual void spawnUnitBehaviorIface1Slot12() = 0;
	virtual void spawnUnitBehaviorIface1Slot13() = 0;
	virtual void spawnUnitBehaviorIface1Slot14() = 0;
	virtual void spawnUnitBehaviorIface1Slot15() = 0;
	virtual void spawnUnitBehaviorIface1Slot16() = 0;
	virtual void spawnUnitBehaviorIface1Slot17() = 0;
	virtual void spawnUnitBehaviorIface1Slot18() = 0;
	virtual void spawnUnitBehaviorIface1Slot19() = 0;
	virtual void spawnUnitBehaviorIface1Slot20() = 0;
	virtual void spawnUnitBehaviorIface1Slot21() = 0;
	virtual void spawnUnitBehaviorIface1Slot22() = 0;
	virtual void spawnUnitBehaviorIface1Slot23() = 0;
	virtual void spawnUnitBehaviorIface1Slot24() = 0;
	virtual void spawnUnitBehaviorIface1Slot25() = 0;
	virtual void spawnUnitBehaviorIface1Slot26() = 0;
	virtual void spawnUnitBehaviorIface1Slot27() = 0;
	virtual void spawnUnitBehaviorIface1Slot28() = 0;
	virtual void spawnUnitBehaviorIface1Slot29() = 0;
	virtual void spawnUnitBehaviorIface1Slot30() = 0;
	virtual void spawnUnitBehaviorIface1Slot31() = 0;
	virtual void spawnUnitBehaviorIface1Slot32() = 0;
	virtual void spawnUnitBehaviorIface1Slot33() = 0;
	virtual void spawnUnitBehaviorIface1Slot34() = 0;
	virtual void spawnUnitBehaviorIface1Slot35() = 0;
	virtual void spawnUnitBehaviorIface1Slot36() = 0;
	virtual void spawnUnitBehaviorIface1Slot37() = 0;
	virtual void spawnUnitBehaviorIface1Slot38() = 0;
	virtual void spawnUnitBehaviorIface1Slot39() = 0;
	virtual void spawnUnitBehaviorIface1Slot40() = 0;
};

class SpawnUnitBehaviorIface2
{
public:
    virtual ~SpawnUnitBehaviorIface2();
public:
	BFME_TABLE_BASE
	virtual void spawnUnitBehaviorIface2Slot01() = 0;
};

class SpawnUnitBehaviorIface3
{
public:
    virtual ~SpawnUnitBehaviorIface3();
};

class SpawnUnitBehaviorBase : public SpawnUnitBehaviorGrandBase, public SpawnUnitBehaviorIface1, public SpawnUnitBehaviorIface2
{
public:
    SpawnUnitBehaviorBase(Thing *t, const ModuleData *moduleData)
        : SpawnUnitBehaviorGrandBase(t, moduleData), m_14(0), m_18(-1), m_1C(-1) {}
    virtual ~SpawnUnitBehaviorBase();

private:
    unsigned int m_14;
    int m_18;
    int m_1C;
};

class SpawnUnitBehavior : public SpawnUnitBehaviorBase, public SpawnUnitBehaviorIface3
{
public:
    SpawnUnitBehavior(Thing *, const ModuleData *);

private:
    // Factory 0x00125D70 -> callback 0x0020D260 binds SpawnOnce at
    // ModuleData+0x1c to parseBool (table RVA 0x00CA7008). Retail
    // 0x0020D147/0x0020D14A copies that byte into this+0x24.
    unsigned char m_spawnOnce;
public:
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot01, SpawnUnitBehaviorGrandBase, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot02, SpawnUnitBehaviorGrandBase, "?m@Gen_0020d170@@QAEIXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot03, SpawnUnitBehaviorGrandBase, "?bfmeSeed@Gen_0020D2B0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot04, SpawnUnitBehaviorGrandBase, "?getModuleNameKey@SpawnUnitBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot05, SpawnUnitBehaviorGrandBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot06, SpawnUnitBehaviorGrandBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot07, SpawnUnitBehaviorGrandBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot08, SpawnUnitBehaviorGrandBase, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot09, SpawnUnitBehaviorGrandBase, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( spawnUnitBehaviorGrandBaseSlot10, SpawnUnitBehaviorGrandBase, "?m@Gen_0011a120@@QAEIXZ" )
public:
	BFME_TABLE_SLOT( spawnUnitBehaviorIface2Slot01, SpawnUnitBehaviorIface2, "?getDisabledTypesToProcess@PropagandaTowerBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
public:
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot01, SpawnUnitBehaviorIface1, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot02, SpawnUnitBehaviorIface1, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot03, SpawnUnitBehaviorIface1, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot04, SpawnUnitBehaviorIface1, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot05, SpawnUnitBehaviorIface1, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot06, SpawnUnitBehaviorIface1, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot07, SpawnUnitBehaviorIface1, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot08, SpawnUnitBehaviorIface1, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot09, SpawnUnitBehaviorIface1, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot10, SpawnUnitBehaviorIface1, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot11, SpawnUnitBehaviorIface1, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot12, SpawnUnitBehaviorIface1, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot13, SpawnUnitBehaviorIface1, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot14, SpawnUnitBehaviorIface1, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot15, SpawnUnitBehaviorIface1, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot16, SpawnUnitBehaviorIface1, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot17, SpawnUnitBehaviorIface1, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot18, SpawnUnitBehaviorIface1, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot19, SpawnUnitBehaviorIface1, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot20, SpawnUnitBehaviorIface1, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot21, SpawnUnitBehaviorIface1, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot22, SpawnUnitBehaviorIface1, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot23, SpawnUnitBehaviorIface1, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot24, SpawnUnitBehaviorIface1, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot25, SpawnUnitBehaviorIface1, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot26, SpawnUnitBehaviorIface1, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot27, SpawnUnitBehaviorIface1, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot28, SpawnUnitBehaviorIface1, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot29, SpawnUnitBehaviorIface1, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot30, SpawnUnitBehaviorIface1, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot31, SpawnUnitBehaviorIface1, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot32, SpawnUnitBehaviorIface1, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot33, SpawnUnitBehaviorIface1, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot34, SpawnUnitBehaviorIface1, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot35, SpawnUnitBehaviorIface1, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot36, SpawnUnitBehaviorIface1, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot37, SpawnUnitBehaviorIface1, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot38, SpawnUnitBehaviorIface1, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot39, SpawnUnitBehaviorIface1, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( spawnUnitBehaviorIface1Slot40, SpawnUnitBehaviorIface1, "?Rva0011A110NoOp@@YGXH@Z" )
};

// ??0SpawnUnitBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
SpawnUnitBehavior::SpawnUnitBehavior(Thing *t, const ModuleData *moduleData)
    : SpawnUnitBehaviorBase(t, moduleData)
{
    m_spawnOnce = *(reinterpret_cast<const unsigned char *>(m_moduleData) + 0x1C);
}
