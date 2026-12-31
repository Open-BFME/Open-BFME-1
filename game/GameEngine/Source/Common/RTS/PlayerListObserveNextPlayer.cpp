// cl: /DNDEBUG /MD /EHsc
//
// ?observeNextPlayer@PlayerList@@QAEX_N@Z
// Retail 0x000DFCD0..0x000DFFA6 (726 bytes, ret 4).
//
// Moves an observing local player on to the next or previous player worth
// watching, shows who is being observed, and points the shroud, taint and
// control bar at that player.
//
// Retail's thunk table confirms the decorated name; the Apt callback that calls
// this body is registered under "AptPalantir::OnBttnObserveNextPlayer". The
// structure is that of the matched Open-BFME-2 body at 0x002A8306
// (PlayerList_getNthPlayer.cpp).
//
// class-gate: allow UnicodeString retail inlines str() with its null test here; the canonical header calls StringBase<unsigned short>::str out of line

// Retail pushes 0x0041D98A here, the thunk 0x0001D98A of d_001072f0.

typedef int Int;
typedef bool Bool;
typedef unsigned short WideChar;

template <class T>
struct StringData
{
	Int m_references;
	unsigned short m_length;
	unsigned short m_capacity;
	T m_text[1];
};

template <class T>
class StringBase
{
	friend class UnicodeString;

	StringBase() : m_data(0) {}
	StringBase(const StringBase &other);
	void releaseBuffer();
	~StringBase() { releaseBuffer(); }

	StringData<T> *m_data;
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() {}
	UnicodeString(const UnicodeString &other) : StringBase<unsigned short>(other) {}
	~UnicodeString() {}
	const WideChar *str() const { return m_data ? m_data->m_text : L""; }
	void __cdecl format(UnicodeString format, ...);
};

class PlayerTemplate
{
public:
	UnicodeString getDisplayName() const;
};

class Player
{
public:
	Bool isPlayerActive() const;
	UnicodeString getPlayerDisplayName();
	const PlayerTemplate *getPlayerTemplate() const { return m_playerTemplate; }
	Int getPlayerIndex() const { return m_playerIndex; }
	Int getField2c() const { return field2c; }

private:
	char pad00[4];
	const PlayerTemplate *m_playerTemplate; // +0x04
	char pad08[0x1c];
	Int m_playerIndex; // +0x24
	char pad28[4];
	Int field2c; // +0x2C, set on players the observer skips
};

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual UnicodeString fetch(const char *label, Bool *exists = 0) = 0; // +0x28
};

class InGameUI
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2C() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38() = 0;
	virtual void slot3C() = 0;
	virtual void __cdecl message(UnicodeString format, ...) = 0; // +0x40
};

class ControlBar
{
public:
	Player *getObserverLookAtPlayer() const { return m_observerLookAtPlayer; }
	void setObserverLookAtPlayer(Player *player) { m_observerLookAtPlayer = player; }

private:
	char m_unknown00[0x274];
	Player *m_observerLookAtPlayer; // +0x274
};

class GameLogic
{
public:
	Int getGameMode() const { return m_gameMode; }

private:
	char m_unknown00[0x10c];
	Int m_gameMode; // +0x10C
};

// SubsystemRefreshCallbacks.cpp
void d_001072a0(Int, Int, Int);
// The recorded DIR32 is the jump entry at 0x0041D98A. Its target takes x, y and a byte.
typedef void (*TaintCellVisitor)(int, int, unsigned char);
extern "C" void __identifier("?d_001072f0@@YAXHHE@Z")() throw(...);
static __forceinline void d_001072f0()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?d_001072f0@@YAXHHE@Z"))();
}

typedef void (*ShroudRefreshProc)(Int, Int, Int);

// The two forwarders PlayerListSetLocalPlayer.cpp calls the same way.
class ShroudManager
{
public:
	void Rva008F7380SetNotify(Int playerIndex, ShroudRefreshProc refresh);
};

