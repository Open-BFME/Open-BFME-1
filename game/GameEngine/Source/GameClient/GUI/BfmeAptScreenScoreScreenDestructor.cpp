#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// BfmeAptScreenScoreScreen destructor, retail 0x00575050, 290 bytes.
// Resets its own vtable (0x0110AAB8) and the secondary base vtable at
// +0x218 (0x0110AAB4), unregisters the "AptScoreScreen::InitGadgets" apt
// gadget group through _bfme_closeAptScreen (same ILT 0x00036485 used by
// BfmeAptScreenLanLobbyDestructor.cpp), then -- unconditionally, no
// singleton-identity guard unlike the sibling dtors -- when this is a
// single-player screen (+0x25c == 0) and TheShell is set, hides the shell
// (Shell::hide, ILT 0x000428ED, pinned as ?hide@Shell@@QAEX_N@Z). It clears
// the TheScoreScreen global (0x012F4B50), destructs three BFMERetailAsciiString
// members (+0x330, +0x320, +0x300), inline-frees a raw pointer buffer member
// (+0x2e8/+0x2f8: start/end, node-alloc under 0x80 bytes else operator
// delete -- same shape as Q3VectorStorageRelease.cpp but the fields are
// 0x10 apart instead of 8), destructs the vector<Gen00574BC0> row member at
// +0x264 through the ILT thunk 0x00045E8F (real body already landed at
// 0x00574BC0 as Q4VectorDtorMemberOffset.cpp, but retail's call here goes
// through the incremental-link thunk, so the member destructor is pinned to
// the thunk address directly), then chains to the _bfme_AptGameWindow base
// destructor through ILT 0x000204C3 exactly like BfmeAptScreenLanLobbyDestructor.cpp.

#include "ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGo1076A@BfmeQ1076@@QAEHHDD@Z" )() throw( ... );
extern "C" void __identifier( "?rva00574500@BfmeAptScreenScoreScreen@@QAEHHII@Z" )() throw( ... );
extern "C" void __identifier( "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1013B@BfmeB1013@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00579030@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004653F0True@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?raise@Rva005701A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva005701C0Noop@@YAXXZ" )() throw( ... );

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text );
	~BFMERetailAsciiString() { releaseBuffer(); }
	void releaseBuffer();

private:
	void *m_data;
};

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
public:
	BFME_TABLE_BASE
	virtual void _bfme_AptGameWindowSlot01() = 0;
	virtual void _bfme_AptGameWindowSlot02() = 0;
	virtual void _bfme_AptGameWindowSlot03() = 0;
	virtual void _bfme_AptGameWindowSlot04() = 0;
	virtual void _bfme_AptGameWindowSlot05() = 0;
	virtual void _bfme_AptGameWindowSlot06() = 0;
	virtual void _bfme_AptGameWindowSlot07() = 0;
	virtual void _bfme_AptGameWindowSlot08() = 0;
	virtual void _bfme_AptGameWindowSlot09() = 0;
	virtual void _bfme_AptGameWindowSlot10() = 0;
	virtual void _bfme_AptGameWindowSlot11() = 0;
	virtual void _bfme_AptGameWindowSlot12() = 0;
	virtual void _bfme_AptGameWindowSlot13() = 0;
};

class BfmeAptScreenScoreSecondary
{
public:
	virtual void slot00() = 0;

private:
	char m_unmodelled[ 0x40 ];
};

class Shell
{
public:
	void hide( bool doHide );
};

extern Shell *TheShell;

void _bfme_closeAptScreen( const AsciiString &name );

void Gen0082E5F0( void *p, unsigned int n );

struct ScoreRowVector
{
	~ScoreRowVector();
};

struct RawVecBuffer
{
	char *m_start;
	char m_unused[ 0xc ];
	char *m_end;

	~RawVecBuffer()
	{
		if( m_start != 0 )
		{
			int shifted = (int)( m_end - m_start ) >> 2;
			unsigned int n = (unsigned int)( shifted << 2 );
			if( n > 128 )
				::operator delete( m_start );
			else
				Gen0082E5F0( m_start, n );
		}
	}
};

class BfmeAptScreenScoreScreen;
extern BfmeAptScreenScoreScreen *Rva012F4B50ScoreScreen;
#define TheScoreScreen Rva012F4B50ScoreScreen

class BfmeAptScreenScoreScreen : public _bfme_AptGameWindow, public BfmeAptScreenScoreSecondary
{
public:
	virtual ~BfmeAptScreenScoreScreen();

private:
	int m_gameType;
	char m_pad260[ 0x264 - 0x260 ];
	ScoreRowVector m_rows;
	char m_pad265[ 0x2e8 - 0x265 ];
	RawVecBuffer m_rawBuffer;
	char m_pad2fc[ 0x300 - 0x2fc ];
	BFMERetailAsciiString m_s300;
	char m_pad304[ 0x320 - 0x304 ];
	BFMERetailAsciiString m_s320;
	char m_pad324[ 0x330 - 0x324 ];
	BFMERetailAsciiString m_s330;
public:
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot01, _bfme_AptGameWindow, "?bfmeGo1076A@BfmeQ1076@@QAEHHDD@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot02, _bfme_AptGameWindow, "?rva00574500@BfmeAptScreenScoreScreen@@QAEHHII@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot03, _bfme_AptGameWindow, "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot04, _bfme_AptGameWindow, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot05, _bfme_AptGameWindow, "?bfmeGo1013B@BfmeB1013@@QAEHXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot06, _bfme_AptGameWindow, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot07, _bfme_AptGameWindow, "?m@Gen_00579030@@QAEIXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot08, _bfme_AptGameWindow, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot09, _bfme_AptGameWindow, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot10, _bfme_AptGameWindow, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot11, _bfme_AptGameWindow, "?Rva004653F0True@@YA_NXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot12, _bfme_AptGameWindow, "?raise@Rva005701A0@@QAEXXZ" )
	BFME_TABLE_SLOT( _bfme_AptGameWindowSlot13, _bfme_AptGameWindow, "?Rva005701C0Noop@@YAXXZ" )
};

BfmeAptScreenScoreScreen::~BfmeAptScreenScoreScreen()
{
	{
		BFMERetailAsciiString name( "AptScoreScreen::InitGadgets" );
		_bfme_closeAptScreen( reinterpret_cast<const AsciiString &>( name ) );
	}

	if( m_gameType == 0 )
	{
		if( TheShell )
			TheShell->hide( false );
	}

	TheScoreScreen = 0;
}

// Nothing defines ??1ScoreRowVector@@QAE@XZ; its pin 0x00045E8F is the matched five-byte
// ILT ?j_00045e8f@@YAXXZ (game/gen_small/thunks_033.cpp), so bind the declaration
// there instead of giving it a body retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1ScoreRowVector@@QAE@XZ=?j_00045e8f@@YAXXZ")
