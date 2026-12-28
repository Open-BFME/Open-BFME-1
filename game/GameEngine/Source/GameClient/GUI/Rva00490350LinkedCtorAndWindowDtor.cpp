// cl: /DNDEBUG /MD /EHsc
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeReset@Gen_00490C50@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@GameSpyLoadScreen@@UAEXPAVGameInfo@@@Z")() throw(...);
extern "C" void __identifier("?processProgress@GameSpyLoadScreen@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);

// Open-BFME7: two more members of the address-derived linked-object family
// whose base destructor landed in Rva00490350LinkedDestructor.cpp. The base
// keeps every instance on a singly linked list headed by Rva00490350Head
// (m_link = previous head, head = this) and unlinks itself in its destructor.
//   0x004902C0 (110 B): Rva00490350Derived(int arg, int token) -- base ctor,
//     token, derived vtable, arg stored at +8, then the previous head is told
//     about the new arg through its vtable slot 1 (EH frame around that call).
//   0x00490470 (107 B): the destructor of a sibling that keeps a GameWindow at
//     +8: destroy it through TheWindowManager (vtable slot 0x1e), null it,
//     then the inlined base destructor.
class Rva00490350Base;
// Retail 0x012F3350 is ?g_bfmeHeadCA@@3PAVGen_004902A0@@A (data_rows.csv,
// Common/Bfme5TinyTen.cpp); Rva00490350Head was only a pin.
class Gen_004902A0;
extern Gen_004902A0 *g_bfmeHeadCA;
#define Rva00490350Head ( *(Rva00490350Base **)&g_bfmeHeadCA )

class Rva00490350Link
{
public:
	virtual void slot0();
	virtual void notify( int token );
};

class Rva00490350Base
{
public:
	Rva00490350Base() : m_link( (Rva00490350Link *)Rva00490350Head )
	{
		Rva00490350Head = this;
	}
	// The table owner's base subobject: no payload, flag set.
	Rva00490350Base( bool flag )
		: m_link( (Rva00490350Link *)Rva00490350Head )
	{
		Rva00490350Head = this;
		m_unused = 0;
		m_flag = flag;
	}
	virtual ~Rva00490350Base()
	{
		if( Rva00490350Head == this )
			Rva00490350Head = (Rva00490350Base *)m_link;
	}
	virtual void slot1() = 0;
protected:
	Rva00490350Link *m_link;
	int m_unused;
	union
	{
		int m_token;
		bool m_flag;
	};
public:
	BFME_TABLE_BASE
};

extern "C" void __identifier("?updateProgress@Rva00490350Derived@@UAEXH@Z")() throw(...);
class Rva00490350Derived : public Rva00490350Base
{
public:
	Rva00490350Derived( int arg, int token );
	virtual ~Rva00490350Derived();
	virtual void slot1()
	{
		union { void (*symbol)(); void (Rva00490350Derived::*member)(); } call;
		call.symbol = &__identifier("?updateProgress@Rva00490350Derived@@UAEXH@Z");
		(this->*call.member)();
	}
};

Rva00490350Derived::Rva00490350Derived( int arg, int token )
{
	m_token = token;
	m_unused = arg;
	if( m_link )
		m_link->notify( arg );
}

Rva00490350Derived::~Rva00490350Derived()
{
	if( m_link )
		m_link->notify( m_token );
}

class GameWindow;
class GameWindowManager
{
public:
	virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
	virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
	virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e();
	virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
	virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
	virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d();
	virtual int winDestroy( GameWindow *window );
};
extern GameWindowManager *TheWindowManager;

class Rva00490470 : public Rva00490350Base
{
public:
	virtual ~Rva00490470();
	virtual void slot1();
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva00490350Base, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

Rva00490470::~Rva00490470()
{
	GameWindow *window = (GameWindow *)m_unused;
	if( window )
		TheWindowManager->winDestroy( window );
	m_unused = 0;
}

// 0x00490A30 (108 B): the constructor of a third sibling, a table owner: base
// link-in, its own +8/+0xc scalars, the derived vtable, one flag at +0x130,
// then eleven 8-entry tables reset in one loop (ten zeroed, one set to -1).
class Rva00490A30 : public Rva00490350Base
{
public:
	Rva00490A30();
	virtual void slot1();

	// Declared, not defined: retail's ??1Rva00490A30@@UAE@XZ is the 316-byte body
	// of Rva00490A30Destructor.cpp. Left implicit, this TU emits a 5-byte
	// `jmp ??1<Rva00490470>` copy under the same name.
	virtual ~Rva00490A30();
private:
	int m_table0[8];
	int m_table1[8];
	int m_table2[8];
	int m_table3[8];
	int m_table4[8];
	int m_table5[8];
	int m_table6[8];
	int m_table7[8];
	int m_table8[8];
	int m_count130;
	int m_table9[8];
	int m_table10[8];
public:
	BFME_TABLE_SLOT( tableSlot02, Rva00490350Base, "?init@GameSpyLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00490350Base, "?bfmeReset@Gen_00490C50@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00490350Base, "?processProgress@GameSpyLoadScreen@@UAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00490350Base, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

Rva00490A30::Rva00490A30()
	: Rva00490350Base( true )
{
	m_count130 = 0;
	for( int i = 0; i < 8; i++ )
	{
		m_table9[i] = 0;
		m_table7[i] = 0;
		m_table8[i] = 0;
		m_table0[i] = 0;
		m_table1[i] = 0;
		m_table2[i] = 0;
		m_table10[i] = -1;
		m_table3[i] = 0;
		m_table4[i] = 0;
		m_table5[i] = 0;
		m_table6[i] = 0;
	}
}
