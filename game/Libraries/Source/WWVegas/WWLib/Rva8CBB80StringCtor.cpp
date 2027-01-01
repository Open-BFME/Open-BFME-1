// ??0Rva8CBB80Derived@@QAE@VBfmeStrVKI@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// readable by-value string constructor, retail 0x008CBBF0 (131 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?m@Gen_00122d40@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008A6410HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slotAt38@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?slotAt30@AptValue@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGetOrCreateDefault@Rva008A78D0Owner@@QAEPAXHPAPAX@Z")() throw(...);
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
extern "C" void __identifier("?rva008A4960@Rva8CBB80Derived@@UAE_NPAXPAVRva8CBB80FieldString@@PAVRva8CD130Value@@@Z")() throw(...);
extern "C" void __identifier("?slotAt20@AptObject@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?slotAt14@AptObject@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?slotAt24@AptObject@@UAE_NXZ")() throw(...);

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
	BFME_TABLE_SLOT( tableSlot01, Rva00899F00Base, "?Release@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00899F00Base, "?slotAt08@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899F00Base, "?slotAt0C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899F00Base, "?slotAt10@AptObject@@UAEPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00899F00Base, "?slotAt14@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899F00Base, "?slotAt18@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899F00Base, "?slotAt1C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899F00Base, "?slotAt20@AptObject@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899F00Base, "?slotAt24@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899F00Base, "?bfmeGetOrCreateDefault@Rva008A78D0Owner@@QAEPAXHPAPAX@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899F00Base, "?rva008A4960@Rva8CBB80Derived@@UAE_NPAXPAVRva8CBB80FieldString@@PAVRva8CD130Value@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899F00Base, "?slotAt30@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899F00Base, "??_GRva008A6410HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899F00Base, "?slotAt38@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899F00Base, "?slotAt3C@AptObject@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, Rva00899F00Base, "?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( tableSlot17, Rva00899F00Base, "?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z" )
	BFME_TABLE_SLOT( tableSlot18, Rva00899F00Base, "?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z" )
};

Rva8CBB80Derived::Rva8CBB80Derived(BfmeStrVKI name) :
	Rva00899F00Base(0x29, 8),
	m_first(name),
	m_second()
{
}
