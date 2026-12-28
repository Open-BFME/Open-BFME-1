// cl: /GX-
// FESL browser owner ctor @ 0x802040 (138B). V2ZeroPair +8; twin Buf +0x10/+0x18;
// Arr2 +0x20 allocate(a->m_08) sibling of matched 0x801BD0; Block::allocate
// from owner+0x2AC/+0x2B4. Member ctors supply the early eax-zeros; body zeros
// +28/+30/+55/+2C after the lea trio.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva008018C0Get@Rva00801900Get@@QAEHPBD@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00801900Get@@QAEHPBD@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAddFN@BfmeHostFN@@QAEHPBD0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAddFO@BfmeHostFO@@QAEHPBD0@Z" )() throw( ... );
extern "C" void __identifier( "?setNumRebuilds@BuildListInfo@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00801460DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva00801490FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva008014C0FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva008014E0Owner@@QBE?AVGetterWord@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva008014D0Owner@@QBE?AVGetterWord@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00801A00DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?at@T2OwnerB@@QAEPAUT2ElemB@@H@Z" )() throw( ... );
extern "C" void __identifier( "?find@T2OwnerB@@QAEPAUT2ElemB@@H@Z" )() throw( ... );
extern "C" void __identifier( "?setName@Rva00801470Owner@@QAEXPBD@Z" )() throw( ... );
extern "C" void __identifier( "?setName@Rva008014A0Owner@@QAEXPBD@Z" )() throw( ... );

// The owner at 0x802040 installs vtable 0x0112C4A8 and its matched sibling
// allocator at 0x801BD0 placement-news 0x38-byte records whose constructor at
// 0x802640 installs vtable 0x0112C548.  Slot +0x1c of that record vtable is
// the still-neutral 0x802310 predicate (it reads the record's +0x0c field).
// This view records only the observed virtual slot and storage extent; the
// +0x10 write below is the index assigned by the 0x801A90 search.
class Rva00802680Owner
{
public:
	virtual ~Rva00802680Owner();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual int rva00802310();

	char m_observed004[0x0c];
	int m_observedIndex;
	char m_observed014[0x0c];
	char m_observed020[0x18];
};

struct V2ZeroPair
{
	__forceinline V2ZeroPair() : m_a( 0 ), m_b( 0 ) {}
	int m_a;
	int m_b;
};

// The two stride-8 blocks at owner+0x10/+0x18 are set by the matched
// allocator at 0x7F7F50, i.e. ?allocate@Rva007F78E0Block@@QAEXH@Z (see
// V2FeslArrayBlocks.cpp); the argument reaches it as a plain int.
class Rva007F78E0Block
{
public:
	__forceinline Rva007F78E0Block() : m_p( 0 ), m_n( 0 ) {}
	void allocate( int count );

	void *m_p;
	int m_n;
};

class Rva00801600
{
public:
	__forceinline Rva00801600() : m_a( 0 ), m_n( 0 ) {}
	void allocate( int n );
	__forceinline Rva00802680Owner *at( int index )
	{
		if (index >= m_n)
			return 0;
		return m_a + index;
	}

	Rva00802680Owner *m_a;
	int m_n;
};

class Rva00802040Src
{
public:
	char m_pad[8];
	int m_08;
	char m_pad2[0xb4 - 0x0c];
	void *m_b4;
	void *m_b8;
};

class Rva00802040OwnerSrc
{
public:
	char m_pad[0x2ac];
	void *m_2ac;
	char m_pad2[4];
	void *m_2b4;
};

class Rva00802040Owner
{
public:
	__declspec(noinline) Rva00802040Owner( Rva00802040Src *a, Rva00802040OwnerSrc *b );
	virtual ~Rva00802040Owner() {}
	Rva00802680Owner *findFree();
	void rva00801ae0( int *outMatches, int *outOther );

	Rva00802040OwnerSrc *m_04;
	V2ZeroPair m_08;
	Rva007F78E0Block m_10;
	Rva007F78E0Block m_18;
	Rva00801600 m_20;
	int m_28;
	int m_2c;
	char m_30;
	char m_pad31[0x24];
	char m_55;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva00802040OwnerSlot01, Rva00802040Owner, "?rva008018C0Get@Rva00801900Get@@QAEHPBD@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot02, Rva00802040Owner, "?get@Rva00801900Get@@QAEHPBD@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot03, Rva00802040Owner, "?bfmeAddFN@BfmeHostFN@@QAEHPBD0@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot04, Rva00802040Owner, "?bfmeAddFO@BfmeHostFO@@QAEHPBD0@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot05, Rva00802040Owner, "?setNumRebuilds@BuildListInfo@@QAEXI@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot06, Rva00802040Owner, "?get@Rva00801460DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot07, Rva00802040Owner, "?field@Rva00801490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot08, Rva00802040Owner, "?field@Rva008014C0FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot09, Rva00802040Owner, "?get@Rva008014E0Owner@@QBE?AVGetterWord@@XZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot10, Rva00802040Owner, "?get@Rva008014D0Owner@@QBE?AVGetterWord@@XZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot11, Rva00802040Owner, "?get@Rva00801A00DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot12, Rva00802040Owner, "?at@T2OwnerB@@QAEPAUT2ElemB@@H@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot13, Rva00802040Owner, "?find@T2OwnerB@@QAEPAUT2ElemB@@H@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot14, Rva00802040Owner, "?setName@Rva00801470Owner@@QAEXPBD@Z" )
	BFME_TABLE_SLOT( rva00802040OwnerSlot15, Rva00802040Owner, "?setName@Rva008014A0Owner@@QAEXPBD@Z" )
};

Rva00802680Owner *Rva00802040Owner::findFree()
{
	for (int i = 0; i < m_20.m_n; ++i)
	{
		Rva00802680Owner *slot = m_20.at( i );
		if (!slot->rva00802310())
		{
			slot->m_observedIndex = i;
			return slot;
		}
	}
	return 0;
}

void Rva00802040Owner::rva00801ae0( int *outMatches, int *outOther )
{
	int matches = 0;
	int other = 0;
	for (int i = 0; i < m_20.m_n; ++i)
	{
		Rva00802680Owner *slot = m_20.at( i );
		int state = slot->rva00802310();
		if (state)
		{
			if (state == 4)
				++matches;
			else
				++other;
		}
	}
	*outMatches = matches;
	*outOther = other;
}

Rva00802040Owner::Rva00802040Owner( Rva00802040Src *a, Rva00802040OwnerSrc *b )
{
	int z = 0;
	m_28 = z;
	m_30 = (char)z;
	m_55 = (char)z;
	m_2c = z;
	m_04 = b;
	m_08.m_a = (int)a->m_b8;
	m_08.m_b = (int)a->m_b4;
	m_20.allocate( a->m_08 );
	m_10.allocate( (int)m_04->m_2ac );
	m_18.allocate( (int)m_04->m_2b4 );
}
