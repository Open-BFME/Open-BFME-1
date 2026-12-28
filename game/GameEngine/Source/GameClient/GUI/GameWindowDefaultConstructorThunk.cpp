// cl: /O2 /Ob1 /GF /Gy /MD /EHsc /DNDEBUG /DWIN32 /D_WINDOWS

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

// Byte-exact BFME reconstruction of ??0GameWindow@@QAE@XZ.  The BFME layout
// is kept TU-local because the ordinary GameWindow reference header has the
// Zero Hour offsets; these fields are corroborated by the BFME accessors and
// neighboring constructors.
class WinInstanceData
{
public:
	WinInstanceData();

private:
	char m_data[ 0x1A8 ];
};

class GameWindow
{
public:
	GameWindow();

protected:
	// Retail vftable 0x010F7778 slot 0 is ??_GGameWindow@@MAEPAXI@Z (0x00479DD0).
	virtual ~GameWindow();

private:
	void *m_bfmeAnchor;
	int m_status;
	int m_sizeX;
	int m_sizeY;
	int m_regionLoX;
	int m_regionLoY;
	int m_regionHiX;
	int m_regionHiY;
	int m_cursorX;
	int m_cursorY;
	void *m_userData;
	WinInstanceData m_instData;
	void *m_inputData;
	void *m_bfmeInputExtra;
	void *m_input;
	void *m_system;
	void *m_draw;
	void *m_tooltip;
	void *m_bfmeCallbackExtra;
	int m_bfmeCallbackExtra2;
	void *m_next;
	void *m_prev;
	void *m_parent;
	void *m_child;
	void *m_nextLayout;
	void *m_prevLayout;
	void *m_layout;
	void *m_editData;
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

GameWindow::GameWindow( void )
{
	m_bfmeAnchor = 0;
	m_status = 0;
	m_sizeX = 0;
	m_sizeY = 0;
	m_regionLoX = 0;
	m_regionLoY = 0;
	m_regionHiX = 0;
	m_regionHiY = 0;
	m_cursorX = 0;
	m_cursorY = 0;
	m_userData = 0;
	m_inputData = 0;
	m_bfmeInputExtra = 0;
	m_input = 0;
	m_system = 0;
	m_draw = 0;
	m_tooltip = 0;
	m_bfmeCallbackExtra = 0;
	m_next = 0;
	m_prev = 0;
	m_parent = 0;
	m_child = 0;
	m_nextLayout = 0;
	m_prevLayout = 0;
	m_layout = 0;
	m_editData = 0;
	m_bfmeCallbackExtra2 = 1;
}
