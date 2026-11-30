#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// BfmeAptScreenOptions destructor, retail 0x0055E320 (255 bytes).
// The Options.apt constructor installs vtables 0x0110912C and 0x01109128,
// and AptOptions::InitGadgets references this destructor's cleanup path.

#include "ascii_string.h"

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString( const char *text );

	void releaseBuffer();

private:
	void *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetStringBfmeAptScreenOptionsDestructor : public BFMERetailAsciiString
{
public:
	BfmeRetStringBfmeAptScreenOptionsDestructor(const char *text) : BFMERetailAsciiString(text) { }
	~BfmeRetStringBfmeAptScreenOptionsDestructor() { releaseBuffer(); }
};


void _bfme_closeAptScreen( const AsciiString &name );

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

class BfmeAptFunctorMarker
{
public:
	virtual void marker() = 0;
};

class OptionPreferences
{
public:
	virtual ~OptionPreferences();

private:
	char m_unmodelled[ 0x10 ];
};

class Gen_0042E7C0
{
public:
	void bfmeSet( int first, int second, int third );
};

class Shell
{
public:
	void pop();
};

// retired debt: ?g_0110912C@@3QBDB replaced with ??_7BfmeAptScreenOptions@@6BBfmeAptScreenBase@@@
extern "C" const char __identifier("??_7BfmeAptScreenOptions@@6BBfmeAptScreenBase@@@")[];
// retired debt: ?g_01109128@@3QBDB replaced with ??_7BfmeAptScreenOptions@@6BS4Owner@@@
extern "C" const char __identifier("??_7BfmeAptScreenOptions@@6BS4Owner@@@")[];
class BfmeAptScreenOptions;
extern BfmeAptScreenOptions *g_obj12F4AD4;
class BfmeAptScreenQuitMenu;
extern BfmeAptScreenQuitMenu *g_obj12F4B40;
extern Shell *TheShell;

class GameClient;
extern GameClient *TheGameClient;

class __declspec(novtable) __multiple_inheritance BfmeAptScreenOptions
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	virtual ~BfmeAptScreenOptions();

private:
	char m_unmodelled[ 0x3C ];
	int m_field258;
	int m_field25C;
	OptionPreferences m_options;
	int m_fields274[ 4 ];
	int m_fields284[ 5 ];
	char m_padding298[ 4 ];
	int m_fields29C[ 2 ];
	char m_padding2A4[ 4 ];
	int m_fields2A8[ 24 ];
	bool m_field308;
	char m_padding309[ 3 ];
	int m_field30C;
};

BfmeAptScreenOptions::~BfmeAptScreenOptions()
{
	*(const void ***)( (char *)this ) = (const void **)__identifier("??_7BfmeAptScreenOptions@@6BBfmeAptScreenBase@@@");
	*(const void ***)( (char *)this + 0x218 ) = (const void **)__identifier("??_7BfmeAptScreenOptions@@6BS4Owner@@@");

	if( reinterpret_cast<void * &>(g_obj12F4AD4) == this )
	{
		reinterpret_cast<void * &>(g_obj12F4AD4) = 0;
		{
			BfmeRetStringBfmeAptScreenOptionsDestructor name( "AptOptions::InitGadgets" );
			_bfme_closeAptScreen( reinterpret_cast<const AsciiString &>( name ) );
		}

		if( m_field308 )
		{
			((Gen_0042E7C0 *)TheGameClient)->bfmeSet(
				m_fields274[ 0 ], m_fields274[ 1 ], m_fields274[ 2 ] );
		}

		void *menu = reinterpret_cast<void * &>(g_obj12F4B40);
		if( menu != 0 && *(unsigned char *)( (char *)menu + 0x254 ) )
		{
			char *shell = (char *)*(volatile void **)&TheShell;
			if( shell != 0 )
			{
				shell[ 0x50 ] = 1;
				((Shell *)*(volatile Shell **)&TheShell)->pop();
			}
		}
	}
}