class BfmeTaintManager
{
public:
	void rva00880E10(TaintCellVisitor visitor);
};

class TaintManager;

extern GameTextInterface *TheGameText;
extern InGameUI *TheInGameUI;
extern ControlBar *TheControlBar;
extern GameLogic *TheGameLogic;
extern ShroudManager *TheShroudManager;
extern TaintManager *TheTaintManager;

void __stdcall destroyNotify(void *player); // 0x000DF8A0

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
};

class Snapshot
{
public:
	virtual void crc() = 0;
};

class PlayerList : public SubsystemInterface, public Snapshot
{
public:
	void observeNextPlayer(Bool forward);
	Player *getObservedPlayer() const;
	Int getPlayerCount() const { return m_playerCount; }
	Player *getNthPlayer(Int i) { return (i >= 0 && i < 32) ? m_players[i] : 0; }

private:
	Player *m_local;       // +0x0C
	Int m_playerCount;     // +0x10
	Player *m_players[32]; // +0x14
};

extern PlayerList *ThePlayerList;

// The local player, or the player an observing local player looks at.
inline Player *PlayerList::getObservedPlayer() const
{
	Player *player = m_local;
	if (player && !player->isPlayerActive() && TheControlBar && TheControlBar->getObserverLookAtPlayer())
		player = TheControlBar->getObserverLookAtPlayer();
	return player;
}

// Retail loads `this` before the call, so 0x000DF8A0 is a member here although
// its row carries a free __stdcall name. A class without bases keeps the member
// pointer one word long.
class Rva000DF8A0
{
public:
	void destroyNotifyMember(Player *player)
	{
		union
		{
			void(__stdcall *function)(void *);
			void (Rva000DF8A0::*member)(Player *);
		} call;
		call.function = destroyNotify;
		(this->*call.member)(player);
	}
};

void PlayerList::observeNextPlayer(Bool forward)
{
	if (m_local->isPlayerActive())
		return;
	Player *player = ThePlayerList->getObservedPlayer();
	if (!player)
		return;
	if (TheGameLogic->getGameMode() == 8 || TheGameLogic->getGameMode() == 4)
		return;

	Int step = forward ? 1 : -1;
	Int index = player->getPlayerIndex();
	Int observer = !player->isPlayerActive() ? player->getPlayerIndex() : -1;
	Player *p;
	Int i;
	for (i = 0; i < ThePlayerList->getPlayerCount(); ++i)
	{
		p = ThePlayerList->getNthPlayer(i);
		if (observer == -1 && p && !p->isPlayerActive() && p->getField2c() == 0)
			observer = i;
	}

	Int start = index;
	for (;;)
	{
		index += step;
		if (index >= ThePlayerList->getPlayerCount())
			index = 0;
		else if (index < 0)
			index = ThePlayerList->getPlayerCount();
		if (index == start)
			break;
		p = ThePlayerList->getNthPlayer(index);
		if (p && p->getField2c() == 0)
		{
			if (p->isPlayerActive() || index == observer)
				break;
		}
	}

	player = ThePlayerList->getNthPlayer(index);
	TheControlBar->setObserverLookAtPlayer(player);

	UnicodeString message;
	UnicodeString unused;
	if (!player->isPlayerActive())
		message.format(TheGameText->fetch("GUI:PlayerObservingAll"));
	else
		message.format(TheGameText->fetch("GUI:PlayerObservingSpecificHuman"),
			player->getPlayerDisplayName().str(), player->getPlayerTemplate()->getDisplayName().str());
	TheInGameUI->message(message);

	if (TheShroudManager)
		TheShroudManager->Rva008F7380SetNotify(player->getPlayerIndex(), d_001072a0);
	if (TheTaintManager)
		reinterpret_cast<BfmeTaintManager *>(TheTaintManager)->rva00880E10(reinterpret_cast<TaintCellVisitor>(d_001072f0));
	reinterpret_cast<Rva000DF8A0 *>(this)->destroyNotifyMember(player);
}
