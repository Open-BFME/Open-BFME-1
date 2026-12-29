extern "C" void __identifier("?copyPreset@Rva0051B5F0Owner@@QAEXPAX0_N@Z")() throw(...);
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// The constructor of the load screen GameLogic::getLoadScreen builds for the
// skirmish and multiplayer modes (GameLogicGetLoadScreen.cpp news 0xA4 bytes
// and calls ??0LoadScreen0051BF30@@QAE@I@Z with m_gameMode). Retail 0x0051BF30,
// 739 bytes. Its parked destructor (0x0051B7E0) installs the same vtable
// 0x01106070 and clears the singleton this constructor sets.
//
// Each piece is witnessed by a matched body:
//   base         Gen_00490420 (S3LinkedSingletonCtor.cpp), dtor 0x00490470
//   +0x18        AptMapPreview (ctor 0x00520670, initGadgets 0x00521AE0)
//   callbacks    WindowManager::bindShownWithArg (0x0046DBC0) with its
//                refcounted Rva0050F920FunctorHolder; the holder allocates
//                the wrapper (vtable 0x011060C0) from a by-value binding of
//                this object and one of its methods (0x0051B560, 0x0051B5F0),
//                the shape AptMapPreview::initGadgets (0x00521AE0) lands
//   layout       GameWindowManager::winCreateLayout (+0x6C) and
//                WindowLayout::runInit (slot 0), as in Shell_doPush.cpp
//   text         WindowManager::bfme_setAptText (0x0046CBF0) and
//                GameTextInterface::fetch(const char *, bool *) (+0x28)
// The class's own name is not recovered, so it keeps the address token of the
// ledger pin; so do its members and the two callback methods.

