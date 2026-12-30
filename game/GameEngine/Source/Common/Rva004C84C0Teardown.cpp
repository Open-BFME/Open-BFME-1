// cl: /DNDEBUG /MD
// Open-BFME5: teardown callback at retail 0x004C84C0.
//
// The flag test and the global clear are deliberately present in both source
// arms.  MSVC 7.1 folds the two stores into the retail placement between the
// test and the branch, while retaining the byte load in CL.

class Rva004C84C0Obj
{
public:
	virtual void slot00();
	virtual void slot04(int a);
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
};

// The global this TU reads at 0x012F7198 is retail's staging-room pointer
// `GameSpyStagingRoom *TheGameSpyGame'
// (?TheGameSpyGame@@3PAVGameSpyStagingRoom@@A), so the type is named with its
// defining spelling to keep the extern's mangled name exact; only the flag byte
// at this+0x43c is modelled.
class GameSpyStagingRoom
{
public:
	char m_pad[0x43c];
	char m_flag43c;
};

Rva004C84C0Obj *g_Va012F39BC = 0;
extern GameSpyStagingRoom *TheGameSpyGame;
void *g_rva004C84C0_12b6a34 = (void *)"GameSpyGameOptionsMenu.wnd";		// retail 0x012B6A34
void *g_rva004C84C0_12b6a38 = (void *)"GameSpyGameOptionsMenuParent";		// retail 0x012B6A38
char g_rva004C84C0_12b6a3c = (char)0x94;		// retail 0x012B6A3C
char g_rva004C84C0_12b6a68 = (char)0xbc;		// retail 0x012B6A68
void *g_rva004C84C0_12b6a84 = (void *)"WOLQuickMatchMenu.wnd";		// retail 0x012B6A84
void *g_rva004C84C0_12b6a88 = (void *)"WOLQuickMatchMenuParent";		// retail 0x012B6A88
char g_rva004C84C0_12b6a8c = 0;		// retail 0x012B6A8C
char g_rva004C84C0_12f3a38 = 0;		// retail 0x012F3A38

// pinned at ILT 0x00047D52 -> ShowUnderlyingGUIElements
void __cdecl ShowUnderlyingGUIElements(
	bool show,
	char const *layout,
	char const *window,
	char const **hideList,
	char const **showList);

void rva004C84C0Teardown(void)
{
	Rva004C84C0Obj *p = g_Va012F39BC;
	if (!p)
		return;
	p->slot20();
	p = g_Va012F39BC;
	if (p)
		p->slot04(1);
	if (!TheGameSpyGame->m_flag43c)
	{
		g_Va012F39BC = 0;
		ShowUnderlyingGUIElements(
			true,
			(char const *)g_rva004C84C0_12b6a34,
			(char const *)g_rva004C84C0_12b6a38,
			(char const **)&g_rva004C84C0_12b6a3c,
			(char const **)&g_rva004C84C0_12b6a68);
	}
	else
	{
		g_Va012F39BC = 0;
		ShowUnderlyingGUIElements(
			true,
			(char const *)g_rva004C84C0_12b6a84,
			(char const *)g_rva004C84C0_12b6a88,
			(char const **)&g_rva004C84C0_12b6a8c,
			(char const **)&g_rva004C84C0_12f3a38);
	}
}
