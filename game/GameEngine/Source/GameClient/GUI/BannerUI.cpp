// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:??1BannerStringMember@@QAE@XZ=?j_0001a401@@YAXXZ")
#pragma comment(linker, "/alternatename:??1BannerTypeStoreMember@@QAE@XZ=?j_00022f84@@YAXXZ")
// stlport
//
// The BannerUI block -- BFME's unit banners, which Zero Hour has no equivalent
// for. One global settings object, parsed straight into.
//
// Several names here are ours rather than retail's, and it is worth being
// explicit about which. The block keyword "BannerUI" comes from the registry,
// so the settings class is named. The constructor names the singleton
// TheBannerUI through the EA string at 0x0110B8F8; InGameUI owns the pointer
// at 0x012F4B70. The parser name follows the keyword.
// The callback at 0x00582C70
// is installed by BannerUI's selected-entry routine at 0x00583190, and its
// current-id global and removal member are likewise unnamed, so their names
// below describe that proven ownership and behavior rather than claiming a
// recovered retail spelling.
#define BFME_STLP_NODE_ALLOC 1
#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "PreRTS.h"
#include "Common/INI.h"
#include "Common/SubsystemInterface.h"
#include <algorithm>
#include <vector>

struct BannerMovieEntry
{
	int m_unmodelled;
	int m_id;
	unsigned char m_unmodelled_08[ 20 ];
};

class BannerMovieEntryMatches
{
public:
	BannerMovieEntryMatches( int id ) : m_id( id ) {}
	bool operator()( const BannerMovieEntry &entry ) const { return entry.m_id == m_id; }

private:
	int m_id;
};

namespace _STL
{
	void vectorLargeDeallocate( void *memory );
	void vectorSmallDeallocate( void *memory, unsigned int bytes );
}

class BannerMovieEntryVector
{
public:
	typedef BannerMovieEntry *iterator;
	iterator begin() { return m_start; }
	iterator end() { return m_finish; }
	void clear() { m_finish = std::copy( m_finish, m_finish, m_start ); }
	iterator erase( iterator entry )
	{
		if( entry + 1 != m_finish )
			std::copy( entry + 1, m_finish, entry );
		--m_finish;
		return entry;
	}
	__forceinline ~BannerMovieEntryVector()
	{
		if( m_start )
		{
			unsigned int bytes = ( m_capacity - m_start ) * sizeof( BannerMovieEntry );
			if( bytes > 128 )
				_STL::vectorLargeDeallocate( m_start );
			else
				_STL::vectorSmallDeallocate( m_start, bytes );
		}
	}

private:
	BannerMovieEntry *m_start;
	BannerMovieEntry *m_finish;
	BannerMovieEntry *m_capacity;
};

class BannerTypeStoreMember
{
public:
	~BannerTypeStoreMember();

private:
	unsigned char m_data[ 0x14 ];
};

class BannerStringMember
{
public:
	~BannerStringMember();

private:
	void *m_data;
};

class BannerTimerAsciiString
{
public:
	~BannerTimerAsciiString();

private:
	void *m_data;
};

struct BannerTimerEntry
{
	BannerTimerAsciiString m_first;
	BannerTimerAsciiString m_second;
	BannerStringMember m_third;
};

typedef _STL::vector<BannerTimerEntry> BannerTimerEntries;

class BannerTimerMember
{
public:
	__declspec( noinline ) ~BannerTimerMember();

private:
	BannerTimerEntries m_entries;
};

// ??1BannerTimerMember@@QAE@XZ
BannerTimerMember::~BannerTimerMember()
{
}

// BannerUI's base is retail's SubsystemInterface, not a local stand-in: this
// destructor ends by calling the 14-byte body at 0x009A1A40 on `this`
// (??1SubsystemInterface@@UAE@XZ, matched from
// game/GameEngine/Source/Common/System/SubsystemInterface.cpp), and the first
// derived member follows the base at +0x08, which is SubsystemInterface's
// width (vptr + m_name). The base is taken from the header the defining
// destructor itself compiles against so the call spells that name and links.
class BannerUI : public SubsystemInterface
{
public:
	static const FieldParse m_fieldParseTable[];
	virtual ~BannerUI();
	virtual void init();
	virtual void reset();
	void removeMovieBanner( int id );
	void removeCurrentBannerMovie();
	void hide( bool immediate );

private:
	BannerTypeStoreMember m_bannerTypes;
	BannerStringMember m_unmodelledString;
	BannerTimerMember m_bannerTimer;
	int m_windowIndex;
	BannerMovieEntryVector m_movieEntries;
	bool m_hidden;
	unsigned char m_unmodelled_3D[ 3 ];
	int m_currentLocation;
};

extern BannerUI *TheBannerUI;

