// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// stlport

// The online custom match screen's staging-room entry (0x005409A0, 2224 bytes):
// Zero Hour's WOLGameSetupMenuInit moved onto the Apt screen. Returning from a game
// it leaves the screen; otherwise the host fills its own slot and the game from its
// preferences and a client sends its preferences to the host as PeerRequest options.
// The class views below model only what the body reads.

#include <string>
#include <vector>

#include "../../../../../Include/Common/ScalarTypes.h"
#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"

inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::UnicodeString(const UnicodeString &that)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that);
}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}
inline UnicodeString &UnicodeString::operator=(const UnicodeString &that)
{
	((StringBase<unsigned short> *)this)->set(*(const StringBase<unsigned short> *)&that);
	return *this;
}


class GameWindow;

class OptionPreferences
{
public:
	OptionPreferences();
	virtual ~OptionPreferences();
	int getFirewallBehavior();

private:
	unsigned char pad04[0x10];
};

class CustomMatchPreferences
{
public:
	int getPreferredColor();
	int getPreferredFaction();
	AsciiString getPreferredMap();

private:
	unsigned char data[0x14];
};

// upstream layout: inputs/reference/shims/nat/GameNetwork/GameSpy/PeerThread.h
class PeerRequest
{
public:
	PeerRequest();
	~PeerRequest();

	Int peerRequestType;

	std::string nick;
	std::wstring text;
	std::string password;
	std::string email;
	std::string id;
	std::string options;
	std::string ladderIP;
	std::string hostPingStr;
	std::string gameOptsMapName;
	std::string gameOptsPlayerNames[8];

	std::vector<bool> qmMaps;

	union
	{
		struct
		{
			Bool isStagingRoom;
		} UTM;

		Int m_unmodelled[44];
	};
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/PeerDefsImplementation.h
class GameSpyPeerMessageQueueInterface
{
public:
	virtual ~GameSpyPeerMessageQueueInterface() {}
	virtual void startThread() = 0;
	virtual void endThread() = 0;
	virtual Bool isThreadRunning() = 0;
	virtual Bool isConnected() = 0;
	virtual Bool isConnecting() = 0;
	virtual void addRequest(const PeerRequest &request) = 0;
};

extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;

enum SlotState
{
	SLOT_OPEN = 0
};

struct GameSlotConnectInfo
{
	unsigned int m_ip;
	unsigned short m_port;
};

class GameSlot
{
public:
	virtual void slot00();
	void setState(SlotState state, UnicodeString name, const GameSlotConnectInfo *info);
	void setMapAvailability(bool hasMap);
	UnicodeString getName() const;

	SlotState m_state;
	Bool m_isAccepted;
	int m_color;
	int m_startPos;
	int m_playerTemplate;
	unsigned char m_unmodelled18[0x20];
	int m_natBehavior;
	void setPlayerTemplate(int playerTemplate)
	{
		m_playerTemplate = playerTemplate;
		if (playerTemplate <= -2)
			m_startPos = -1;
	}
};

class GameSpyGameSlot : public GameSlot
{
public:
	void setPingString(AsciiString ping);
};

class GameInfo
{
public:
	void setMap(AsciiString mapName);
	void setMapCRC(unsigned int crc);
	void setMapSize(unsigned int size);
};

class GameSpyStagingRoom
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void adjustSlotsForMap();
	GameSpyGameSlot *getGameSpySlot(int index);

	unsigned char pad04[9];
	Bool m_inProgress;
	unsigned char pad0E[0x32];
	unsigned int getMapCRC() const { return m_mapCRC; }
	unsigned int getMapSize() const { return m_mapSize; }
	unsigned int m_mapCRC;
	unsigned int m_mapSize;
};

extern GameSpyStagingRoom *TheGameSpyGame;

