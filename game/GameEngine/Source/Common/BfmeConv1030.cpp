// Open-BFME5 conversions.

extern "C" void *bfmeVft1030A[];
// _STL::_Locale_impl vftable, under its retail symbol.
extern "C" void *__identifier("??_7_Locale_impl@_STL@@6B@")[];

extern "C" __declspec(dllimport) int __stdcall CreateMutexA(int a, int b, int c);

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1035E@BfmeE1035@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?at@Rva008B8D00Owner@@QAEPAXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899480True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva00899490FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?getBit8@Rva008993E0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setBit8@Rva008993E0Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva008994A0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?lookup@ArrayProperties008BA0B0@@QAEPAXPAV1@PAUString008BA0B0@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva008B8FA0@@YG_NPAVBfmeN1242@@PAPBDPAVBfmeE1242@@@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva008B9C90HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeResetVOQ@BfmeThingVOQ@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?notify@Q4Base00D35D68@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )() throw( ... );
extern "C" void __identifier( "?contains@Rva008994D0@@QAE_NPAI@Z" )() throw( ... );

class BfmeA1030
{
public:
	BfmeA1030 *bfmeGo1030A(void);
	void bfmeBase1030(void);

	void *m_bfmeVfptr;
	int m_mutex;
};

BfmeA1030 *BfmeA1030::bfmeGo1030A(void)
{
	bfmeBase1030();
	m_bfmeVfptr = bfmeVft1030A;
	m_mutex = CreateMutexA(0, 0, 0);
	return this;
}

class BfmeSub1030
{
public:
	void bfmeInit1030(int a, int *p);
};

class BfmeB1030
{
public:
	BfmeB1030 *bfmeGo1030B(int a);

	void *m_bfmeVfptr;
	char m_bfmePad[8];
	BfmeSub1030 m_bfmeSub;
};

BfmeB1030 *BfmeB1030::bfmeGo1030B(int a)
{
	m_bfmeVfptr = __identifier("??_7_Locale_impl@_STL@@6B@");
	m_bfmeSub.bfmeInit1030(a, &a);
	return this;
}

// 0x008B9C60 is the out-of-line constructor of the type-22 array value whose
// vtable is 0x01136D58 (??_7Rva008B9C90HeaderedDeleting@@6B@); ConcatArray
// 0x008B9CC0 inlines the same constructor (same base call 0x00899F00(0x16, 8),
// same three zeroed fields, same vtable).
class Rva00899F00Base
{
public:
	Rva00899F00Base(unsigned, int);
	virtual ~Rva00899F00Base();
	unsigned flags;
	char field08[0x18];
public:
	BFME_TABLE_BASE
	virtual void rva00899F00BaseSlot01() = 0;
	virtual void rva00899F00BaseSlot02() = 0;
	virtual void rva00899F00BaseSlot03() = 0;
	virtual void rva00899F00BaseSlot04() = 0;
	virtual void rva00899F00BaseSlot05() = 0;
	virtual void rva00899F00BaseSlot06() = 0;
	virtual void rva00899F00BaseSlot07() = 0;
	virtual void rva00899F00BaseSlot08() = 0;
	virtual void rva00899F00BaseSlot09() = 0;
	virtual void rva00899F00BaseSlot10() = 0;
	virtual void rva00899F00BaseSlot11() = 0;
	virtual void rva00899F00BaseSlot12() = 0;
	virtual void rva00899F00BaseSlot13() = 0;
	virtual void rva00899F00BaseSlot14() = 0;
	virtual void rva00899F00BaseSlot15() = 0;
	virtual void rva00899F00BaseSlot16() = 0;
	virtual void rva00899F00BaseSlot17() = 0;
	virtual void rva00899F00BaseSlot18() = 0;
};

class Rva008B9C90HeaderedDeleting : public Rva00899F00Base
{
public:
	unsigned *m_elements;
	int m_capacity, m_length;
	virtual ~Rva008B9C90HeaderedDeleting();
	Rva008B9C90HeaderedDeleting();
public:
	BFME_TABLE_SLOT( rva00899F00BaseSlot01, Rva00899F00Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot02, Rva00899F00Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot03, Rva00899F00Base, "?bfmeGo1035E@BfmeE1035@@QAEHXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot04, Rva00899F00Base, "?at@Rva008B8D00Owner@@QAEPAXH@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot05, Rva00899F00Base, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot06, Rva00899F00Base, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot07, Rva00899F00Base, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot08, Rva00899F00Base, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot09, Rva00899F00Base, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot10, Rva00899F00Base, "?lookup@ArrayProperties008BA0B0@@QAEPAXPAV1@PAUString008BA0B0@@@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot11, Rva00899F00Base, "?rva008B8FA0@@YG_NPAVBfmeN1242@@PAPBDPAVBfmeE1242@@@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot12, Rva00899F00Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot13, Rva00899F00Base, "??_GRva008B9C90HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot14, Rva00899F00Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot15, Rva00899F00Base, "?bfmeResetVOQ@BfmeThingVOQ@@QAEXXZ" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot16, Rva00899F00Base, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot17, Rva00899F00Base, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( rva00899F00BaseSlot18, Rva00899F00Base, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Rva008B9C90HeaderedDeleting::Rva008B9C90HeaderedDeleting() : Rva00899F00Base(0x16, 8)
{
	m_capacity = 0;
	m_elements = 0;
	m_length = 0;
}

extern "C" void bfmeCtor1030(void);
extern "C" void bfmeDtor1030(void);
void __stdcall bfmeVecCtor1030(void *o, void *s, int sz, int n, void (*c)(void), void (*d)(void));

class BfmeD1030
{
public:
	BfmeD1030 *bfmeGo1030D(void *p);
};

BfmeD1030 *BfmeD1030::bfmeGo1030D(void *p)
{
	bfmeVecCtor1030(this, p, 0x14, 8, bfmeCtor1030, bfmeDtor1030);
	return this;
}
