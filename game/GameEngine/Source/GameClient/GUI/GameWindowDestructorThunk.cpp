// cl: /DNDEBUG /DWIN32 /D_WINDOWS /EHsc



#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z")() throw(...);
extern "C" void __identifier("?bfmeDispatch@Gen_00477d30@@QAEHPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGo934C@BfmeThing934C@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z")() throw(...);
extern "C" void __identifier("?has@Rva004653C0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?is@Rva00477D80@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?is@Rva00477DD0@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_004653e0@@QAE_NXZ")() throw(...);

class GameWindow;

class Glo012F3344Type
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual GameWindow *slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2C() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38() = 0;
	virtual GameWindow *slot3C() = 0;
};

class IMEManagerInterface;
extern IMEManagerInterface *TheIMEManager;

class Open2Dtor4793C0
{
public:
	~Open2Dtor4793C0();

	char m_data[ 0x10 ];
};

class GameWindowInputData
{
};

// retail ILT 0x00021431 -> 0x00499BD0, ledgered ??1BfmeHostEAZ@@QAE@XZ
class BfmeHostEAZ
{
public:
	~BfmeHostEAZ();

	char m_data[ 0x1A8 ];
};

class GameWindowAnchor
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void release( int force ) = 0;
};

extern void W3DRadarResetLock();
extern char bfmeUnlock1179(void);

class GameWindow
{
protected:
	virtual ~GameWindow();

	GameWindowAnchor *m_anchor;
	char m_data[ 0x28 ];
	BfmeHostEAZ m_instData;
	GameWindowInputData *m_inputData;
	char m_data2[ 0x38 ];
	Open2Dtor4793C0 *m_editData;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GameWindow, "?bfmeGoEHCa@BfmeThingEHCa@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( tableSlot02, GameWindow, "?bfmeGoEHCb@BfmeThingEHCb@@QAEHPAX00@Z" )
	BFME_TABLE_SLOT( tableSlot03, GameWindow, "?bfmeDispatch@Gen_00477d30@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( tableSlot04, GameWindow, "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot05, GameWindow, "?bfmeGo934C@BfmeThing934C@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot06, GameWindow, "?is@Rva00477D80@@QBE_NXZ" )
	virtual void tableSlot07() = 0;
	BFME_TABLE_SLOT( tableSlot08, GameWindow, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot09, GameWindow, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, GameWindow, "?m@Gen_004653e0@@QAE_NXZ" )
};

GameWindow::~GameWindow()
{
	if( TheIMEManager && ((Glo012F3344Type *)TheIMEManager)->slot3C() == this )
		((Glo012F3344Type *)TheIMEManager)->slot28();

	if( m_inputData )
		delete m_inputData;
	m_inputData = 0;

	if( m_editData )
		delete m_editData;
	m_editData = 0;

	if( m_anchor )
	{
		W3DRadarResetLock();

		if( m_anchor )
			m_anchor->release( 1 );

		bfmeUnlock1179();
	}
}

// S4TwoMemberDestructors.cpp names this body by its address.
class MatchedBodyView {};
extern "C" void __identifier( "??1GameWindow@@MAE@XZ" )() throw( ... );

class __declspec( novtable ) S4Base00479CD0
{
public:
	virtual ~S4Base00479CD0();
};

// ??1S4Base00479CD0@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
S4Base00479CD0::~S4Base00479CD0()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "??1GameWindow@@MAE@XZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}
