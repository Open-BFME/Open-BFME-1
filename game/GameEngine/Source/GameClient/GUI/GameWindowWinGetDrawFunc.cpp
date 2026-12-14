// ?winGetDrawFunc@GameWindow@@QAEP6AXPAV1@PAVWinInstanceData@@@ZXZ
// BFME GameWindow::winGetDrawFunc, RVA 0x00661BD0, 7 bytes: returns m_draw at +0x1E0.
// Retail twin: GameWindow.cpp (readable body, not byte-verified there; the
// Zero Hour GameWindow layout puts m_draw elsewhere). Hosted here with a
// minimal stand-in view so the row no longer depends on AIStates.cpp emitting
// an unrelated inline COMDAT as an alias.

class WinInstanceData;
class GameWindow;
typedef void (*GameWinDrawFunc)(GameWindow *, WinInstanceData *);

class GameWindow
{
public:
	GameWinDrawFunc winGetDrawFunc(void);
	char m_lead[0x1E0];
	GameWinDrawFunc m_draw;
};

/** @ai-generated */
GameWinDrawFunc GameWindow::winGetDrawFunc(void)
{
	return m_draw;
}
