// cl: /O2 /Ob0

bool __cdecl rva00592D60Ask();
// Nothing defines this name; its pin is the five-byte ILT ?j_0002c714@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?rva00592D60Ask@@YA_NXZ=?j_0002c714@@YAXXZ")
void __cdecl rva00592D60Notify();
// Nothing defines this name; its pin is the five-byte ILT ?j_00040386@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?rva00592D60Notify@@YAXXZ=?j_00040386@@YAXXZ")
// Retail global 0x012F19E8. EA's own name for this pointer; see
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp for the definition.
// This TU only null-tests it, so the pointee type is not read through.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

// The panel is a GameWindow: the body's only panel call is the proven
// GameWindow::winHide thunk at 0x00027F2A.
class GameWindow
{
public:
	int winHide( bool hidden );
};

class Rva00592D60Window
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void refresh();
};

class AsciiString;

// ILT 0x00020C5C reaches the matched row 0x00494FA0.
class Rva00494EC0EntryView
{
public:
	void rva00494FA0( const AsciiString &name, unsigned int value );
};

class Rva00592D60Owner
{
public:
	void update( int value, int state );

private:
	char                m_pad00[ 0x0C ];
	GameWindow         *m_panel;
	Rva00592D60Window  *m_window;
	char                m_pad14[ 0x4F4 ];
	int                 m_state;
	bool                m_available;
};

void Rva00592D60Owner::update( int value, int state )
{
	m_available = !rva00592D60Ask();
	m_state = state;

	if( !rva00592D60Ask() && g_rva012F19E8WindowManager )
	{
		rva00592D60Notify();
		m_panel->winHide( false );
	}

	m_window->refresh();
	( (Rva00494EC0EntryView *)m_window )->rva00494FA0( *(const AsciiString *)value, 0x40 );
}
