// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME7: the destructor at 0x0051D4A0 (145 B) of BfmeThingBHG, derived
// from _bfme_AptGameWindow (Rva00465430AptGameWindowDestructor.cpp): the own
// and second-base vtables are re-installed at +0 (0x11061C4) and +0x218
// (0x11061C0) before the base destructor is reached through ILT thunk
// 0x000204C3.  The body: if the global singleton g_bfmeThingBHG points at
// this object, release the COM/array member at +0x268 (Rva00690B40Owner,
// whose reset() is already matched) and clear the global; unconditionally
// release the AsciiString filename at +0x27C.  The member at +0x268 then
// unwinds automatically (its own real destructor deletes two owned array
// pointers, ILT thunk 0x00013B56).

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva0051E700@BfmeAptScreenMainMenu@@UAEHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?defaultHandler@BfmeMsgHandler@@QAEHHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva0051D700@BfmeAptScreenMainMenu@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00520450@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477DD0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_004653e0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo979A@@YADXZ" )() throw( ... );
extern "C" void __identifier( "?rva0051EFE0@BfmeAptScreenMainMenu@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoATC@BfmeThingATC@@QAEXXZ" )() throw( ... );

class GameWindow
{
public:
	virtual ~GameWindow();

private:
	unsigned char m_pad[ 0x218 - 4 ];
public:
	BFME_TABLE_BASE
	virtual void gameWindowSlot01() = 0;
	virtual void gameWindowSlot02() = 0;
	virtual void gameWindowSlot03() = 0;
	virtual void gameWindowSlot04() = 0;
	virtual void gameWindowSlot05() = 0;
	virtual void gameWindowSlot06() = 0;
	virtual void gameWindowSlot07() = 0;
	virtual void gameWindowSlot08() = 0;
	virtual void gameWindowSlot09() = 0;
	virtual void gameWindowSlot10() = 0;
	virtual void gameWindowSlot11() = 0;
	virtual void gameWindowSlot12() = 0;
	virtual void gameWindowSlot13() = 0;
};

class Gen_dtor_004654c0Base
{
public:
	virtual ~Gen_dtor_004654c0Base();

private:
	unsigned char m_pad[ 0x24C - 0x218 - 4 ];
};

#include "ascii_string.h"

class _bfme_AptGameWindow : public GameWindow, public Gen_dtor_004654c0Base
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	AsciiString m_filenameString;
};

class BFMERetailAsciiString
{
public:
	void releaseBuffer( void );

private:
	char *m_data;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() {}
	~BfmeRetString() { releaseBuffer(); }
};

class Rva00690B40Owner
{
public:
	~Rva00690B40Owner();

	void reset( void );

private:
	void *m_arr0;
	void *m_arr4;
	char m_pad08[ 4 ];
	int m_comInitialized;
	void *m_unknown;
};

// The retail global at VA 0x012F49B4 is mis-pinned in targets/game/reverse/symbols.csv
// under the name g_bfmeThingBHG at the WRONG address 0x00EF49B4 (a stale,
// pre-existing entry this lane does not own); to avoid colliding with that
// bad pin under the same mangled name, this TU names the global after its
// own address instead of reusing g_bfmeThingBHG.
struct Rva012F49B4Thing;
class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;

struct BfmeThingBHG : public _bfme_AptGameWindow
{
public:
	virtual ~BfmeThingBHG();

private:
	unsigned char m_unreconstructed250[ 0x268 - 0x250 ];
	Rva00690B40Owner m_comOwner;
	BfmeRetString m_filename27C;
public:
	BFME_TABLE_SLOT( gameWindowSlot01, GameWindow, "?rva0051E700@BfmeAptScreenMainMenu@@UAEHHHH@Z" )
	BFME_TABLE_SLOT( gameWindowSlot02, GameWindow, "?defaultHandler@BfmeMsgHandler@@QAEHHPAX0@Z" )
	BFME_TABLE_SLOT( gameWindowSlot03, GameWindow, "?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( gameWindowSlot04, GameWindow, "?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z" )
	BFME_TABLE_SLOT( gameWindowSlot05, GameWindow, "?rva0051D700@BfmeAptScreenMainMenu@@QAEHXZ" )
	BFME_TABLE_SLOT( gameWindowSlot06, GameWindow, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot07, GameWindow, "?m@Gen_00520450@@QAEIXZ" )
	BFME_TABLE_SLOT( gameWindowSlot08, GameWindow, "?is@Rva00477DD0@@QBE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot09, GameWindow, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot10, GameWindow, "?m@Gen_004653e0@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameWindowSlot11, GameWindow, "?bfmeGo979A@@YADXZ" )
	BFME_TABLE_SLOT( gameWindowSlot12, GameWindow, "?rva0051EFE0@BfmeAptScreenMainMenu@@QAEXXZ" )
	BFME_TABLE_SLOT( gameWindowSlot13, GameWindow, "?bfmeGoATC@BfmeThingATC@@QAEXXZ" )
};

// ??1BfmeThingBHG@@UAE@XZ
BfmeThingBHG::~BfmeThingBHG()
{
	if( (void *)reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu) == (void *)this )
	{
		m_comOwner.reset();
		reinterpret_cast<Rva012F49B4Thing * &>(g_rva012F49B4MainMenu) = 0;
	}
}

// Nothing defines ??1Rva00690B40Owner@@QAE@XZ; its pin 0x00013B56 is the matched five-byte
// ILT ?j_00013b56@@YAXXZ (game/gen_small/thunks_009.cpp), so bind the declaration
// there instead of giving it a body retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1Rva00690B40Owner@@QAE@XZ=?j_00013b56@@YAXXZ")