template<class T> struct StringData { int ref_count; unsigned short length, capacity; T text[1]; };
#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?update@Gen_0051BB80@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?init@AptLoadScreen@@UAEXPAVGameInfo@@@Z")() throw(...);
extern "C" void __identifier("?clear@Rva0051B4C0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1072A@BfmeQ1072@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);

class UnicodeString : private StringBase<unsigned short> {
public:
	UnicodeString() {}
	UnicodeString(const unsigned short *p) : StringBase<unsigned short>(p) {}
	UnicodeString(const UnicodeString &p) : StringBase<unsigned short>(p) {}
	~UnicodeString() {}
};

class __single_inheritance FunctorTargetSingle
{
};
typedef void (FunctorTargetSingle::*FunctorMethodSingle)(void);

struct FunctorBindingSingle
{
	FunctorBindingSingle(FunctorMethodSingle method, FunctorTargetSingle *target)
		: m_target(target), m_method(method) {}

	FunctorTargetSingle *m_target;
	FunctorMethodSingle m_method;
};

class FunctorWrapperHead
{
public:
	FunctorWrapperHead() : m_refCount(0) {}
	// The recorded-vtable form: retail zeroes the counter first, then stores the
	// vptr, then copies the binding (FunctorBindSingleWrapperCtors.cpp measures
	// the same order on the 33-byte out-of-line twin). A body statement in the
	// derived ctor would land after the member copy instead.
	FunctorWrapperHead(void *vtable) : m_refCount(0) { *(volatile void **)this = vtable; }
	virtual ~FunctorWrapperHead();

	int m_refCount;
};

// Vtable 0x011060C0: the wrapper both registrations below allocate. The record
// already owns that address as ??_7Rva0051BDE0FunctorSingleWrapper@@6B@, so the
// private spelling here was the debt: novtable suppresses it and the ctor stores
// the recorded table.
// retired debt: ??_7FunctorWrapper011060C0@@6B@ replaced with ??_7Rva0051BDE0FunctorSingleWrapper@@6B@
extern "C" void *__identifier("??_7Rva0051BDE0FunctorSingleWrapper@@6B@")[];
class __declspec(novtable) FunctorWrapper011060C0 : public FunctorWrapperHead
{
public:
	FunctorWrapper011060C0(const FunctorBindingSingle &binding)
		: FunctorWrapperHead((void *)__identifier("??_7Rva0051BDE0FunctorSingleWrapper@@6B@")),
		  m_binding(binding) {}

	FunctorBindingSingle m_binding;
};

class Rva0050F920FunctorHolder
{
public:
	Rva0050F920FunctorHolder(FunctorBindingSingle binding)
	{
		m_ptr = new FunctorWrapper011060C0(binding);
		if (m_ptr)
			++m_ptr->m_refCount;
	}
	Rva0050F920FunctorHolder(const Rva0050F920FunctorHolder &other) : m_ptr(other.m_ptr)
	{
		if (m_ptr)
			++m_ptr->m_refCount;
	}
	~Rva0050F920FunctorHolder()
	{
		FunctorWrapperHead *p = m_ptr;
		if (p && (p->m_refCount = p->m_refCount - 1) <= 0)
			delete p;
	}

	FunctorWrapperHead *m_ptr;
};

extern "C" void __identifier("?invoke@Rva0046DD00@@QAEXXZ")() throw(...);
class WindowManager
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(int);

	void bindShownWithArg(const AsciiString &name, void *argument, Rva0050F920FunctorHolder callback);
	__forceinline void rva0046DD00(const AsciiString &name)
	{
		union { void (*symbol)(); void (WindowManager::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("?invoke@Rva0046DD00@@QAEXXZ");
		(this->*call.member)(name);
	}
	void _bfme_removeNamedAptGadget(const AsciiString &name);
	void bfme_hideBackground(bool hide);
	void bfme_setAptText(const AsciiString &name, const UnicodeString &text);
};

class WindowLayout
{
public:
	virtual void runInit(void *) = 0;
	virtual ~WindowLayout();
	virtual void slot08();
	virtual void slot0C(bool flag);

	AsciiString m_04;
	void *m_windowList;
};

class GameWindowManager
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0;
	virtual void slot02() = 0; virtual void slot03() = 0;
	virtual void slot04() = 0; virtual void slot05() = 0;
	virtual void slot06() = 0; virtual void slot07() = 0;
	virtual void slot08() = 0; virtual void slot09() = 0;
	virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0;
	virtual void slot14() = 0; virtual void slot15() = 0;
	virtual void slot16() = 0; virtual void slot17() = 0;
	virtual void slot18() = 0; virtual void slot19() = 0;
	virtual void slot20() = 0; virtual void slot21() = 0;
	virtual void slot22() = 0; virtual void slot23() = 0;
	virtual void slot24() = 0; virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual WindowLayout *winCreateLayout(AsciiString filename) = 0;
};

class GameTextInterface
{
public:
	virtual ~GameTextInterface();
	virtual void slot04(); virtual void slot08(); virtual void slot0c();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual UnicodeString fetch(const char *label, bool *exists);
	virtual UnicodeString fetch(AsciiString label, bool *exists);
};


class GameSpyStagingRoom
{
public:
	char m_pad[0x43C];
	bool m_43C;
};

class BfmeH1065;

extern WindowManager *g_rva012F19E8WindowManager;
extern GameWindowManager *TheWindowManager;
extern GameTextInterface *TheGameText;
class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;
extern GameSpyStagingRoom *TheGameSpyGame;
class SkirmishGameInfo;
extern SkirmishGameInfo *TheSkirmishGameInfo;

int bfmeAptLevel00465CE0(BfmeH1065 *window);

class BfmeLinkedSingleton;
extern "C" BfmeLinkedSingleton *__identifier("?g_bfmeHeadCA@@3PAVGen_004902A0@@A");
#define TheBfmeSingletonHead __identifier("?g_bfmeHeadCA@@3PAVGen_004902A0@@A")

class BfmeLinkedSingleton
{
public:
	virtual ~BfmeLinkedSingleton();

	BfmeLinkedSingleton *m_bfmeNext;
};

extern "C" void __identifier("??1Rva00490470@@UAE@XZ")() throw(...);

// The destructor at 0x00490470 also unlinks the BfmeLinkedSingleton base, so
// this view holds the link directly instead of deriving from that class.
class __declspec(novtable) Gen_00490420
{
public:
	Gen_00490420(void);
	virtual __forceinline ~Gen_00490420()
	{
		union { void (*symbol)(); void (Gen_00490420::*member)(); } call;
		call.symbol = &__identifier("??1Rva00490470@@UAE@XZ");
		(this->*call.member)();
	}

protected:
	BfmeLinkedSingleton *m_bfmeNext;
	BfmeH1065 *m_bfme0008;
	bool m_bfme000C;
};

extern "C" void __identifier("??1BfmeOwnerYJ@@QAE@XZ")() throw(...);

class AptMapPreview
{
public:
	AptMapPreview();
	__forceinline ~AptMapPreview()
	{
		union { void (*symbol)(); void (AptMapPreview::*member)(); } call;
		call.symbol = &__identifier("??1BfmeOwnerYJ@@QAE@XZ");
		(this->*call.member)();
	}
	void initGadgets();
	void bfmeReset();

private:
	char m_data[0x40];
};

// Retail binds the functor below straight to the matched Apt provider
// ?bfmeProvide@Rva0051B560Host (0x0051B560, reached through ILT 0x0002450F),
// not to a LoadScreen method: callee_twin follows the thunk to that body.
class Rva0051B560Host
{
public:
	void bfmeProvide(int index, char *output, bool setting);
};

class LoadScreen0051BF30 : public Gen_00490420
{
public:
	LoadScreen0051BF30(unsigned int mode);
	virtual ~LoadScreen0051BF30();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( screen1, LoadScreen0051BF30, "?update@Gen_0051BB80@@UAEXH@Z" )
	BFME_TABLE_SLOT( screen2, LoadScreen0051BF30, "?init@AptLoadScreen@@UAEXPAVGameInfo@@@Z" )
	BFME_TABLE_SLOT( screen3, LoadScreen0051BF30, "?clear@Rva0051B4C0@@QAEXXZ" )
	BFME_TABLE_SLOT( screen4, LoadScreen0051BF30, "?bfmeGo1072A@BfmeQ1072@@QAEXHH@Z" )
	BFME_TABLE_SLOT( screen5, LoadScreen0051BF30, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )

	void Rva0051B560(void *argument, void *params, bool flag);
	__forceinline void Rva004442AB(void * a0, void * a1, bool a2) { union { void (*raw)(); void (LoadScreen0051BF30::*call)(void *, void *, bool); } u; u.raw = __identifier("?copyPreset@Rva0051B5F0Owner@@QAEXPAX0_N@Z"); (this->*u.call)(a0, a1, a2); }

private:
	WindowLayout *m_layout10;
	unsigned int m_mode14;
	AptMapPreview m_preview18;
	int m_58;
	int m_5C;
	int m_60[8];
	int m_80[8];
	bool m_A0;
};

// Retail 0x012F49B0 is the current load-screen pointer; the data ledger owns the
// slot under the address spelling ?g_Va012F49B0@@3HA, so the datum is written
// through a cast instead of a second name for the same address.
// Retired spelling this TU alone emitted: ?g_loadScreen012F49B0@@3PAVLoadScreen0051BF30@@A
extern int g_Va012F49B0;
static inline LoadScreen0051BF30 *&loadScreenSlot() { return *(LoadScreen0051BF30 **)&g_Va012F49B0; }

class Rva005A00B0AudioClient
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68();
	virtual void slot6C(int one, int two, int three);
};
// Retail 0x012ED668 is ?TheAudio@@3PAVAudioManager@@A (data_rows.csv,
// Common/Audio/GameAudio.cpp); TheAudioClientUpdate was only a pin.
class AudioManager;
extern AudioManager *TheAudio;
#define TheAudioClientUpdate ( *(Rva005A00B0AudioClient **)&TheAudio )

