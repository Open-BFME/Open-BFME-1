
extern const char g_Rva0107301CEmptyString[];

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BfmeValueBUE
{
public:
	__forceinline BfmeValueBUE() {}
	__forceinline BfmeValueBUE(const BfmeValueBUE &other) :
		m_value(other.m_value)
	{
	}

	int m_value;
};

class BfmeInnerBUE
{
public:
	virtual void bfmeSpareBUE0();
	virtual void bfmeRunBUE(void *what);
	virtual void bfmeSpareBUE2();
	virtual void bfmeSpareBUE3();
	virtual void bfmeSpareBUE4();
	virtual void bfmeSpareBUE5();
	virtual void bfmeSpareBUE6();
	virtual void bfmeSpareBUE7();
	virtual void bfmeSpareBUE8();
	virtual void bfmeSpareBUE9();
	virtual void bfmeSpareBUE10();
	virtual void bfmeSpareBUE11();
	virtual void bfmeSpareBUE12();
	virtual void bfmeSpareBUE13();
	virtual BfmeValueBUE bfmeGetValueBUE();
	virtual void bfmeSpareBUE15();
	virtual void bfmeSpareBUE16();
	virtual void bfmeSpareBUE17();
	virtual void bfmeSpareBUE18();
	virtual void bfmeSpareBUE19();
	virtual void bfmeSpareBUE20();
	virtual void bfmeSpareBUE21();
	virtual void bfmeSpareBUE22();
	virtual void bfmeSpareBUE23();
	virtual void bfmeSpareBUE24();
	virtual void bfmeSpareBUE25();
	virtual void bfmeSpareBUE26();
	virtual void bfmeSpareBUE27();
	virtual AsciiString bfmeGetBUE();
};

struct BfmeSubBUE
{
	unsigned char m_bfmeHead[0x10];
	BfmeInnerBUE m_bfmeInner;
};

class BfmeOuterBUE
{
public:
	bool bfmeAskBUE();
};

class BfmeThingBUE
{
public:
	void bfmeGoBUE(void *what);
	BfmeValueBUE bfmeGetValueBUE();
	AsciiString bfmeGetBUE();
	unsigned char m_bfmeHead[0xd0];
	BfmeSubBUE *m_bfmeSub;
	unsigned char m_bfmeGap[4];
	BfmeValueBUE m_bfmeFallback;
};

void BfmeThingBUE::bfmeGoBUE(void *what)
{
	if (((BfmeOuterBUE *)((char *)this - 0x10))->bfmeAskBUE())
		m_bfmeSub->m_bfmeInner.bfmeRunBUE(what);
}

BfmeValueBUE BfmeThingBUE::bfmeGetValueBUE()
{
	return ((BfmeOuterBUE *)((char *)this - 0x10))->bfmeAskBUE()
		? m_bfmeSub->m_bfmeInner.bfmeGetValueBUE()
		: m_bfmeFallback;
}

AsciiString BfmeThingBUE::bfmeGetBUE()
{
	return ((BfmeOuterBUE *)((char *)this - 0x10))->bfmeAskBUE()
		? m_bfmeSub->m_bfmeInner.bfmeGetBUE()
		: g_Rva0107301CEmptyString;
}