class GameSpyInfo
{
public:
	virtual void slot00();
	virtual void reset();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void setCurrentGroupRoom(int room);
	virtual int getCurrentGroupRoom();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual Bool amIHost();
	virtual GameSpyStagingRoom *getCurrentStagingRoom();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual void registerTextWindow(GameWindow *window);
	virtual void slotE8();
	virtual void slotEC();
	virtual void slotF0();
	virtual void slotF4();
	virtual void slotF8();
	virtual void slotFC();
	virtual void slot100();
	virtual void slot104();
	virtual void slot108();
	virtual void slot10C();
	virtual void slot110();
	virtual const AsciiString & getPingString();
	virtual void slot118();
	virtual void slot11C();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12C();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13C();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual void slot14C();
	virtual void slot150();
	virtual void slot154();
	virtual Bool isDisconnectedAfterGameStart(int *reason);
};

class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual UnicodeString fetchKey(AsciiString label, Bool *exists = 0);
	virtual UnicodeString fetch(const char *label, Bool *exists = 0);
};

extern GameTextInterface *TheGameText;

class GameWindowManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual int winSetFocus(GameWindow *window);
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual unsigned int winSendSystemMsg(GameWindow *window, unsigned int message, unsigned int data1, unsigned int data2);
};

extern GameWindowManager *TheWindowManager;

class NAT
{
public:
	virtual ~NAT();
};

extern NAT *TheNAT;

class Shell
{
public:
	void popImmediate();
};

extern Shell *TheShell;

struct MapCacheNode
{
	unsigned char pad00[0x3C];
	unsigned int m_fileSize;
	unsigned int m_crc;
};

class MapCache
{
public:
	void updateCache();
	MapCacheNode *find(const AsciiString &key);

	MapCacheNode *m_header;
};

extern MapCache *TheMapCache;

class SkirmishScreenState
{
public:
	bool apply(void *game, int unknown);

private:
	unsigned char pad00[0x134];
};

class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

