#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <vector>

template <typename T> class StringBase
{
	friend class AsciiString;

private:
	StringBase(const T *text);
	// Retail inlines the destructor: scope exits call releaseBuffer (0x00887940)
	// directly instead of ILT 0x0005E490 (see string_base.h).
	~StringBase()
	{
		validate();
		releaseBuffer();
	}
	void validate() const {}
	void releaseBuffer();

	void *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const char *text) : StringBase<char>(text) {}
	~AsciiString() {}
};

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

class InGameUI
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void slot30() = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void slot37() = 0;
	virtual void slot38() = 0;
	virtual void slot39() = 0;
	virtual void slot40() = 0;
	virtual void slot41() = 0;
	virtual void slot42() = 0;
	virtual void slot43() = 0;
	virtual void slot44() = 0;
	virtual void slot45() = 0;
	virtual void slot46() = 0;
	virtual void slot47() = 0;
	virtual void slot48() = 0;
	virtual void slot49() = 0;
	virtual void slot50() = 0;
	virtual void slot51() = 0;
	virtual void slot52() = 0;
	virtual void slot53() = 0;
	virtual void slot54() = 0;
	virtual void slot55() = 0;
	virtual void slot56() = 0;
	virtual void slot57() = 0;
	virtual void slot58() = 0;
	virtual void slot59() = 0;
	virtual void slot60() = 0;
	virtual void slot61() = 0;
	virtual void slot62() = 0;
	virtual void slot63() = 0;
	virtual void slot64() = 0;
	virtual void slot65() = 0;
	virtual void slot66() = 0;
	virtual void slot67() = 0;
	virtual void slot68() = 0;
	virtual void slot69() = 0;
	virtual void slot70() = 0;
	virtual void slot71() = 0;
	virtual void slot72() = 0;
	virtual void slot73() = 0;
	virtual void slot74() = 0;
	virtual void slot75() = 0;
	virtual void slot76() = 0;
	virtual void slot77() = 0;
	virtual void slot78() = 0;
	virtual void slot79() = 0;
	virtual void slot80() = 0;
	virtual void slot81() = 0;
	virtual void slot82() = 0;
	virtual void slot83() = 0;
	virtual void slot84(int value) = 0;
};

class BfmeGameLogicPause
{
public:
	void setGamePaused(bool paused, int pauseMode, bool affectMouse);

	public:
	unsigned char m_unmodelled[0x10c];
	int m_gameMode;
};

class Shell
{
public:
	void hide(bool immediate);
};

extern "C" void __identifier( "?bfme_hideBackground@WindowManager@@QAEX_N@Z" )() throw( ... );
class BfmeOtherYHBodyView {};

class BfmeOtherYH
{
public:
	// The matched body this call reaches, still filed under another name.
	__declspec( noinline ) void bfmeRefreshYH(int value)
	{
		union { void ( *symbol )(); void ( BfmeOtherYHBodyView::*member )( int ); } call;
		call.symbol = &__identifier( "?bfme_hideBackground@WindowManager@@QAEX_N@Z" );
		( ( ( BfmeOtherYHBodyView * )( void * )this )->*call.member )( value );
	}
};

void _bfme_closeAptScreen(const AsciiString &name);

extern InGameUI *TheInGameUI;
class GameLogic;

// The retail global at 0x012F0898 is EA's GameLogic *TheGameLogic; this TU
// reads it through a local view of the pause/mode fields only.
extern GameLogic *TheGameLogic;
extern Shell *TheShell;
// Retail global 0x012F19E8; canonical definition in GameClient/GUI/WindowManager.cpp.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

extern void *g_obj12F49E4;
extern const void *BfmeAptScreenObjectivesVftable[];
extern const void *BfmeAptScreenObjectivesSecondaryVftable[];

class AptPlayerStatus : public _bfme_AptGameWindow
{
public:
	virtual ~AptPlayerStatus();

private:
	unsigned char m_unmodelled[0x40];
	std::vector<void *> m_gadgets;
};

