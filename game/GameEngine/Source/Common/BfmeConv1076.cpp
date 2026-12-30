// Open-BFME5 conversions.

class BfmeX1076;

// TU-local view of retail 0x012F19E8 (EA's WindowManager *).  The global is
// declared under its one canonical mangled name; this view keeps the member
// this body calls and is cast at the use site.
class WindowManager;

class BfmeLevelAN
{
public:
	char *bfmeBuildAN(unsigned int level, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
};

extern WindowManager *g_rva012F19E8WindowManager;	// retail 0x012F19E8

class BfmeAptScreenScoreScreen
{
public:
	bool rva005778E0();
};
void _bfme_leaveScoreScreen();
extern "C" void __identifier("?_bfme_showCampaignReview@@YA_NXZ")() throw(...);

class Rva003BCB00
{
public:
	bool flag(void);
};

class BfmeThingBZF
{
public:
	void bfmeGoBZF(void);
};

class BfmeMessageStream
{
public:
	virtual void slot00(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot0C(void) = 0;
	virtual void slot10(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot1C(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot28(void) = 0;
	virtual void slot2C(void) = 0;
	virtual void slot30(void) = 0;
	virtual void appendMessage(unsigned int type) = 0;
};

class GameLogic;
class MessageStream;
// The canonical global at 0x012F1028 (EA's "TheLivingWorldLogic", defined in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogic.cpp); this TU
// only needs its address.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
extern GameLogic *TheGameLogic;
extern MessageStream *TheMessageStream;

#define BFME_GLOBAL_AT(TYPE, ADDRESS) (*(TYPE *)(ADDRESS))

class BfmeQ1076
{
public:
	int bfmeGo1076A(int a, char b, char c);
	void bfmeG1076(int a);
	char m_bfmePad[0x250];
	BfmeX1076 *m_bfme250;
	char m_bfmePad1[4];
	int m_bfme258;
	int m_bfme25c;
};

int BfmeQ1076::bfmeGo1076A(int a, char b, char c)
{
	if (a != 0x15 || b != 1 || !(c & 1))
		return 0;
	if (m_bfme25c == 0 && m_bfme258 != 2)
		((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN((unsigned int)m_bfme250, (int)"EscapeButtonPressed", 0, 0, 0, 0, 0, 0);
	else if (m_bfme25c != 0 && m_bfme258 == 0)
		_bfme_leaveScoreScreen();
	else if (m_bfme25c == 0 && m_bfme258 == 2)
		bfmeG1076(0);
	return 1;
}

void BfmeQ1076::bfmeG1076(int)
{
	if (m_bfme258 != 2)
	{
		if (((BfmeAptScreenScoreScreen *)this)->rva005778E0())
		{
			m_bfme258 = 2;
			return;
		}
	}

	if (!BFME_GLOBAL_AT(Rva003BCB00 *, &TheLivingWorldLogic)->flag())
	{
		BFME_GLOBAL_AT(BfmeThingBZF *, &TheGameLogic)->bfmeGoBZF();
		_bfme_leaveScoreScreen();
		return;
	}

	BFME_GLOBAL_AT(BfmeMessageStream *, &TheMessageStream)->appendMessage(0x1D);
	__identifier("?_bfme_showCampaignReview@@YA_NXZ")();
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeG1076@BfmeQ1076@@QAEXH@Z" )();
// ?rva005780E0@BfmeAptScreenScoreScreen@@QAEXPBD@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva005780E0@BfmeAptScreenScoreScreen@@QAEXPBD@Z" )()
{
	__identifier( "?bfmeG1076@BfmeQ1076@@QAEXH@Z" )();
}