class BfmeDisplayMovie
{
public:
	#define BFME_DISPLAY_SLOT( n ) virtual void bfmeDisplaySlot##n() = 0
	BFME_DISPLAY_SLOT( 0 ); BFME_DISPLAY_SLOT( 1 ); BFME_DISPLAY_SLOT( 2 );
	BFME_DISPLAY_SLOT( 3 ); BFME_DISPLAY_SLOT( 4 ); BFME_DISPLAY_SLOT( 5 );
	BFME_DISPLAY_SLOT( 6 ); BFME_DISPLAY_SLOT( 7 ); BFME_DISPLAY_SLOT( 8 );
	BFME_DISPLAY_SLOT( 9 ); BFME_DISPLAY_SLOT( 10 ); BFME_DISPLAY_SLOT( 11 );
	BFME_DISPLAY_SLOT( 12 ); BFME_DISPLAY_SLOT( 13 ); BFME_DISPLAY_SLOT( 14 );
	BFME_DISPLAY_SLOT( 15 ); BFME_DISPLAY_SLOT( 16 ); BFME_DISPLAY_SLOT( 17 );
	BFME_DISPLAY_SLOT( 18 ); BFME_DISPLAY_SLOT( 19 ); BFME_DISPLAY_SLOT( 20 );
	BFME_DISPLAY_SLOT( 21 ); BFME_DISPLAY_SLOT( 22 ); BFME_DISPLAY_SLOT( 23 );
	BFME_DISPLAY_SLOT( 24 ); BFME_DISPLAY_SLOT( 25 ); BFME_DISPLAY_SLOT( 26 );
	BFME_DISPLAY_SLOT( 27 ); BFME_DISPLAY_SLOT( 28 ); BFME_DISPLAY_SLOT( 29 );
	BFME_DISPLAY_SLOT( 30 ); BFME_DISPLAY_SLOT( 31 ); BFME_DISPLAY_SLOT( 32 );
	BFME_DISPLAY_SLOT( 33 ); BFME_DISPLAY_SLOT( 34 ); BFME_DISPLAY_SLOT( 35 );
	BFME_DISPLAY_SLOT( 36 ); BFME_DISPLAY_SLOT( 37 ); BFME_DISPLAY_SLOT( 38 );
	BFME_DISPLAY_SLOT( 39 ); BFME_DISPLAY_SLOT( 40 ); BFME_DISPLAY_SLOT( 41 );
	BFME_DISPLAY_SLOT( 42 ); BFME_DISPLAY_SLOT( 43 ); BFME_DISPLAY_SLOT( 44 );
	BFME_DISPLAY_SLOT( 45 ); BFME_DISPLAY_SLOT( 46 ); BFME_DISPLAY_SLOT( 47 );
	BFME_DISPLAY_SLOT( 48 ); BFME_DISPLAY_SLOT( 49 ); BFME_DISPLAY_SLOT( 50 );
	BFME_DISPLAY_SLOT( 51 ); BFME_DISPLAY_SLOT( 52 ); BFME_DISPLAY_SLOT( 53 );
	BFME_DISPLAY_SLOT( 54 ); BFME_DISPLAY_SLOT( 55 ); BFME_DISPLAY_SLOT( 56 );
	BFME_DISPLAY_SLOT( 57 ); BFME_DISPLAY_SLOT( 58 );
	#undef BFME_DISPLAY_SLOT
	virtual void stopMovie() = 0;
	virtual bool isMoviePlaying() = 0;
	virtual void bfmeDisplaySlot61() = 0;
	virtual bool bfmeMovieState() = 0;
};

class Display;
class GlobalData;

struct BfmeGlobalDataMovieState
{
	unsigned char m_unmodelled[ 0xA7D ];
	bool m_allowMovieExit;
};

extern Display *TheDisplay;
extern GlobalData *TheWritableGlobalData;
// Selected banner movie id; retail .data VA 012B8188 starts at -1 (none).
int TheCurrentBannerMovie = -1;

template <typename T> class BannerStringBase
{
	friend class BFMERetailAsciiString;

private:
	BannerStringBase( const T *text );
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data( 0 ) {}
	BFMERetailAsciiString( const char *text )
	{
		((BannerStringBase<char> *)this)->BannerStringBase<char>::BannerStringBase( text );
	}
	~BFMERetailAsciiString() { releaseBuffer(); }
	void __cdecl format( BFMERetailAsciiString format, ... );

private:
	void releaseBuffer();
	void *m_data;
};