// The scripted-UI dispatcher (0x004675F0) under its ledger name.
class BfmeLevelAN
{
public:
	char *bfmeBuildAN(unsigned int level, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
};

// The ladder ranks sent to the host.
extern int g_Rva012F73D0;
extern int g_Rva012F73D4;

void postPeerRequest19();
void GameSpyCloseAllOverlays();
void GSMessageBoxOk(UnicodeString title, UnicodeString body, void (*okFunc)());
void GadgetListBoxReset(GameWindow *listbox);

inline void GadgetTextEntrySetText(GameWindow *window, UnicodeString text)
{
	TheWindowManager->winSendSystemMsg(window, 0x402F, (unsigned int)&text, 0);
}

class BfmeAptScreenOnlineCustomMatch
{
private:
	unsigned char pad00[0x34];
	unsigned char *field34;
	unsigned char pad38[8];
	SkirmishScreenState m_setup;
	CustomMatchPreferences m_prefs;
	int m_state;
	unsigned char pad18C[8];
	GameWindow *m_chatEntry;
	GameWindow *m_chatListbox;
	unsigned char pad19C[0x1C];
	int m_groupRoom;
	unsigned char pad1BC[0x19];
	Bool m_playGameEnabled;

public:
	bool Rva005406E0();
	void rva005409A0();
};

#define GAMESPY ((GameSpyInfo *)TheGameSpyInfo)
#define APT_CALL(name, count, arg0, arg1) \
	((BfmeLevelAN *)g_rva012F19E8WindowManager)->bfmeBuildAN(*(unsigned int *)(field34 + 0x250), \
		(int)name, count, (int)arg0, (int)arg1, 0, 0, 0)

void BfmeAptScreenOnlineCustomMatch::rva005409A0()
{
	if (TheGameSpyGame && TheGameSpyGame->m_inProgress)
	{
		TheGameSpyGame->m_inProgress = false;

		int disconReason;
		if (GAMESPY->isDisconnectedAfterGameStart(&disconReason))
		{
			AsciiString disconMunkee;
			disconMunkee.format("GUI:GSDisconReason%d", disconReason);
			UnicodeString title, body;
			title = TheGameText->fetch("GUI:GSErrorTitle");
			body = TheGameText->fetchKey(disconMunkee);
			GameSpyCloseAllOverlays();
			GSMessageBoxOk(title, body, 0);
			GAMESPY->reset();
			TheShell->popImmediate();
			return;
		}

		if (TheGameSpyPeerMessageQueue && TheGameSpyPeerMessageQueue->isConnected())
		{
			Rva005406E0();
			return;
		}
		TheShell->popImmediate();
		return;
	}

	postPeerRequest19();
	if (TheNAT)
	{
		delete TheNAT;
		TheNAT = 0;
	}
	m_groupRoom = GAMESPY->getCurrentGroupRoom();
	GAMESPY->setCurrentGroupRoom(0);
	GAMESPY->registerTextWindow(m_chatListbox);
	TheMapCache->updateCache();
	GameSpyStagingRoom *game = GAMESPY->getCurrentStagingRoom();
	GameSpyGameSlot *hostSlot = game->getGameSpySlot(0);
	hostSlot->m_isAccepted = true;
	if (GAMESPY->amIHost())
	{
		OptionPreferences natPref;
		CustomMatchPreferences &prefs = m_prefs;
		hostSlot->m_color = prefs.getPreferredColor();
		hostSlot->setPlayerTemplate(prefs.getPreferredFaction());
		hostSlot->m_natBehavior = natPref.getFirewallBehavior();
		hostSlot->setPingString(GAMESPY->getPingString());
		((GameInfo *)game)->setMap(prefs.getPreferredMap());
		for (int i = 1; i < 8; ++i)
		{
			GameSlot *slot = game->getGameSpySlot(i);
			GameSlotConnectInfo info = { 0, 0 };
			slot->setState(SLOT_OPEN, UnicodeString::TheEmptyString, &info);
		}

		AsciiString lowerMap = m_prefs.getPreferredMap();
		lowerMap.toLower();
		MapCacheNode *it = TheMapCache->find(lowerMap);
		if (it != TheMapCache->m_header)
		{
			hostSlot->setMapAvailability(true);
			((GameInfo *)game)->setMapCRC(it->m_crc);
			((GameInfo *)game)->setMapSize(it->m_fileSize);
			game->adjustSlotsForMap();
		}
	}
	else
	{
		OptionPreferences natPref;
		AsciiString options;
		PeerRequest req;
		UnicodeString uName = hostSlot->getName();
		AsciiString aName;
		aName.translate(uName);
		req.peerRequestType = 13;
		req.UTM.isStagingRoom = true;
		req.id = "REQ/";
		req.nick = aName.str();
		CustomMatchPreferences &prefs = m_prefs;
		options.format("PlayerTemplate=%d", prefs.getPreferredFaction());
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		options.format("Color=%d", prefs.getPreferredColor());
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		options.format("NAT=%d", natPref.getFirewallBehavior());
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		options.format("Ping=%s", GAMESPY->getPingString().str());
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		options.format("LadderRank1v1=%d", g_Rva012F73D0);
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		options.format("LadderRank2v2=%d", g_Rva012F73D4);
		req.options = options.str();
		TheGameSpyPeerMessageQueue->addRequest(req);
		((GameInfo *)game)->setMapCRC(game->getMapCRC());
		((GameInfo *)game)->setMapSize(game->getMapSize());
	}

	m_setup.apply(game, 0);
	GadgetListBoxReset(m_chatListbox);
	GadgetTextEntrySetText(m_chatEntry, UnicodeString::TheEmptyString);
	GAMESPY->slotCC();
	TheWindowManager->winSetFocus(m_chatEntry);
	if (m_state == 5)
	{
		APT_CALL("CallChild", 2, "gotoAndPlay", "_host");
		m_playGameEnabled = false;
		APT_CALL("CallChild", 1, "DisableButtonPlayGame", 0);
		m_state = 6;
	}
	else if (m_state == 11)
	{
		APT_CALL("CallChild", 1, "ClosePassword", 0);
		APT_CALL("CallChild", 2, "gotoAndPlay", "_join");
		m_state = 12;
	}
}
