#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Retail 0x005199A0: BfmeAptScreenLanLobby destructor.

#include "../../../Include/Common/bfme_table_slot.h"

class AsciiString
{
private:
	void *m_data;
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	void releaseBuffer();

private:
	void *m_data;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString(const char *text) : BFMERetailAsciiString(text) {}
	~BfmeRetString() { releaseBuffer(); }
};

template <typename T> class StringBase
{
	friend class UnicodeString;

private:
	StringBase();
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	void *m_data;
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	~UnicodeString() {}
};

class BfmeObj935C
{
};

class LANAPI
{
public:
	virtual void shutdown(int value);
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
};

class GameEngine;

class GameWindowManager
{
public:
#define GAME_WINDOW_MANAGER_SLOT(N) virtual void slot##N();
	GAME_WINDOW_MANAGER_SLOT(00) GAME_WINDOW_MANAGER_SLOT(01)
	GAME_WINDOW_MANAGER_SLOT(02) GAME_WINDOW_MANAGER_SLOT(03)
	GAME_WINDOW_MANAGER_SLOT(04) GAME_WINDOW_MANAGER_SLOT(05)
	GAME_WINDOW_MANAGER_SLOT(06) GAME_WINDOW_MANAGER_SLOT(07)
	GAME_WINDOW_MANAGER_SLOT(08) GAME_WINDOW_MANAGER_SLOT(09)
	GAME_WINDOW_MANAGER_SLOT(10) GAME_WINDOW_MANAGER_SLOT(11)
	GAME_WINDOW_MANAGER_SLOT(12) GAME_WINDOW_MANAGER_SLOT(13)
	GAME_WINDOW_MANAGER_SLOT(14) GAME_WINDOW_MANAGER_SLOT(15)
	GAME_WINDOW_MANAGER_SLOT(16) GAME_WINDOW_MANAGER_SLOT(17)
	GAME_WINDOW_MANAGER_SLOT(18) GAME_WINDOW_MANAGER_SLOT(19)
	GAME_WINDOW_MANAGER_SLOT(20) GAME_WINDOW_MANAGER_SLOT(21)
	GAME_WINDOW_MANAGER_SLOT(22) GAME_WINDOW_MANAGER_SLOT(23)
	GAME_WINDOW_MANAGER_SLOT(24) GAME_WINDOW_MANAGER_SLOT(25)
	GAME_WINDOW_MANAGER_SLOT(26) GAME_WINDOW_MANAGER_SLOT(27)
	GAME_WINDOW_MANAGER_SLOT(28) GAME_WINDOW_MANAGER_SLOT(29)
	GAME_WINDOW_MANAGER_SLOT(30) GAME_WINDOW_MANAGER_SLOT(31)
	GAME_WINDOW_MANAGER_SLOT(32) GAME_WINDOW_MANAGER_SLOT(33)
	GAME_WINDOW_MANAGER_SLOT(34) GAME_WINDOW_MANAGER_SLOT(35)
	GAME_WINDOW_MANAGER_SLOT(36) GAME_WINDOW_MANAGER_SLOT(37)
	GAME_WINDOW_MANAGER_SLOT(38) GAME_WINDOW_MANAGER_SLOT(39)
	GAME_WINDOW_MANAGER_SLOT(40)
#undef GAME_WINDOW_MANAGER_SLOT
};

class BfmeE976
{
public:
	virtual void slot00();
	virtual void stop();
	~BfmeE976();

private:
	char m_unmodelled[0x130];
};

class LanLobbyUserNamePrefs
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	~LanLobbyUserNamePrefs();

private:
	char m_unmodelled[0x10];
};

class LanLobbyTail
{
public:
	virtual void slot00();
	~LanLobbyTail();

	char m_padding[0x0e];
	unsigned char m_state;
	char m_tail[0x09];
};

class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

class BfmeAptFunctorMarker
{
public:
	virtual void slot00() = 0;

private:
	char m_unmodelled[0x3c];
};

// g_ names stand for vftables whose ??_7 names cannot be declared.
// retired debt ?g_01105690@@3QBDB: retail 0x01105690 is
// ??_7BfmeAptScreenSecondary@@6B@, which this TU's own class emits; the
// dtor below relies on the compiler's implicit vfptr store (which references
// that recorded name) instead of a TU-local alias.
// retired debt: ?g_01105A78@@3QBDB replaced with ??_7BfmeAptScreenLanLobby@@6BBfmeAptScreenBase@@@
extern "C" const char __identifier("??_7BfmeAptScreenLanLobby@@6BBfmeAptScreenBase@@@")[];
// retired debt: ?g_01105A74@@3QBDB replaced with ??_7BfmeAptScreenLanLobby@@6BS4Owner@@@
extern "C" const char __identifier("??_7BfmeAptScreenLanLobby@@6BS4Owner@@@")[];
#define g_01105A74 __identifier("??_7BfmeAptScreenLanLobby@@6BS4Owner@@@")
// retired debt: ?g_01105A28@@3QBDB replaced with ??_7BfmeAptScreenLanLobby@@6B@
// (dir32_addresses.csv records the primary table at 0x01105A28 under that name)
extern "C" const char __identifier("??_7BfmeAptScreenLanLobby@@6B@")[];
#define g_01105A28 __identifier("??_7BfmeAptScreenLanLobby@@6B@")

class BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenSecondary()
	{
	}
public:
	BFME_TABLE_BASE
	virtual void bfmeAptScreenSecondarySlot01() = 0;
	virtual void bfmeAptScreenSecondarySlot02() = 0;
	virtual void bfmeAptScreenSecondarySlot03() = 0;
	virtual void bfmeAptScreenSecondarySlot04() = 0;
	virtual void bfmeAptScreenSecondarySlot05() = 0;
	virtual void bfmeAptScreenSecondarySlot06() = 0;
	virtual void bfmeAptScreenSecondarySlot07() = 0;
	virtual void bfmeAptScreenSecondarySlot08() = 0;
	virtual void bfmeAptScreenSecondarySlot09() = 0;
	virtual void bfmeAptScreenSecondarySlot10() = 0;
	virtual void bfmeAptScreenSecondarySlot11() = 0;
	virtual void bfmeAptScreenSecondarySlot12() = 0;
	virtual void bfmeAptScreenSecondarySlot13() = 0;
	virtual void bfmeAptScreenSecondarySlot14() = 0;
	virtual void bfmeAptScreenSecondarySlot15() = 0;
};

extern LANAPI *TheLAN;
extern GameEngine *TheGameEngine;
extern GameWindowManager *TheWindowManager;

extern void j_00010f8c();
extern "C" void __identifier("?restorePreferencesRva005195B0@BfmeAptScreenLanLobby@@QAEXXZ")() throw(...);




void _bfme_closeAptScreen(const AsciiString &name);


class BfmeAptScreenLanLobby;
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;

class __declspec(novtable) BfmeAptScreenLanLobby
	: public _bfme_AptGameWindow, public BfmeAptFunctorMarker,
	  public BfmeAptScreenSecondary
{
public:
	virtual ~BfmeAptScreenLanLobby();

private:
	BfmeE976 m_subStop;
	LanLobbyUserNamePrefs m_prefs;
	UnicodeString m_name;
	char m_state[0x18];
	LanLobbyTail m_tail;
};

// ??1BfmeAptScreenLanLobby@@UAE@XZ
BfmeAptScreenLanLobby::~BfmeAptScreenLanLobby()
{
	*(const void ***)this = (const void **)__identifier("??_7BfmeAptScreenLanLobby@@6BBfmeAptScreenBase@@@");
	*(const void ***)((char *)this + 0x218) = (const void **)g_01105A74;
	*(const void ***)((char *)this + 0x258) = (const void **)g_01105A28;

	if (reinterpret_cast<BfmeAptScreenLanLobby *>(reinterpret_cast<BfmeObj935C * &>(g_rva012F4998LanLobby)) == this)
	{
		m_subStop.stop();
		if (TheLAN)
			TheLAN->slot13();
		((void (__fastcall *)(GameEngine *))j_00010f8c)(TheGameEngine);
		if (TheLAN)
		{
			TheLAN->shutdown(1);
		}
		*(volatile unsigned int *)&TheLAN = 0;

		m_tail.m_state = 0;
		{
			BfmeRetString name("AptLanLobby::InitGadgets");
			_bfme_closeAptScreen(reinterpret_cast<const AsciiString &>(name));
		}
		((void (__fastcall *)(BfmeAptScreenLanLobby *))__identifier("?restorePreferencesRva005195B0@BfmeAptScreenLanLobby@@QAEXXZ"))(this);
		m_prefs.slot03();
		if (TheWindowManager)
			TheWindowManager->slot40();
		*(volatile unsigned int *)&reinterpret_cast<BfmeObj935C * &>(g_rva012F4998LanLobby) = 0;
	}
}

// Nothing defines ??1BfmeE976@@QAE@XZ; its pin 0x0000B42E is thunks_002.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1BfmeE976@@QAE@XZ=?j_0000b42e@@YAXXZ")
// Nothing defines ??1LanLobbyTail@@QAE@XZ; its pin 0x0004598F is thunks_033.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1LanLobbyTail@@QAE@XZ=?bfmeDetach@Gen_00479A30@@QAEXXZ")
// Nothing defines ??1LanLobbyUserNamePrefs@@QAE@XZ; its pin 0x00040DB3 is thunks_029.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1LanLobbyUserNamePrefs@@QAE@XZ=?j_00040db3@@YAXXZ")