// ??1AptPlayerStatus@@UAE@XZ
AptPlayerStatus::~AptPlayerStatus()
{
	*(const void ***)(this) = BfmeAptScreenObjectivesVftable;
	*(const void ***)(reinterpret_cast<unsigned char *>(this) + 0x218) =
		BfmeAptScreenObjectivesSecondaryVftable;

	if (this == g_obj12F49E4)
	{
		InGameUI *ui = TheInGameUI;
		g_obj12F49E4 = 0;
		if (ui)
			ui->slot84(0);

		BfmeGameLogicPause *gameLogic = (BfmeGameLogicPause *)TheGameLogic;
		if (gameLogic && gameLogic->m_gameMode != 1 && gameLogic->m_gameMode != 5)
			gameLogic->setGamePaused(false, 0, true);

		if (TheShell)
			TheShell->hide(false);

		if (g_rva012F19E8WindowManager)
			((BfmeOtherYH *)g_rva012F19E8WindowManager)->bfmeRefreshYH(0);

		AsciiString callback("AptPlayerStatus::InitGadgets");
		_bfme_closeAptScreen(callback);
	}
}

// retail 0x01106DE8, read from the retail image.
extern "C" void __identifier("?handle@Rva0052C040@@WCBI@AEXXZ")();
extern "C" void * const __identifier("?BfmeAptScreenObjectivesSecondaryVftable@@3PAPBXA")[1] =
{
	(void *)&__identifier("?handle@Rva0052C040@@WCBI@AEXXZ"),
};

// Only declared until now. Each slot is the matched function that the retail table reaches.
// retail 0x01106DEC, read from the retail image.
extern "C" void __identifier("??_GAptPlayerStatus@@UAEPAXI@Z")();
extern "C" void __identifier("?input@AptPlayerStatus@@UAEHIII@Z")();
extern "C" void __identifier("?_bfme_checkMsg@AptPlayerStatus@@QAEHHPAX0@Z")();
extern "C" void __identifier("?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z")();
extern "C" void __identifier("?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z")();
extern "C" void __identifier("?m@Gen_0052af30@@QAEIXZ")();
extern "C" void __identifier("?is@Rva00477D80@@QBE_NXZ")();
extern "C" void __identifier("?m@Gen_0052cc70@@QAEIXZ")();
extern "C" void __identifier("?is@Rva00477DD0@@QBE_NXZ")();
extern "C" void __identifier("?has@Rva004653C0@@QAE_NXZ")();
extern "C" void __identifier("?m@Gen_004653e0@@QAE_NXZ")();
extern "C" void __identifier("?Rva004653F0True@@YA_NXZ")();
extern "C" void __identifier("?Rva00465400@@YAXXZ")();
extern "C" void __identifier("?Rva00465410NoOp@@YAXXZ")();
extern "C" void * const __identifier("?BfmeAptScreenObjectivesVftable@@3PAPBXA")[14] =
{
	(void *)&__identifier("??_GAptPlayerStatus@@UAEPAXI@Z"),
	(void *)&__identifier("?input@AptPlayerStatus@@UAEHIII@Z"),
	(void *)&__identifier("?_bfme_checkMsg@AptPlayerStatus@@QAEHHPAX0@Z"),
	(void *)&__identifier("?init@W3DShadowGeometry@@QAEHPAVRenderObjClass@@@Z"),
	(void *)&__identifier("?IgnoreTwoArgumentsReturnOneThunk@@YGHHH@Z"),
	(void *)&__identifier("?m@Gen_0052af30@@QAEIXZ"),
	(void *)&__identifier("?is@Rva00477D80@@QBE_NXZ"),
	(void *)&__identifier("?m@Gen_0052cc70@@QAEIXZ"),
	(void *)&__identifier("?is@Rva00477DD0@@QBE_NXZ"),
	(void *)&__identifier("?has@Rva004653C0@@QAE_NXZ"),
	(void *)&__identifier("?m@Gen_004653e0@@QAE_NXZ"),
	(void *)&__identifier("?Rva004653F0True@@YA_NXZ"),
	(void *)&__identifier("?Rva00465400@@YAXXZ"),
	(void *)&__identifier("?Rva00465410NoOp@@YAXXZ"),
};