class WindowManager
{
public:
	#define WINDOW_MANAGER_SLOT( n ) virtual void windowManagerSlot##n() = 0
	WINDOW_MANAGER_SLOT( 0 ); WINDOW_MANAGER_SLOT( 1 ); WINDOW_MANAGER_SLOT( 2 );
	WINDOW_MANAGER_SLOT( 3 ); WINDOW_MANAGER_SLOT( 4 ); WINDOW_MANAGER_SLOT( 5 );
	WINDOW_MANAGER_SLOT( 6 ); WINDOW_MANAGER_SLOT( 7 ); WINDOW_MANAGER_SLOT( 8 );
	WINDOW_MANAGER_SLOT( 9 ); WINDOW_MANAGER_SLOT( 10 ); WINDOW_MANAGER_SLOT( 11 );
	WINDOW_MANAGER_SLOT( 12 ); WINDOW_MANAGER_SLOT( 13 ); WINDOW_MANAGER_SLOT( 14 );
	#undef WINDOW_MANAGER_SLOT
	virtual int loadAptWindow( BFMERetailAsciiString directory, BFMERetailAsciiString file,
		int unknown1, int unknown2, int unknown3 ) = 0;
	void removeAptObject( const BFMERetailAsciiString &name );
	bool hideAptWindow( int index );
	bool showAptWindow( int index );
};

extern WindowManager *g_rva012F19E8WindowManager;
extern void DeleteBanner( int id );
extern void registerBannerAptCallbacks();

void parseBannerUI( INI *ini )
{
	ini->initFromINI( TheBannerUI, BannerUI::m_fieldParseTable );
}

int finishBannerMovie()
{
	int result = 0;

	if( !reinterpret_cast<BfmeDisplayMovie *>( TheDisplay )->isMoviePlaying() ||
		reinterpret_cast<BfmeDisplayMovie *>( TheDisplay )->bfmeMovieState() ||
		reinterpret_cast<BfmeGlobalDataMovieState *>( TheWritableGlobalData )->m_allowMovieExit )
	{
		if( TheCurrentBannerMovie != -1 )
		{
			int id = TheCurrentBannerMovie;
			TheCurrentBannerMovie = -1;
			TheBannerUI->removeMovieBanner( id );
		}

		reinterpret_cast<BfmeDisplayMovie *>( TheDisplay )->stopMovie();
		result = 2;
	}

	return result;
}

void BannerUI::removeCurrentBannerMovie()
{
	if( TheCurrentBannerMovie != -1 )
	{
		int id = TheCurrentBannerMovie;
		TheCurrentBannerMovie = -1;
		removeMovieBanner( id );
	}
}

void BannerUI::removeMovieBanner( int id )
{
	if( TheCurrentBannerMovie == id )
		return;

	BannerMovieEntryVector::iterator entry =
		std::find_if( m_movieEntries.begin(), m_movieEntries.end(), BannerMovieEntryMatches( id ) );
	if( entry != m_movieEntries.end() )
	{
		DeleteBanner( id );
		reinterpret_cast<std::vector<BannerMovieEntry> &>( m_movieEntries ).erase( entry );
	}
}

void BannerUI::hide( bool immediate )
{
	if( g_rva012F19E8WindowManager )
	{
		m_hidden = immediate;
		if( immediate )
		{
			g_rva012F19E8WindowManager->hideAptWindow( m_windowIndex );
			m_movieEntries.clear();
		}
		else
		{
			g_rva012F19E8WindowManager->showAptWindow( m_windowIndex );
		}
	}
}

void BannerUI::init()
{
	if( TheBannerUI )
	{
		m_windowIndex = g_rva012F19E8WindowManager->loadAptWindow(
			"Apt\\", "BannerUI.apt", 0, 0, -1 );
		registerBannerAptCallbacks();
	}
}

void BannerUI::reset()
{
	hide( true );
	m_movieEntries.clear();
}

BannerUI::~BannerUI()
{
	if( g_rva012F19E8WindowManager )
	{
		for( unsigned int location = 0; location < 2; ++location )
		{
			BFMERetailAsciiString name;
			name.format( "BannerUI/~Location%d/Banner/AvailableBttn/", location );
			g_rva012F19E8WindowManager->removeAptObject( name );
			name.format( "BannerUI/~Location%d/Banner/WaitingBttn/", location );
			g_rva012F19E8WindowManager->removeAptObject( name );
			name.format( "BannerUI/~Location%d/Banner/Background", location );
			g_rva012F19E8WindowManager->removeAptObject( name );
		}
	}
}

template void std::vector<BannerMovieEntry>::push_back( const BannerMovieEntry &entry );

// Nothing defines ??1BannerStringMember@@QAE@XZ; its pin 0x0001A401 is thunks_007.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1BannerStringMember@@QAE@XZ=?j_0001a401@@YAXXZ")
// Nothing defines ??1BannerTimerAsciiString@@QAE@XZ; its pin 0x00887940 is (matched 134 B StringBase.cpp),
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1BannerTimerAsciiString@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Nothing defines ??1BannerTypeStoreMember@@QAE@XZ; its pin 0x00022F84 is thunks_016.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1BannerTypeStoreMember@@QAE@XZ=?j_00022f84@@YAXXZ")
