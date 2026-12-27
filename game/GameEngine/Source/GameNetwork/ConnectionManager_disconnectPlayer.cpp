// cl: /DNDEBUG /MD /GX
//
// ConnectionManager::disconnectPlayer, retail 0x00666300, 578 bytes.
//
// Takes one player out of the network game: records the frame the slot left on,
// announces the departure, drops the slot's frame data and its connection when
// it is not already quitting, and moves the packet router role to the next slot
// of the succession order when the router itself left. The leaver is removed from
// that order and the result says which kind of player it was.
//
// Reference: Zero Hour GameNetwork/ConnectionManager.cpp disconnectPlayer and the
// BFME 2 body in Open-BFME-2 ConnectionManager_disconnectPlayer.cpp, which has the
// same command-ID histories cleared when the packet router changes.

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;

enum { MAX_SLOTS = 8 };

void __cdecl operator delete(void *block) throw();
extern "C" void *__cdecl memset(void *, int, unsigned int);

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

private:
	char pad[0x3C];
	UnsignedInt m_frame;
};

extern GameLogic *TheGameLogic;

class FrameDataManager
{
public:
	virtual ~FrameDataManager();
	Bool getIsQuitting();
};

class Connection
{
public:
	~Connection();
	void deleteInstance() { this->~Connection(); operator delete(this); }
	Int getQuitState() const { return m_quitState; }

private:
	Int m_quitState;
};

class BFMEConnectionManager
{
public:
	static void playMessageReceivedSound();
};

// class-gate: allow AsciiString the canonical ascii_string.h/unicode_string.h pair emits 568 B with 407 diffs; retail inlines these string members around StringBase
// class-gate: allow UnicodeString the canonical ascii_string.h/unicode_string.h pair emits 568 B with 407 diffs; retail inlines these string members around StringBase
template <class T> struct BFMEStringData
{
	Int references;
	UnsignedShort length;
	UnsignedShort capacity;
	T text[1];
};

template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
private:
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase &other);
	~StringBase();
	void releaseBuffer();
public:
	void set(const StringBase &other);
private:
	BFMEStringData<T> *m_data;
};

// Retail calls the wide releaseBuffer (0x008881D0) where this destructor inlines.
template <>
inline StringBase<unsigned short>::~StringBase()
{
	releaseBuffer();
}

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString(const UnicodeString &other) : StringBase<unsigned short>(other) {}
	~UnicodeString() {}
	UnicodeString &operator=(const UnicodeString &other) { set(other); return *this; }
	Int getLength() const { return m_data ? m_data->length : 0; }
	const unsigned short *str() const { return m_data ? m_data->text : L""; }
};

class GameSlot
{
public:
	UnsignedInt lastFrameInGame() const { return m_lastFrame; }
	void setLastFrameInGame(UnsignedInt frame) { m_lastFrame = frame; }

private:
	char pad[0x3C];
	UnsignedInt m_lastFrame;
};

class GameInfo
{
public:
	GameSlot *getSlot(Int playerID);
};

extern GameInfo *TheGameInfo;

class InGameUI;

struct BFMEMessageUIVTable
{
	void *unknown[15];
	void (__cdecl *message)(InGameUI *, AsciiString, ...);
};

class InGameUI
{
public:
	BFMEMessageUIVTable *vtable;
};

extern InGameUI *TheInGameUI;

// One bit for each command ID already received from a sender.
class BFMECommandIDHistory
{
public:
	void reset() { for (Int i = 0; i < WORD_COUNT; ++i) m_bits[i] = 0; }
	void clear() { memset(m_bits, 0, sizeof(m_bits)); }

private:
	enum { WORD_COUNT = 0x800 };
	UnsignedInt m_bits[WORD_COUNT];
};

enum PlayerLeaveCode
{
	PLAYERLEAVECODE_CLIENT,
	PLAYERLEAVECODE_LOCAL,
	PLAYERLEAVECODE_PACKETROUTER,
	PLAYERLEAVECODE_UNKNOWN
};

class ConnectionManager
{
public:
	UnicodeString getPlayerName(Int playerID);
	PlayerLeaveCode disconnectPlayer(Int playerID);

private:
	void clearCommandHistory(UnsignedInt player)
	{
		if (player < MAX_SLOTS)
			m_commandHistory[player].reset();
	}

	void *m_vtable;
	Connection *m_connections[MAX_SLOTS];
	BFMECommandIDHistory m_commandHistory[MAX_SLOTS + 1];
	void *m_transport;
	UnsignedInt m_localSlot;
	UnsignedInt m_packetRouterSlot;
	UnsignedInt m_packetRouterFallback[MAX_SLOTS];
	char m_unknown12050[0x30];
	Int m_playerState[MAX_SLOTS];
	char m_unknown120A0[0x44];
	FrameDataManager *m_frameData[MAX_SLOTS];
};

PlayerLeaveCode ConnectionManager::disconnectPlayer(Int playerID)
{
	PlayerLeaveCode result = PLAYERLEAVECODE_CLIENT;

	if (playerID < 0 || playerID >= MAX_SLOTS)
		return PLAYERLEAVECODE_UNKNOWN;

	if (TheGameInfo)
	{
		GameSlot *gameSlot = TheGameInfo->getSlot(playerID);
		if (gameSlot && !gameSlot->lastFrameInGame())
			gameSlot->setLastFrameInGame(TheGameLogic->getFrame());
	}

	UnicodeString name;
	name = getPlayerName(playerID);
	if (name.getLength() > 0 && m_connections[playerID])
	{
		TheInGameUI->vtable->message(TheInGameUI, AsciiString("Network:PlayerLeftGame"), name.str());
		BFMEConnectionManager::playMessageReceivedSound();
	}

	if (m_frameData[playerID] && !m_frameData[playerID]->getIsQuitting())
	{
		delete m_frameData[playerID];
		m_frameData[playerID] = 0;
	}

	Connection *connection = m_connections[playerID];
	if (connection && connection->getQuitState() == -1)
	{
		connection->deleteInstance();
		m_connections[playerID] = 0;
	}

	m_playerState[playerID] = 3;

	if (playerID == m_packetRouterSlot)
	{
		// The packet router left: the next slot in the order takes over.
		clearCommandHistory(m_packetRouterSlot);
		UnsignedInt index = 0;
		while (index < MAX_SLOTS - 1 && m_packetRouterFallback[index] != m_packetRouterSlot)
			++index;
		m_packetRouterSlot = m_packetRouterFallback[index + 1];
		clearCommandHistory(m_packetRouterSlot);
		if (m_localSlot != m_packetRouterSlot)
			m_commandHistory[MAX_SLOTS].clear();
		result = PLAYERLEAVECODE_PACKETROUTER;
	}

	if (m_localSlot == playerID)
		result = PLAYERLEAVECODE_LOCAL;

	// Take the player out of the succession order.
	Int index = 0;
	while (index < MAX_SLOTS && m_packetRouterFallback[index] != playerID)
		++index;
	for (Int i = index; i < MAX_SLOTS - 1; ++i)
		m_packetRouterFallback[i] = m_packetRouterFallback[i + 1];
	m_packetRouterFallback[MAX_SLOTS - 1] = -1;

	return result;
}
