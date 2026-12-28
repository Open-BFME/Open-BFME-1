// cl: /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891830False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891840Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891870False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GMemoryPoolObject@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva008918C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899480True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva00899490FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?getBit8@Rva008993E0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setBit8@Rva008993E0Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva008994A0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?process@Rva00899460Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?notify@Q4Base00D35D68@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )() throw( ... );
extern "C" void __identifier( "?contains@Rva008994D0@@QAE_NPAI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008B4DA0@Rva01136AB8Owner@@QAEPAXPAXPBUBfmeCandidateDX@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva008B46D0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );

class Q3EhMember0089C900
{
public:
	~Q3EhMember0089C900();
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
	BFME_TABLE_SLOT( rva008B42F0RootSlot01, Rva008B42F0Root, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot02, Rva008B42F0Root, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void rva008B42F0RootSlot03() = 0;
	virtual void rva008B42F0RootSlot04() = 0;
	BFME_TABLE_SLOT( rva008B42F0RootSlot05, Rva008B42F0Root, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot06, Rva008B42F0Root, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot07, Rva008B42F0Root, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot08, Rva008B42F0Root, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot09, Rva008B42F0Root, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot10, Rva008B42F0Root, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot11, Rva008B42F0Root, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot12, Rva008B42F0Root, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot13, Rva008B42F0Root, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot14, Rva008B42F0Root, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot15, Rva008B42F0Root, "?Rva008918C0Noop@@YAXXZ" )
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
	Q3EhMember0089C900 m_sub;
	char m_gap1[0x18 - 9];
	int m_flag;
	char m_gap2[0x20 - 0x1C];
public:
	BFME_TABLE_SLOT( rva008B42F0RootSlot03, Rva008B42F0Root, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot04, Rva008B42F0Root, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot05, Rva008B42F0Root, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot06, Rva008B42F0Root, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot07, Rva008B42F0Root, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot08, Rva008B42F0Root, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot09, Rva008B42F0Root, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot10, Rva008B42F0Root, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot13, Rva008B42F0Root, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot15, Rva008B42F0Root, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot16, Rva008B42F0Root, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot17, Rva008B42F0Root, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( rva008B42F0RootSlot18, Rva008B42F0Root, "?contains@Rva008994D0@@QAE_NPAI@Z" )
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