class GameWindowTransitionsHandler
{
public:
	void setGroup(AsciiString group);
};
extern GameWindowTransitionsHandler *TheTransitionHandler;

// ??0LoadScreen0051BF30@@QAE@I@Z
LoadScreen0051BF30::LoadScreen0051BF30(unsigned int mode)
	: m_layout10(0),
	  m_mode14(mode),
	  m_58(0),
	  m_5C(-1),
	  m_A0(false)
{
	loadScreenSlot() = this;
	for (int i = 0; i < 8; ++i)
	{
		m_60[i] = -1;
		m_80[i] = -1;
	}

	AsciiString name;
	AsciiString unused;
	for (int player = 0; player < 8; ++player)
	{
		name.format("GameLoading:PlayerColor:%d", player);
		g_rva012F19E8WindowManager->bindShownWithArg(name, (void *)player,
			Rva0050F920FunctorHolder(FunctorBindingSingle(
				reinterpret_cast<FunctorMethodSingle>(&Rva0051B560Host::bfmeProvide),
				(FunctorTargetSingle *)this)));
	}
	{
		AsciiString typeName("GameLoadingType");
		g_rva012F19E8WindowManager->bindShownWithArg(typeName, 0,
			Rva0050F920FunctorHolder(FunctorBindingSingle(
				reinterpret_cast<FunctorMethodSingle>(&LoadScreen0051BF30::Rva004442AB),
				(FunctorTargetSingle *)this)));
	}

	m_preview18.initGadgets();

	m_layout10 = TheWindowManager->winCreateLayout("LoadScreen.apt");
	m_layout10->runInit(0);
	if (m_layout10->m_windowList != 0)
	{
		m_bfme0008 = (BfmeH1065 *)m_layout10->m_windowList;
		m_5C = bfmeAptLevel00465CE0(m_bfme0008);
		g_rva012F19E8WindowManager->slot38(0);
		if (TheSkirmishGameInfo == 0 && TheGameSpyInfo == 0)
		{
			UnicodeString blank((const unsigned short *)L" ");
			g_rva012F19E8WindowManager->bfme_setAptText(AsciiString("GUI:Level"), blank);
		}
		if (TheGameSpyGame != 0 && TheGameSpyGame->m_43C)
		{
			AsciiString level("GUI:Level");
			g_rva012F19E8WindowManager->bfme_setAptText(level, TheGameText->fetch("GUI:Rank", 0));
		}
	}
}

