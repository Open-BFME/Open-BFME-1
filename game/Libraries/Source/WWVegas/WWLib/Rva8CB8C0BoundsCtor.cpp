// ??0Rva8CB8C0Bounds@@QAE@HHHHHHH@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// readable bounds constructor, retail 0x008CB8C0 (304 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRva008CB9F0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slotAt38@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt30@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt10@AptObject@@UAEPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt0C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z")() throw(...);
extern "C" void __identifier("?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z")() throw(...);
extern "C" void __identifier("?slotAt18@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt1C@AptObject@@UAEHXZ")() throw(...);
extern "C" void __identifier("?slotAt08@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z")() throw(...);
extern "C" void __identifier("?slotAt3C@AptObject@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Release@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt2C@AptValue@@UAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?rva008B73B0@@YGPAVRva00899FC0@@PAXPBURva008B73B0String@@@Z")() throw(...);
extern "C" void __identifier("?slotAt20@AptObject@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?slotAt14@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?slotAt24@AptObject@@UAE_NXZ")() throw(...);

class __declspec(novtable) Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int id, int kind);
	virtual ~Rva00899F00Base();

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
	BFME_TABLE_SLOT( tableSlot01, Rva00899F00Base, "?Release@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00899F00Base, "?slotAt08@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899F00Base, "?slotAt0C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899F00Base, "?slotAt10@AptObject@@UAEPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00899F00Base, "?slotAt14@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899F00Base, "?slotAt18@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899F00Base, "?slotAt1C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899F00Base, "?slotAt20@AptObject@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899F00Base, "?slotAt24@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?rva008B73B0@@YGPAVRva00899FC0@@PAXPBURva008B73B0String@@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899F00Base, "?slotAt2C@AptValue@@UAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899F00Base, "?slotAt30@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva008CB9F0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899F00Base, "?slotAt38@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899F00Base, "?slotAt3C@AptObject@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva00899F00Base, "?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva00899F00Base, "?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva00899F00Base, "?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z" )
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
