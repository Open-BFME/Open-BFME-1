// cl: /EHsc
// Complete destructor at retail 0x008D56E0.  The paired scalar deleting
// destructor is at 0x008D5780.  The body clears the derived field at +0x20,
// then performs the common Q4 teardown through vtables 0x01136058 and
// 0x01135D68.  The +0x08 member destructor is called through ILT 0x0089CC70,
// pinned as ??1Q4Sub00C9CC70@@QAE@XZ.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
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

class Q4Sub00C9CC70
{
public:
	~Q4Sub00C9CC70();
};

class Q4Base00D35D68
{
public:
	void notify( int a, int b );
};

class Rva008D5780Root
{
public:
	virtual ~Rva008D5780Root() {}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva008D5780RootSlot01, Rva008D5780Root, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot02, Rva008D5780Root, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void rva008D5780RootSlot03() = 0;
	virtual void rva008D5780RootSlot04() = 0;
	BFME_TABLE_SLOT( rva008D5780RootSlot05, Rva008D5780Root, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot06, Rva008D5780Root, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot07, Rva008D5780Root, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot08, Rva008D5780Root, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot09, Rva008D5780Root, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot10, Rva008D5780Root, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot11, Rva008D5780Root, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot12, Rva008D5780Root, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot13, Rva008D5780Root, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot14, Rva008D5780Root, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot15, Rva008D5780Root, "?Rva008918C0Noop@@YAXXZ" )
};

class Rva008D5780Middle : public Rva008D5780Root
{
public:
	__forceinline virtual ~Rva008D5780Middle()
	{
		((Q4Base00D35D68 *)this)->notify( 0, 0 );
		m_flag = 0;
	}

private:
	char m_gap0[ 8 - 4 ];
	Q4Sub00C9CC70 m_sub;
	char m_gap1[ 0x18 - 9 ];
	int m_flag;
	char m_gap2[ 0x20 - 0x1C ];
public:
	BFME_TABLE_SLOT( rva008D5780RootSlot03, Rva008D5780Root, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot04, Rva008D5780Root, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot05, Rva008D5780Root, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot06, Rva008D5780Root, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot07, Rva008D5780Root, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot08, Rva008D5780Root, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot09, Rva008D5780Root, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot10, Rva008D5780Root, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot13, Rva008D5780Root, "??_GRva00899500HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot15, Rva008D5780Root, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( rva008D5780RootSlot16, Rva008D5780Root, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot17, Rva008D5780Root, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( rva008D5780RootSlot18, Rva008D5780Root, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

class Rva008D5780HeaderedDeleting : public Rva008D5780Middle
{
public:
	virtual ~Rva008D5780HeaderedDeleting();

private:
	int m_field;
};

Rva008D5780HeaderedDeleting::~Rva008D5780HeaderedDeleting()
{
	m_field = 0;
}
