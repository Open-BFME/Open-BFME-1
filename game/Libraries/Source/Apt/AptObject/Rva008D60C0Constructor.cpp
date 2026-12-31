// ??0Rva01137770Value@@QAE@IIPAVRvaD60Virtual@@@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x008D60C0 (414 bytes, ret 0xC): constructor of an Apt script value
// of kind 0xA. The matched callers BfmeB1055::bfmeGo1055B and bfmeGo1055C reach
// it as their base constructor and add one field at +0x30 behind it.
//
// The value and object base constructors (the bodies at 0x00899560 and
// 0x00899F00) are inlined here with kind 0xA and state 8. The constructor then
// keeps its three arguments, picks the node found by the parent walk or the
// undefined value, and builds a holder object whose link gets the held value of
// the entry registered under the create tag. No trusted name is known for the
// class, so it is named after its vtable (VA 0x01137770).

#include "../Rva00899F00Base.h"

extern "C" void __identifier("??_GRva008D6260HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeAt1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeDrop@Rva008D6010Node@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeRelease1222@BfmeA1222@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSize1223@BfmeA1223@@QAEHXZ")() throw(...);
extern "C" void __identifier("?set@Rva008D5E60@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeIncrementPacked@Gen_008D5F40@@QAEXXZ")() throw(...);

struct RvaD60Link;

class RvaD60Virtual
{
public:
	virtual void retain();
	virtual void release();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual bool slot05();
	virtual RvaD60Link *slot06();

	bool isUndefined() const
	{
		return ((unsigned char)~(m_kind >> 15) & 1) != 0;
	}

	unsigned int m_kind;
};

// A held pointer keeps the answer of slot05 in bit 0.
struct RvaD60Link
{
	RvaD60Virtual *held() const
	{
		return (RvaD60Virtual *)((unsigned int)m_value08 & ~1u);
	}

	void hold(RvaD60Virtual *value)
	{
		RvaD60Virtual *old = held();
		if (value)
			value->retain();
		if (old)
			old->release();
		if (!value)
		{
			m_value08 = 0;
		}
		else
		{
			RvaD60Virtual *stored = value;
			if (value->slot05() == true)
				stored = (RvaD60Virtual *)((unsigned int)stored | 1);
			m_value08 = stored;
		}
	}

	char m_padding00[8];
	RvaD60Virtual *m_value08;
};

inline RvaD60Virtual *Q4Sub00C9CC70::held() const
{
	return (RvaD60Virtual *)((unsigned int)m_third & ~1u);
}

// ?hold@Q4Sub00C9CC70@@QAEXPAVRvaD60Virtual@@@Z present-unmatched (inlined at 008D60C0, no separate address established)
inline void Q4Sub00C9CC70::hold(RvaD60Virtual *value)
{
	RvaD60Virtual *old = held();
	if (value)
		value->retain();
	if (old)
		old->release();
	if (!value)
	{
		m_third = 0;
	}
	else
	{
		RvaD60Virtual *stored = value;
		if (value->slot05() == true)
			stored = (RvaD60Virtual *)((unsigned int)stored | 1);
		m_third = stored;
	}
}

struct Rva008D20F0Node
{
	Rva008D20F0Node *walk();
};

class BfmeNestedBE
{
public:
	virtual void bfmeLinked1284();
};
extern BfmeNestedBE *Rva008930C0AptLookup(int value);

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};

struct Rva00899C20Registry
{
	char m_padding00[8];
	BfmeTab1024 m_table;
};

extern Rva00899C20Registry *g_Va013387D8;
extern char g_rva8D0D80CreateTag;

class Rva01137770Value : public Gen_uwm_00899380
{
public:
	Rva01137770Value(unsigned int first, unsigned int second, RvaD60Virtual *value);
	~Rva01137770Value();

private:
	unsigned int m_first;
	unsigned int m_second;
	RvaD60Virtual *m_value;
	RvaD60Virtual *m_lookup;
public:
	BFME_TABLE_SLOT( tableSlot00, Rva00899560Value, "?bfmeIncrementPacked@Gen_008D5F40@@QAEXXZ" )
	BFME_TABLE_SLOT( release, Rva00899560Value, "?bfmeDrop@Rva008D6010Node@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?bfmeSize1223@BfmeA1223@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?bfmeAt1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008D6260HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899560Value, "?set@Rva008D5E60@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899560Value, "?bfmeRelease1222@BfmeA1222@@QAEXXZ" )
	virtual void tableSlot19() = 0;
};

Rva01137770Value::Rva01137770Value(unsigned int first, unsigned int second, RvaD60Virtual *value)
	: Gen_uwm_00899380(8)
{
	m_first = first;
	m_value = value;
	value->retain();
	m_second = second;

	const int kind = value->m_kind & 0x3f;
	if (kind >= 0x0c && kind <= 0x13 && !value->isUndefined())
		m_lookup = (RvaD60Virtual *)((Rva008D20F0Node *)m_value)->walk();
	else
		m_lookup = (RvaD60Virtual *)Rva008930C0AptLookup(0);
	((BfmeNestedBE *)m_lookup)->bfmeLinked1284();

	Rva89ACB0Holder *holder = new Rva89ACB0Holder((BfmeHeld99CB0 *)this);
	m_sub.hold((RvaD60Virtual *)holder);

	((RvaD60Virtual *)holder)->slot06()->hold(
		((RvaD60Virtual *)g_Va013387D8->m_table.bfmeFind1024((int)&g_rva8D0D80CreateTag))
			->slot06()->held());
}
