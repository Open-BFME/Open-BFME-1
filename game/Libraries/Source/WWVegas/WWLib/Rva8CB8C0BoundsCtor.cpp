// ??0Rva8CB8C0Bounds@@QAE@HHHHHHH@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// readable bounds constructor, retail 0x008CB8C0 (304 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?m@Gen_00122d40@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008CB9F0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?rva008B73B0@@YGPAVRva00899FC0@@PAXPBURva008B73B0String@@@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

class __declspec(novtable) Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int id, int kind);
	__forceinline virtual ~Rva00899F00Base() { union { void (*raw)(); void (Rva00899F00Base::*call)(); } u; u.raw = __identifier("?m@Gen_00122d40@@QAEXXZ"); (this->*u.call)(); }

private:
	char m_base[0x1c];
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
};

struct Rva8CB8C0BoundsBlock
{
	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
};

void (__cdecl *g_rva8CB8C0InitBounds)(Rva8CB8C0BoundsBlock *, int);

class Rva8CB8C0Bounds : public Rva00899F00Base
{
public:
	Rva8CB8C0Bounds(int value18, int value14, int value10, int value08,
		int value04, int value00, int value1c);
	void apply(Rva8CB8C0BoundsBlock *first, Rva8CB8C0BoundsBlock *second,
		int offset);

private:
	Rva8CB8C0BoundsBlock m_first;
	Rva8CB8C0BoundsBlock m_second;
	int m_offset;
public:
	BFME_TABLE_SLOT( tableSlot01, Rva00899F00Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00899F00Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899F00Base, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899F00Base, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00899F00Base, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899F00Base, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899F00Base, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899F00Base, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899F00Base, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?rva008B73B0@@YGPAVRva00899FC0@@PAXPBURva008B73B0String@@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899F00Base, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899F00Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva008CB9F0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899F00Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899F00Base, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva00899F00Base, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva00899F00Base, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva00899F00Base, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Rva8CB8C0Bounds::Rva8CB8C0Bounds(int value18, int value14, int value10,
	int value08, int value04, int value00, int value1c) :
	Rva00899F00Base(0x1d, 8),
	m_offset(0)
{
	g_rva8CB8C0InitBounds(&m_first, 1);
	g_rva8CB8C0InitBounds(&m_second, 0);

	if (m_first.m_10 > m_second.m_10 ||
		(m_first.m_10 == m_second.m_10 && m_first.m_08 > m_second.m_08))
	{
		if (m_first.m_10 > m_second.m_10)
			m_offset = m_first.m_08 - m_second.m_08 + 24;
		else
			m_offset = m_first.m_08 - m_second.m_08;
	}
	else if (m_first.m_10 < m_second.m_10 ||
		(m_first.m_10 == m_second.m_10 && m_first.m_08 < m_second.m_08))
	{
		if (m_first.m_10 < m_second.m_10)
			m_offset = m_first.m_08 - m_second.m_08 - 24;
		else
			m_offset = m_first.m_08 - m_second.m_08;
	}

	m_first.m_18 = value18 == -1 ? m_first.m_18 : value18;
	m_first.m_14 = value14 == -1 ? m_first.m_14 : value14;
	m_first.m_10 = value10 == -1 ? m_first.m_10 : value10;
	m_first.m_08 = value08 == -1 ? m_first.m_08 : value08;
	m_first.m_04 = value04 == -1 ? m_first.m_04 : value04;
	m_first.m_00 = value00 == -1 ? m_first.m_00 : value00;
	m_first.m_1c = value1c == -1 ? m_first.m_1c : value1c;

	apply(&m_first, &m_second, m_offset);
}