// ??1LoadScreen0051BF30@@UAE@XZ (retail 0x0051B7E0, 546 bytes): the same
// vtable store, the singleton the constructor set cleared, every binding the
// constructor made undone, then the AptMapPreview member and the
// Gen_00490420 base destroyed.
LoadScreen0051BF30::~LoadScreen0051BF30()
{
	m_layout10->slot0C(false);
	delete m_layout10;
	m_layout10 = 0;
	m_preview18.bfmeReset();

	AsciiString colorName;
	AsciiString clipName;
	for (int player = 0; player < 8; ++player)
	{
		colorName.format("GameLoading:PlayerColor:%d", player);
		g_rva012F19E8WindowManager->rva0046DD00(colorName);
		clipName.format("UIClip/Level/%d", player);
		g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget(clipName);
		clipName.format("UIClip/Fellowship/%d", player);
		g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget(clipName);
	}
	{
		AsciiString typeName("GameLoadingType");
		g_rva012F19E8WindowManager->rva0046DD00(typeName);
	}
	g_rva012F19E8WindowManager->bfme_hideBackground(false);
	g_rva012F19E8WindowManager->slot38(1);
	TheAudioClientUpdate->slot6C(2, 1, 0);
	{
		AsciiString level("GUI:Level");
		g_rva012F19E8WindowManager->bfme_setAptText(level, TheGameText->fetch("GUI:Level", 0));
	}
	TheTransitionHandler->setGroup(AsciiString("MainMenuToSubMenu"));
	loadScreenSlot() = 0;
}
