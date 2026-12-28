// Four destructors that unwind one member and then chain to a real base.
//
// Each is empty in source. The member at the class's own offset is destroyed
// first with the state word at zero, then the base destructor runs on this
// with the state back at -1; unlike the folded cases nearby, these bases are
// out of line, so the second call is a call and not another vftable store.
//
// The member offset is the base's width, and it is the only thing separating
// the four: 0x0C for the small base, then 0x9C, 0xB4 and 0x15C, which is why
// one body is three bytes shorter than the other three.


#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva001487F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEXBa@BfmeThingEXBa@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeReportCG@BfmeOwnCG@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?body@Rva004286E0Body@@QAEXHHHH@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva004286F0Owner@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?select@Rva000B5A10BitSelectPointer@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva00076B60@@UAEXXZ")() throw(...);

class BfmeDtorMemberC
{
public:
	~BfmeDtorMemberC(void);				// retail 0x00887940

private:
	int m_bfmeValue;
};

class BfmeDtorMemberF
{
public:
	~BfmeDtorMemberF(void);				// retail 0x00013AFC

private:
	int m_bfmeValue;
};

class BfmeDtorBaseF
{
public:
	virtual ~BfmeDtorBaseF(void);				// retail 0x009A1A40

private:
	char m_bfmePad[0x8];					// +0x04
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
};

class BfmeDtorBaseG
{
public:
	virtual ~BfmeDtorBaseG(void);				// retail 0x0004243D

private:
	char m_bfmePad[0x98];					// +0x04
public:
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
};

class BfmeDtorBaseH
{
public:
	virtual ~BfmeDtorBaseH(void);				// retail 0x000033F0

private:
	char m_bfmePad[0xB0];					// +0x04
public:
	BFME_TABLE_BASE
	virtual void table3Slot01() = 0;
	virtual void table3Slot02() = 0;
	virtual void table3Slot03() = 0;
	virtual void table3Slot04() = 0;
};

class BfmeDtorBaseI
{
public:
	virtual ~BfmeDtorBaseI(void);				// retail 0x0002C71E

private:
	char m_bfmePad[0x158];					// +0x04
public:
	BFME_TABLE_BASE
	virtual void table4Slot01() = 0;
	virtual void table4Slot02() = 0;
	virtual void table4Slot03() = 0;
	virtual void table4Slot04() = 0;
	virtual void table4Slot05() = 0;
	virtual void table4Slot06() = 0;
	virtual void table4Slot07() = 0;
	virtual void table4Slot08() = 0;
	virtual void table4Slot09() = 0;
	virtual void table4Slot10() = 0;
	virtual void table4Slot11() = 0;
	virtual void table4Slot12() = 0;
	virtual void table4Slot13() = 0;
	virtual void table4Slot14() = 0;
	virtual void table4Slot15() = 0;
	virtual void table4Slot16() = 0;
};

class Gen_00076C80 : public BfmeDtorBaseF
{
public:
	virtual ~Gen_00076C80(void);

private:
	BfmeDtorMemberF m_bfmeMember;				// +0x0C
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeDtorBaseF, "?Rva001487F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeDtorBaseF, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeDtorBaseF, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeDtorBaseF, "?bfmeGoEXBa@BfmeThingEXBa@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeDtorBaseF, "?update@Rva00076B60@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeDtorBaseF, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, BfmeDtorBaseF, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeDtorBaseF, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Gen_000B5240 : public BfmeDtorBaseG
{
public:
	virtual ~Gen_000B5240(void);

private:
	BfmeDtorMemberC m_bfmeMember;				// +0x9C
public:
	BFME_TABLE_SLOT( table2Slot01, BfmeDtorBaseG, "?select@Rva000B5A10BitSelectPointer@@QAEPAXXZ" )
};

class Gen_00428730 : public BfmeDtorBaseH
{
public:
	virtual ~Gen_00428730(void);

private:
	BfmeDtorMemberC m_bfmeMember;				// +0xB4
public:
	BFME_TABLE_SLOT( table3Slot01, BfmeDtorBaseH, "?body@Rva004286E0Body@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( table3Slot02, BfmeDtorBaseH, "?method@Rva004286F0Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( table3Slot03, BfmeDtorBaseH, "?bfmeReportCG@BfmeOwnCG@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( table3Slot04, BfmeDtorBaseH, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

class Gen_0077DD80 : public BfmeDtorBaseI
{
public:
	virtual ~Gen_0077DD80(void);

private:
	BfmeDtorMemberC m_bfmeMember;				// +0x15C
public:
	BFME_TABLE_SLOT( table4Slot01, BfmeDtorBaseI, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( table4Slot02, BfmeDtorBaseI, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( table4Slot03, BfmeDtorBaseI, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( table4Slot04, BfmeDtorBaseI, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( table4Slot05, BfmeDtorBaseI, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( table4Slot06, BfmeDtorBaseI, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( table4Slot07, BfmeDtorBaseI, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( table4Slot08, BfmeDtorBaseI, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( table4Slot09, BfmeDtorBaseI, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( table4Slot10, BfmeDtorBaseI, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( table4Slot11, BfmeDtorBaseI, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( table4Slot12, BfmeDtorBaseI, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( table4Slot13, BfmeDtorBaseI, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( table4Slot14, BfmeDtorBaseI, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( table4Slot15, BfmeDtorBaseI, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( table4Slot16, BfmeDtorBaseI, "?get@Rva006BFE90@@QBEEXZ" )
};

// ??1Gen_00076C80@@UAE@XZ
Gen_00076C80::~Gen_00076C80(void)
{
}

// ??1Gen_000B5240@@UAE@XZ
Gen_000B5240::~Gen_000B5240(void)
{
}

// ??1Gen_00428730@@UAE@XZ
Gen_00428730::~Gen_00428730(void)
{
}

// ??1Gen_0077DD80@@UAE@XZ
Gen_0077DD80::~Gen_0077DD80(void)
{
}
