// cl: /DNDEBUG /MD /EHsc
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeReset@Gen_00490C50@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@GameSpyLoadScreen@@UAEXPAVGameInfo@@@Z")() throw(...);
extern "C" void __identifier("?processProgress@GameSpyLoadScreen@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?update@GameSpyLoadScreen@@UAEXH@Z")() throw(...);

// Open-BFME7: ~Rva00490A30 at 0x00490AC0 (316 B), the table owner of the
// Rva00490350 linked-object family (constructor landed in
// Rva00490350LinkedCtorAndWindowDtor.cpp). It sits on top of the window
// owner Rva00490470, clears eight of its eleven tables slot by slot (the
// per-slot clear is inlined eight times, one table set to -1) and then falls
// into the window owner's destructor through its ILT thunk (tail jump), so
// that destructor stays declared-only here.
class Rva00490350Base
{
public:
	virtual ~Rva00490350Base();
	virtual void slot1() = 0;
protected:
	void *m_link;
	int m_unused;
	int m_token;
public:
	BFME_TABLE_BASE
};

class Rva00490470 : public Rva00490350Base
{
public:
	virtual ~Rva00490470();
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva00490350Base, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

class Rva00490A30 : public Rva00490470
{
public:
	virtual ~Rva00490A30();
private:
	void clearSlot( int i )
	{
		m_table0[i] = 0;
		m_table1[i] = 0;
		m_table2[i] = 0;
		m_table10[i] = -1;
		m_table3[i] = 0;
		m_table4[i] = 0;
		m_table5[i] = 0;
		m_table6[i] = 0;
	}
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
	BFME_TABLE_SLOT( slot1, Rva00490350Base, "?update@GameSpyLoadScreen@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva00490350Base, "?init@GameSpyLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00490350Base, "?bfmeReset@Gen_00490C50@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00490350Base, "?processProgress@GameSpyLoadScreen@@UAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00490350Base, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

Rva00490A30::~Rva00490A30()
{
	for( int i = 0; i < 8; i++ )
		clearSlot( i );
}
