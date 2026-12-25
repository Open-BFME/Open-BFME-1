// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
//
// Retail 0x0051E700, 405 bytes: slot 1 of BfmeAptScreenMainMenu's vtable
// (0x011061C4, through ILT 0x000060A0), the main menu's message handler.
// Once the menu has started (+0x259) only a pressed escape (message 0x15,
// key 1) is taken: states 1 and 2 ignore it, state 4 hides the credits, state
// 7 leaves the battle school and every other state tells the movie
// (int)"EscapeKeyPressed".  Until then any key outside the credits, or a mouse move
// (0x18) more than 20 pixels from where the first one landed, starts the menu:
// the mouse is shown and the movie is told (int)"ShowMainMenu".  The nested switch
// form follows Open-BFME-2's AptMainMenu handler at 0x00514950.  The member
// name is unrecorded and keeps the address.
#include <stdlib.h>

// WindowManager's apt call at 0x004675F0, under its ledger name and argument words.
class BfmeLevelAN
{
public:
	char *bfmeBuildAN( unsigned int, int, int, int, int, int, int, int );
};
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

class Mouse
{
public:
	void _bfme_setEngineVisibility( bool visible );
};
extern Mouse *TheMouse;

// The matched battle-school callback at 0x0051DE00 is ledgered under this
// class name; the receiver is the same screen object.
class AptMainMenu
{
public:
	void BattleSchool( void *unused );
};

class BfmeAptScreenMainMenu
{
public:
	virtual ~BfmeAptScreenMainMenu();
	virtual int rva0051E700( int message, int data, int state );

private:
	unsigned char m_unmodelled04[ 0x24C ];
	unsigned int m_level250;
	unsigned char m_unmodelled254[ 5 ];
	bool m_started259;
	bool m_restart25A;
	unsigned char m_unmodelled25B[ 9 ];
	int m_state264;
};

int BfmeAptScreenMainMenu::rva0051E700( int message, int data, int state )
{
	if ( m_state264 == 8 )
		return 0;

	if ( m_started259 )
	{
		switch ( message )
		{
		case 0x15:
		{
			unsigned char key = (unsigned char)data;
			unsigned char keyState = (unsigned char)state;
			switch ( key )
			{
			case 1:
				if ( ( keyState & 1 ) == 0 )
					return 1;
				if ( m_state264 == 1 || m_state264 == 2 )
					return 1;
				if ( m_state264 == 4 )
				{
					reinterpret_cast<BfmeLevelAN *>( g_rva012F19E8WindowManager )->bfmeBuildAN(
						m_level250, (int)"HideCredits", 0, 0, 0, 0, 0, 0 );
					return 1;
				}
				if ( m_state264 == 7 )
				{
					reinterpret_cast<AptMainMenu *>( this )->BattleSchool( 0 );
					return 1;
				}
				reinterpret_cast<BfmeLevelAN *>( g_rva012F19E8WindowManager )->bfmeBuildAN(
					m_level250, (int)"EscapeKeyPressed", 0, 0, 0, 0, 0, 0 );
				return 1;
			}
			break;
		}
		}
		return 0;
	}

	if ( m_restart25A )
		m_started259 = true;

	switch ( message )
	{
	case 0x15:
		if ( m_state264 != 4 )
			m_started259 = true;
		break;
	case 0x18:
	{
		int x = data & 0xffff;
		int y = (unsigned int)data >> 16;
		if ( x != 0 || y != 0 )
		{
			static int previousX = x;
			static int previousY = y;
			if ( abs( x - previousX ) > 20 || abs( y - previousY ) > 20 )
				m_started259 = true;
		}
		break;
	}
	}

	if ( m_started259 )
	{
		TheMouse->_bfme_setEngineVisibility( true );
		m_started259 = true;
		reinterpret_cast<BfmeLevelAN *>( g_rva012F19E8WindowManager )->bfmeBuildAN(
			m_level250, (int)"ShowMainMenu", 0, 0, 0, 0, 0, 0 );
	}

	return 0;
}
