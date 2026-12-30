// Open-BFME5 conversions.

// ?ThePlayerList@@3PAVPlayerList@@A -- retail 0x012ED748, defined once in
// Common/RTS/PlayerList.cpp. The call below is this TU's own view of it.
class PlayerList
{
public:
	void observeNextPlayer(bool forward); // PlayerListObserveNextPlayer.cpp
};
extern PlayerList *ThePlayerList;

void __stdcall bfmeGo938A(void *a)
{
	ThePlayerList->observeNextPlayer(false);
}

void bfmeCall938C(int a, int b, int c);

void __stdcall bfmeGo938C(void *a)
{
	bfmeCall938C(3, 4, 0);
}

extern char g_bfme938FnD[];
void bfmeCall938D(char *a, char *b);

void bfmeGo938D(void)
{
	bfmeCall938D("Animation2D", g_bfme938FnD);
}

class BfmeThing938F
{
public:
	virtual void bfmeSlot938F00();
	virtual void bfmeSlot938F01();
	virtual void bfmeVirt938F(int v);
	void bfmeGo938F(void *a);
	char m_bfmePad[4];
	char m_bfmeA;
	char m_bfmeB;
	char m_bfmePad2[6];
	int m_bfmeVal;
	char m_bfmePad3[0x10];
	char m_bfmeC;
};

void BfmeThing938F::bfmeGo938F(void *a)
{
	int v = m_bfmeVal;
	m_bfmeA = 0;
	m_bfmeC = 0;
	m_bfmeB = 1;
	bfmeVirt938F(v);
}

class BfmeThing938H
{
public:
	virtual void bfmeVirt938H(int f);
	void bfmeCall938H();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00035170@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCall938H@BfmeThing938H@@QAEXXZ=?m@Gen_0061ba40@@QAEXXZ")
};

void __fastcall bfmeGo938H(BfmeThing938H *t)
{
	t->bfmeCall938H();
	if (t)
		t->bfmeVirt938H(1);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeCall938D@@YAXPAD0@Z=?loadSubsystemFiles@INI@@SA_NPBDPAX@Z")
#pragma comment(linker, "/alternatename:?bfmeCall938C@@YAXHHH@Z=?showAptSaveLoad@@YAXPAXHD@Z")
#pragma comment(linker, "/alternatename:?g_bfme938FnD@@3PADA=?parseAnim2DDefinition@INI@@SAXPAV1@@Z")

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeGo938C@@YGXPAX@Z" )();
// ?rva00570200@BfmeAptScreenScoreScreen@@QAEXPBD@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva00570200@BfmeAptScreenScoreScreen@@QAEXPBD@Z" )()
{
	__identifier( "?bfmeGo938C@@YGXPAX@Z" )();
}
