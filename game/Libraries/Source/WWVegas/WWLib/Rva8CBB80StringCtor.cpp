// ??0Rva8CBB80Derived@@QAE@VBfmeStrVKI@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// readable by-value string constructor, retail 0x008CBBF0 (131 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?m@Gen_00122d40@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008A6410HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGetOrCreateDefault@Rva008A78D0Owner@@QAEPAXHPAPAX@Z")() throw(...);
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
extern "C" void __identifier("?rva008A4960@Rva8CBB80Derived@@UAE_NPAXPAVRva8CBB80FieldString@@PAVRva8CD130Value@@@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);

class __declspec(novtable) Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned int id, int kind);
	__forceinline virtual ~Rva00899F00Base() { union { void (*raw)(); void (Rva00899F00Base::*call)(); } u; u.raw = __identifier("?m@Gen_00122d40@@QAEXXZ"); (this->*u.call)(); }

private:
	char _bfme_base_slice[0x1c];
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

struct BfmeHdrVKI
{
	unsigned short m_count;
};

// VA 0x01337A30 is Apt.cpp's ?g_rva01337A30AllocPair@@3PAUBfmeStringPool3AF0@@A (data_rows).
struct BfmeStringPool3AF0 { void *m_alloc; void (__cdecl *m_free)(void *storage); };
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
	BfmeStrVKI()
	{
		bfmeSetVKI("Error");
	}
	BfmeStrVKI(const BfmeStrVKI &other)
	{
		BfmeHdrVKI *data = other.m_data;
		m_data = data;
		++data->m_count;
	}
	~BfmeStrVKI()
	{
		BfmeHdrVKI *data = m_data;
		--data->m_count;
		if (data->m_count == 0)
			g_rva01337A30AllocPair->m_free(data);
	}
	void bfmeSetVKI(const char *s);

private:
	BfmeHdrVKI *m_data;
};

class Rva8CBB80Derived : public Rva00899F00Base
{
public:
	Rva8CBB80Derived(BfmeStrVKI name);

private:
	BfmeStrVKI m_first;
	BfmeStrVKI m_second;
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
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?bfmeGetOrCreateDefault@Rva008A78D0Owner@@QAEPAXHPAPAX@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899F00Base, "?rva008A4960@Rva8CBB80Derived@@UAE_NPAXPAVRva8CBB80FieldString@@PAVRva8CD130Value@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899F00Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva008A6410HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899F00Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899F00Base, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva00899F00Base, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva00899F00Base, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva00899F00Base, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Rva8CBB80Derived::Rva8CBB80Derived(BfmeStrVKI name) :
	Rva00899F00Base(0x29, 8),
	m_first(name),
	m_second()
{
}
