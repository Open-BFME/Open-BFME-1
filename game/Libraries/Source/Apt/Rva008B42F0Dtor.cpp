// cl: /EHsc

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Release@AptValue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt08@AptValue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt14@AptValue@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt18@AptValue@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt1C@AptValue@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt20@AptValue@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt24@AptValue@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt2C@AptValue@@UAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt30@AptValue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt38@AptValue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt3C@AptValue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt0C@AptObject@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt10@AptObject@@UAEPAVAptValue@@H@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt14@AptObject@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt18@AptObject@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt1C@AptObject@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt20@AptObject@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt24@AptObject@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt28@AptObject@@UAEHHH@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt3C@AptObject@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z" )() throw( ... );
extern "C" void __identifier( "?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008B4DA0@Rva01136AB8Owner@@QAEPAXPAXPBUBfmeCandidateDX@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva008B46D0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

class Q4Base00D35D68
{
public:
	void notify(int a, int b);
};

class Rva008B42F0Root
{
public:
	virtual ~Rva008B42F0Root() {}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva008B42F0RootSlot01, Rva008B42F0Root, "?Release@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot02, Rva008B42F0Root, "?slotAt08@AptValue@@UAEXXZ" )
	virtual void rva008B42F0RootSlot03() = 0;
	virtual void rva008B42F0RootSlot04() = 0;
	BFME_TABLE_SLOT( rva008B42F0RootSlot05, Rva008B42F0Root, "?slotAt14@AptValue@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot06, Rva008B42F0Root, "?slotAt18@AptValue@@UAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot07, Rva008B42F0Root, "?slotAt1C@AptValue@@UAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot08, Rva008B42F0Root, "?slotAt20@AptValue@@UAEXH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot09, Rva008B42F0Root, "?slotAt24@AptValue@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot10, Rva008B42F0Root, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot11, Rva008B42F0Root, "?slotAt2C@AptValue@@UAE_NHHH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot12, Rva008B42F0Root, "?slotAt30@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot13, Rva008B42F0Root, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot14, Rva008B42F0Root, "?slotAt38@AptValue@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot15, Rva008B42F0Root, "?slotAt3C@AptValue@@UAEXXZ" )
};

class Rva008B42F0Item
{
public:
	virtual void invoke();
	virtual void release();
};

class Rva008B42F0Holder
{
public:
	~Rva008B42F0Holder()
	{
		if (m_item)
			m_item->release();
	}

private:
	Rva008B42F0Item *m_item;
};

class Rva008B42F0Middle : public Rva008B42F0Root
{
public:
	__forceinline virtual ~Rva008B42F0Middle()
	{
		((Q4Base00D35D68 *)this)->notify(0, 0);
		m_flag = 0;
	}

private:
	char m_gap0[8 - 4];
	Q4Sub00C9CC70 m_sub;
	char m_gap1[0x18 - 9];
	int m_flag;
	char m_gap2[0x20 - 0x1C];
public:
	BFME_TABLE_SLOT( rva008B42F0RootSlot03, Rva008B42F0Root, "?slotAt0C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot04, Rva008B42F0Root, "?slotAt10@AptObject@@UAEPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot05, Rva008B42F0Root, "?slotAt14@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot06, Rva008B42F0Root, "?slotAt18@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot07, Rva008B42F0Root, "?slotAt1C@AptObject@@UAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot08, Rva008B42F0Root, "?slotAt20@AptObject@@UAEXH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot09, Rva008B42F0Root, "?slotAt24@AptObject@@UAE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot10, Rva008B42F0Root, "?slotAt28@AptObject@@UAEHHH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot13, Rva008B42F0Root, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot15, Rva008B42F0Root, "?slotAt3C@AptObject@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot16, Rva008B42F0Root, "?slotAt40@AptObject@@UAEXPAPAVAptValue@@H@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot17, Rva008B42F0Root, "?slotAt44@AptObject@@UAEPAPAVAptValue@@PAH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot18, Rva008B42F0Root, "?slotAt48@AptObject@@UAE_NPAVAptValue@@@Z" )
};

class Rva008B46D0HeaderedDeleting : public Rva008B42F0Middle
{
public:
	virtual ~Rva008B46D0HeaderedDeleting();

private:
	Rva008B42F0Holder m_item;
public:
	BFME_TABLE_SLOT( rva008B42F0RootSlot10, Rva008B42F0Root, "?Rva008B4DA0@Rva01136AB8Owner@@QAEPAXPAXPBUBfmeCandidateDX@@@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot13, Rva008B42F0Root, "??_GRva008B46D0HeaderedDeleting@@UAEPAXI@Z" )
};

Rva008B46D0HeaderedDeleting::~Rva008B46D0HeaderedDeleting()
{
}
