// cl: /DNDEBUG /MD /EHsc
// Open-BFME: MultiPlayerLoadScreen::MultiPlayerLoadScreen at 0x00490790.
//
// The BFME LoadScreen base is the address-derived window-owning object
// Rva00490470 in Rva00490350LinkedCtorAndWindowDtor.cpp, on top of its linked
// Rva00490350Base.  Its link head, +0x08 scalar, and +0x0c flag are observable
// in this constructor before the MultiPlayerLoadScreen vtable is installed;
// its destructor tail-jump is the already matched 0x00490470 body.  The
// derived fields use the reference LoadScreen.h order, with the BFME
// five-table offsets proven by the already matched MultiPlayer
// update/processProgress/init methods.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeReset@Gen_00490990@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@MultiPlayerLoadScreen@@UAEXPAVGameInfo@@@Z")() throw(...);
extern "C" void __identifier("?processProgress@MultiPlayerLoadScreen@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);

class Rva00490350Base;
// Retail 0x012F3350 is ?g_bfmeHeadCA@@3PAVGen_004902A0@@A (data_rows.csv,
// Common/Bfme5TinyTen.cpp); Rva00490350Head was only a pin.
class Gen_004902A0;
extern Gen_004902A0 *g_bfmeHeadCA;
#define Rva00490350Head ( *(Rva00490350Base **)&g_bfmeHeadCA )

class Rva00490350Base
{
public:
	Rva00490350Base( bool flag )
		: m_link( Rva00490350Head )
	{
		Rva00490350Head = this;
		m_unused = 0;
		m_flag = flag;
	}
	virtual ~Rva00490350Base();
	virtual void slot1() = 0;

protected:
	Rva00490350Base *m_link;
	int m_unused;
	bool m_flag;
	char m_flagPadding[ 3 ];
public:
	BFME_TABLE_BASE
};

extern "C" void __identifier("?update@LoadScreen@@UAEXH@Z")() throw(...);
class Rva00490470 : public Rva00490350Base
{
public:
	Rva00490470()
		: Rva00490350Base( true )
	{
	}
	virtual ~Rva00490470();
	virtual void slot1()
	{
		union { void (*symbol)(); void (Rva00490470::*member)(); } call;
		call.symbol = &__identifier("?update@LoadScreen@@UAEXH@Z");
		(this->*call.member)();
	}
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva00490350Base, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

class ClientSubsystem
{
public:
	virtual void slot00(); virtual void slot04();
	virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54();
	virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual void slot68();
	virtual void slot6c( int a, int b, int c );
};

class AudioManager;

extern AudioManager *TheAudio;

class MultiPlayerLoadScreen : public Rva00490470
{
public:
	MultiPlayerLoadScreen();
	virtual ~MultiPlayerLoadScreen();
	virtual void slot1();

private:
	void *m_progressBars[ 8 ];
	void *m_playerNames[ 8 ];
	void *m_playerSide[ 8 ];
	int m_playerLookup[ 8 ];
	void *m_mapPreview;
	void *m_buttonMapStartPosition[ 8 ];
public:
	BFME_TABLE_SLOT( tableSlot02, Rva00490350Base, "?init@MultiPlayerLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00490350Base, "?bfmeReset@Gen_00490990@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00490350Base, "?processProgress@MultiPlayerLoadScreen@@UAEXHH@Z" )
};

MultiPlayerLoadScreen::MultiPlayerLoadScreen()
	: Rva00490470()
{
	m_mapPreview = 0;
	for ( int i = 0; i < 8; ++i )
	{
		m_buttonMapStartPosition[ i ] = 0;
		m_progressBars[ i ] = 0;
		m_playerNames[ i ] = 0;
		m_playerSide[ i ] = 0;
		m_playerLookup[ i ] = -1;
	}
}

MultiPlayerLoadScreen::~MultiPlayerLoadScreen()
{
	for ( int i = 0; i < 8; ++i )
	{
		m_progressBars[ i ] = 0;
		m_playerNames[ i ] = 0;
		m_playerSide[ i ] = 0;
		m_playerLookup[ i ] = -1;
	}
	((ClientSubsystem *)TheAudio)->slot6c( 2, 1, 0 );
}
