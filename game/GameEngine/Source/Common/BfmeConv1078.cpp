// Open-BFME5 conversions.

class BfmeX1078;

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class BfmeR1078
{
public:
	__forceinline void bfmeRun1078(BfmeX1078 *a, char *b, int c, char *d, char *e, char *f, char *g, char *h)
	{
		union { void (*symbol)(); void (BfmeR1078::*member)(BfmeX1078 *, char *, int, char *, char *, char *, char *, char *); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(a, b, c, d, e, f, g, h);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00015235@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// Retail's WindowManager global at 0x012F19E8, under the one linked-build
// spelling.  BfmeR1078 above is this TU's view of the same object.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

static inline BfmeR1078 *bfmeR1078View(void)
{
	return (BfmeR1078 *)g_rva012F19E8WindowManager;
}


class BfmeSubA1078
{
public:
	virtual void bfmeSlot1078_0(void);
	virtual void bfmeSlot1078_1(void);
	virtual void bfmeSlot1078_2(void);
	virtual void bfmeSlot1078_3(void);
};

class BfmeSubB1078
{
public:
	void bfmeReset1078(int a);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000c4e6@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeReset1078@BfmeSubB1078@@QAEXH@Z=?j_0000c4e6@@YAXXZ")
	char m_bfmePad[12];
};

// Retail's LAN singleton (0x012F7730, `LANAPI *TheLAN`, defined in
// game/GameEngine/Source/GameNetwork/LANAPICallbacks.cpp); only the three
// fields below are cleared here.  Partial layout view, no header covers it in
// this TU.
class LANAPI
{
public:
	char m_bfmePad[0x5c];
	int m_bfme5c;
	int m_bfme60;
	int m_bfme64;
};

extern LANAPI *TheLAN;

class BfmeQ1078
{
public:
	void bfmeGo1078A(void);
	void bfmeInit1078(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d9cb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeInit1078@BfmeQ1078@@QAEXXZ=?j_0001d9cb@@YAXXZ")
	char m_bfmePad[0x250];
	BfmeX1078 *m_bfme250;
	char m_bfmePad1[0x13c];
	BfmeSubA1078 m_bfmeSubA;
	char m_bfmePad2[0x14];
	int m_bfme3a8;
	int m_bfme3ac;
	int m_bfme3b0;
	int m_bfme3b4;
	int m_bfme3b8;
	int m_bfme3bc;
	BfmeSubB1078 m_bfmeSubB;
	int m_bfme3cc;
	char m_bfmePad3[3];
	char m_bfme3d3;
	int m_bfme3d4;
	char m_bfme3d8;
};

void BfmeQ1078::bfmeGo1078A(void)
{
	bfmeInit1078();
	m_bfmeSubA.bfmeSlot1078_3();
	m_bfme3d8 = 1;
	m_bfme3d3 = 0;
	m_bfme3ac = 0;
	m_bfme3b0 = 0;
	m_bfme3b4 = 0;
	m_bfme3b8 = 0;
	m_bfme3bc = 0;
	m_bfmeSubB.bfmeReset1078(0);
	m_bfme3cc = 0;
	m_bfme3a8 = 0;
	if (!(m_bfme3d4 & 2)) {
		bfmeR1078View()->bfmeRun1078(m_bfme250, "EnableJoinGame", 0, 0, 0, 0, 0, 0);
		m_bfme3d4 |= 2;
	}
	if (TheLAN) {
		TheLAN->m_bfme64 = 0;
		TheLAN->m_bfme5c = 0;
		TheLAN->m_bfme60 = 0;
	}
}
