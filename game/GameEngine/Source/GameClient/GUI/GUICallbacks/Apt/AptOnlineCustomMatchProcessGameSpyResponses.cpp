// ?ProcessGameSpyResponses@AptOnlineCustomMatch@@UAEXXZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// AptOnlineCustomMatch::ProcessGameSpyResponses, 0x00541480, 11,736 bytes with its
// three switch tables: the online custom match screen's GameSpy response pump.
//
// It is Zero Hour's WOLLobbyMenuUpdate and WOLGameSetupMenuUpdate response loops
// moved onto one Apt screen (semantic guide), with Open-BFME-2's
// AptOnlineCustomMatchProcessGameSpyResponses.cpp as the lead for the statement
// structure. Offsets, virtual slots, payload fields and callees are read from this
// target; the GameSpy slot and payload names follow WOLLobbyMenuUpdate.cpp, whose
// bodies are matched. The function's own name is EA's (ea_evidence.csv).

#define _STLP_USE_STATIC_LIB
#include "ascii_string.h"
#include "unicode_string.h"
#include <map>
#include <string>
#include <sstream>
#include "../../../../../Include/Common/ScalarTypes.h"

inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::UnicodeString(const UnicodeString &that)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that);
}
inline UnicodeString::UnicodeString(const wchar_t *text)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase((const unsigned short *)text);
}
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }
inline UnicodeString &UnicodeString::operator=(const UnicodeString &that)
{
	((StringBase<unsigned short> *)this)->set(*(const StringBase<unsigned short> *)&that);
	return *this;
}

extern "C" int __cdecl strcmp(const char *, const char *);
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);
extern "C" __declspec(dllimport) int __cdecl atoi(const char *);
extern "C" __declspec(dllimport) char *__cdecl strncpy(char *, const char *, unsigned int);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long);

enum { MAX_SLOTS = 8, PLAYERTEMPLATE_OBSERVER = -2, STATE_GAME_STARTING = 13 };

class PeerResponse
{
public:
	enum
	{
		PEERRESPONSE_DISCONNECT = 1,
		PEERRESPONSE_MESSAGE = 2,
		PEERRESPONSE_STAGINGROOM = 4,
		PEERRESPONSE_STAGINGROOMLISTCOMPLETE = 5,
		PEERRESPONSE_JOINGROUPROOM = 7,
		PEERRESPONSE_CREATESTAGINGROOM = 8,
		PEERRESPONSE_JOINSTAGINGROOM = 9,
		PEERRESPONSE_PLAYERJOIN = 10,
		PEERRESPONSE_PLAYERLEFT = 11,
		PEERRESPONSE_PLAYERINFO = 13,
		PEERRESPONSE_PLAYERCHANGEDFLAGS = 14,
		PEERRESPONSE_ROOMUTM = 15,
		PEERRESPONSE_PLAYERUTM = 16,
		PEERRESPONSE_GAMESTART = 18,
		PEERRESPONSE_FAILEDTOHOST = 19,
		PEERRESPONSE_SYSTEMTEXT = 20,
		PEERRESPONSE_22 = 22
	};

	PeerResponse();
	~PeerResponse();

	int peerResponseType;
	std::string groupRoomName, nick, oldNick;
	std::wstring text;
	std::string locale, stagingServerGameOptions;
	std::wstring stagingServerName;
	std::string stagingServerPingString, stagingServerLadderIP, stagingRoomMapName;
	std::string stagingRoomPlayerNames[MAX_SLOTS];
	std::string command, commandOptions;

	union
	{
		struct { int reason; } discon;
		struct { int id; bool ok; } joinGroupRoom;
		struct { int result; } createStagingRoom;
		struct { int id; bool ok; bool isHostPresent; int result; } joinStagingRoom;
		struct { int seed; } gameStart;
		struct { bool isPrivate; bool isAction; int profileID; } message;
		unsigned char bytes[0x23C];
		struct { int profileID, wins, losses, roomType, flags; unsigned int IP; } player;
		struct
		{
			int id, action;
			bool isStaging, requiresPassword, allowObservers;
			unsigned int version, exeCRC, iniCRC, rvaPayload18;
			unsigned short ladderPort;
			int wins[MAX_SLOTS], losses[MAX_SLOTS], profileID[MAX_SLOTS], faction[MAX_SLOTS], color[MAX_SLOTS];
			int numPlayers, numObservers, maxPlayers, percentComplete, useStats;
		} stagingRoom;
	};
};
typedef char PeerResponseSize[sizeof(PeerResponse) == 0x330 ? 1 : -1];

enum { PEER_ADD, PEER_UPDATE, PEER_REMOVE, PEER_CLEAR };

class PeerRequest
{
public:
	enum { PEERREQUEST_UTMPLAYER = 13 };

	PeerRequest();
	~PeerRequest();

	int peerRequestType;
	std::string nick;
	std::wstring text;
	std::string password, email, id, options;
	unsigned char pad4C[0xE4 - 0x4C];
	struct { bool isStagingRoom; } UTM; // +0xE4
	unsigned char padE5[0x194 - 0xE5];
};
typedef char PeerRequestSize[sizeof(PeerRequest) == 0x194 ? 1 : -1];

class PlayerInfo
{
public:
	AsciiString m_name, m_baseName, m_locale;
	int m_wins, m_losses, m_profileID, m_flags, m_rankPoints, m_rva20, m_rva24, m_rva28, m_side, m_preorder;
	PlayerInfo();
	PlayerInfo(const PlayerInfo &);
	~PlayerInfo();
};
struct AsciiComparator
{
	bool operator()(AsciiString, AsciiString) const;
};
typedef std::map<AsciiString, PlayerInfo, AsciiComparator> PlayerInfoMap;

struct GameSlotConnectInfo
{
	unsigned int m_ip;
	unsigned short m_port;
};
struct IPPort
{
	IPPort(unsigned int ip, unsigned short port) : m_ip(ip), m_port(port) {}
	unsigned int m_ip;
	unsigned short m_port;
};
enum SlotState { SLOT_OPEN = 0, SLOT_EASY_AI = 2, SLOT_MED_AI = 3, SLOT_BRUTAL_AI = 4, SLOT_PLAYER = 5 };

class GameSlot
{
public:
	GameSlot();
	GameSlot(const GameSlot &);
	~GameSlot();
	virtual void slot00();
	bool isPlayer(AsciiString name) const;
	bool isHuman() const;
	bool isOpen() const;
	bool isOccupied() const;
	void setState(SlotState state, UnicodeString name, const GameSlotConnectInfo *info);
	void setName(UnicodeString name);
	UnicodeString getName() const;
	void setPlayerTemplate(int playerTemplate);
	void setMapAvailability(bool available);
	void setColor(int color) { m_color = color; }
	unsigned int getIP() const { return m_ipPort.m_ip; }
	void setIP(unsigned int ip)
	{
		IPPort ipPort = m_ipPort;
		ipPort.m_ip = ip;
		m_ipPort = ipPort;
	}

	int m_state;
	bool m_isAccepted, m_hasMap;
	int m_color;
	int m_startPos;
	int m_playerTemplate;
	int m_teamNumber;
	unsigned char pad1C[0x30 - 0x1C];
	IPPort m_ipPort;                           // +0x30
	int m_natBehavior;                         // +0x38
	unsigned char pad3C[0x44 - 0x3C];
};
typedef char GameSlotSize[sizeof(GameSlot) == 0x44 ? 1 : -1];

class GameSpyGameSlot : public GameSlot
{
public:
	void setPingString(AsciiString ping);
	void setProfileID(int id) { m_profileID = id; }
	void setWins(int wins) { m_wins = wins; }
	void setLosses(int losses) { m_losses = losses; }

	int m_profileID;                           // +0x44
	unsigned char pad48[0x58 - 0x48];
	int m_wins, m_losses;                      // +0x58
	unsigned char pad60[0x68 - 0x60];
	int m_ladderRank1v1, m_ladderRank2v2;      // +0x68
	unsigned char pad70[0x78 - 0x70];
};

class GameInfo
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void reset();
	virtual void startGame(int gameID);
	virtual bool slot10();
	virtual int getLocalSlotNum() const;
	virtual void resetAccepted();
	GameSlot *getSlot(int index);
	const GameSlot *getConstSlot(int index) const;
	int getSlotNum(AsciiString name) const;
	void setSlot(int index, GameSlot slot);
	void setMap(AsciiString map);
	AsciiString getMap() const;

	unsigned char pad04[0x0C - 0x04];
	bool m_inGame, m_inProgress;               // +0x0C
	unsigned char pad0E[0x40 - 0x0E];
	unsigned int m_mapCRC;                     // +0x40
	unsigned char pad44[0x54 - 0x44];
	int m_useStats;                            // +0x54
};

class GameSpyStagingRoom : public GameInfo
{
public:
	GameSpyStagingRoom();
	GameSpyStagingRoom(const GameSpyStagingRoom &);
	~GameSpyStagingRoom();
	GameSpyStagingRoom &operator=(const GameSpyStagingRoom &);
	GameSpyGameSlot *getGameSpySlot(int index);
	void setGameName(UnicodeString name);
	void setPingString(AsciiString ping);
	void setLadderIP(AsciiString ip);

	unsigned char pad58[0x41C - 0x58];
	int m_id;                                  // +0x41C
	unsigned char pad420[0x428 - 0x420];
	bool m_requiresPassword, m_allowObservers; // +0x428
	unsigned int m_version, m_exeCRC, m_iniCRC, m_rva438;
	unsigned char pad43C[0x450 - 0x43C];
	unsigned short m_ladderPort;               // +0x450
	int m_reportedNumPlayers, m_reportedMaxPlayers, m_reportedNumObservers;
	int m_seed;                                // +0x460, taken from the game start response
	int m_rva464;
};
typedef char GameSpyStagingRoomSize[sizeof(GameSpyStagingRoom) == 0x468 ? 1 : -1];

class GameWindow;
typedef int Color;
enum { GSCOLOR_DEFAULT = 0 };
extern Color GameSpyColor[];

#define GAMESPY_SLOT(n) virtual void slot##n()
class GameSpyInfoInterface
{
public:
	GAMESPY_SLOT(00); virtual void reset(); GAMESPY_SLOT(08); GAMESPY_SLOT(0C);
	GAMESPY_SLOT(10); GAMESPY_SLOT(14); GAMESPY_SLOT(18); GAMESPY_SLOT(1C); GAMESPY_SLOT(20);
	virtual void joinBestGroupRoom(bool force);
	virtual void setCurrentGroupRoom(int id);
	GAMESPY_SLOT(2C); GAMESPY_SLOT(30); GAMESPY_SLOT(34);
	virtual void slot38(int id);
	GAMESPY_SLOT(3C);
	virtual void updatePlayerInfo(PlayerInfo info, AsciiString oldNick);
	virtual void playerLeftGroupRoom(AsciiString nick);
	virtual PlayerInfoMap *getPlayerInfoMap();
	GAMESPY_SLOT(4C); GAMESPY_SLOT(50); GAMESPY_SLOT(54); GAMESPY_SLOT(58); GAMESPY_SLOT(5C);
	GAMESPY_SLOT(60); GAMESPY_SLOT(64);
	virtual AsciiString getLocalName();
	GAMESPY_SLOT(6C); GAMESPY_SLOT(70); GAMESPY_SLOT(74); GAMESPY_SLOT(78); GAMESPY_SLOT(7C);
	GAMESPY_SLOT(80); GAMESPY_SLOT(84); GAMESPY_SLOT(88); GAMESPY_SLOT(8C); GAMESPY_SLOT(90);
	virtual void clearStagingRoomList();
	GAMESPY_SLOT(98); GAMESPY_SLOT(9C);
	virtual void addStagingRoom(GameSpyStagingRoom room);
	virtual void updateStagingRoom(GameSpyStagingRoom room);
	virtual void removeStagingRoom(GameSpyStagingRoom room);
	GAMESPY_SLOT(AC);
	virtual void leaveStagingRoom();
	virtual void markAsStagingRoomHost();
	GAMESPY_SLOT(B8);
	virtual void sawFullGameList();
	virtual bool amIHost();
	virtual GameSpyStagingRoom *getCurrentStagingRoom();
	GAMESPY_SLOT(C8);
	virtual void setGameOptions();
	GAMESPY_SLOT(D0); GAMESPY_SLOT(D4); GAMESPY_SLOT(D8); GAMESPY_SLOT(DC);
	GAMESPY_SLOT(E0); GAMESPY_SLOT(E4); GAMESPY_SLOT(E8);
	virtual int addText(UnicodeString text, Color color, GameWindow *window);
	virtual int addChat(AsciiString nick, int profileID, UnicodeString text, bool isPublic, bool isAction, GameWindow *window);
	GAMESPY_SLOT(F4); GAMESPY_SLOT(F8); GAMESPY_SLOT(FC);
	GAMESPY_SLOT(100); GAMESPY_SLOT(104); GAMESPY_SLOT(108); GAMESPY_SLOT(10C);
	GAMESPY_SLOT(110); GAMESPY_SLOT(114); GAMESPY_SLOT(118); GAMESPY_SLOT(11C);
	GAMESPY_SLOT(120); GAMESPY_SLOT(124); GAMESPY_SLOT(128); GAMESPY_SLOT(12C);
	GAMESPY_SLOT(130); GAMESPY_SLOT(134); GAMESPY_SLOT(138); GAMESPY_SLOT(13C);
	GAMESPY_SLOT(140); GAMESPY_SLOT(144); GAMESPY_SLOT(148); GAMESPY_SLOT(14C);
	GAMESPY_SLOT(150); GAMESPY_SLOT(154); GAMESPY_SLOT(158); GAMESPY_SLOT(15C);
	GAMESPY_SLOT(160); GAMESPY_SLOT(164); GAMESPY_SLOT(168);
	virtual int getMaxMessagesPerUpdate();
};

class GameSpyPeerMessageQueueInterface
{
public:
	GAMESPY_SLOT(00); GAMESPY_SLOT(04); GAMESPY_SLOT(08); GAMESPY_SLOT(0C); GAMESPY_SLOT(10); GAMESPY_SLOT(14);
	virtual void addRequest(const PeerRequest &request);
	GAMESPY_SLOT(1C); GAMESPY_SLOT(20);
	virtual bool getResponse(PeerResponse &response);
};

class GameTextInterface
{
public:
	GAMESPY_SLOT(00); GAMESPY_SLOT(04); GAMESPY_SLOT(08); GAMESPY_SLOT(0C); GAMESPY_SLOT(10);
	GAMESPY_SLOT(14); GAMESPY_SLOT(18); GAMESPY_SLOT(1C); GAMESPY_SLOT(20);
	virtual UnicodeString fetchKey(AsciiString label, bool *exists = 0);
	virtual UnicodeString fetch(const char *label, bool *exists = 0);
};

class PSPlayerStats
{
public:
	PSPlayerStats(const PSPlayerStats &);
	~PSPlayerStats();
	int id;
	unsigned char pad04[0x1C4 - 0x04];
};

class PSRequest
{
public:
	enum { PSREQUEST_READPLAYERSTATS = 0 };
	PSRequest();
	~PSRequest();
	int requestType;
	PSPlayerStats player;
	unsigned char tail[0x210 - 0x1C8];
};

class GameSpyPSMessageQueueInterface
{
public:
	GAMESPY_SLOT(00); GAMESPY_SLOT(04); GAMESPY_SLOT(08); GAMESPY_SLOT(0C);
	virtual void addRequest(const PSRequest &request);
	GAMESPY_SLOT(14); GAMESPY_SLOT(18); GAMESPY_SLOT(1C);
	virtual void trackPlayerStats(PSPlayerStats stats);
	virtual PSPlayerStats findPlayerStatsByID(int id);
	static PSPlayerStats parsePlayerKVPairs(std::string pairs);
};

// The screen's +0x40 game setup member; the pinned helpers keep the names their
// own matched bodies were recorded under.
class MpGameSetup
{
public:
	GAMESPY_SLOT(00);
	virtual void notifyLeave();
};
#undef GAMESPY_SLOT
class Gen_00523380 { public: void bfmeSetSlot(unsigned short slot, unsigned char value); };
class Rva00523340Object { public: void dispatchOnce(); };
class BfmeE976 { public: void bfmeGo976E(); };

extern GameSpyInfoInterface *TheGameSpyInfo;
extern GameSpyStagingRoom *TheGameSpyGame;
extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;
extern GameSpyPSMessageQueueInterface *TheGameSpyPSMessageQueue;
extern GameTextInterface *TheGameText;

class NAT { public: void processGlobalMessage(int slot, const char *options); };
extern NAT *TheNAT;

class MapMetaData
{
public:
	UnicodeString bfme_getDisplayName();
	UnicodeString m_displayName;
	unsigned char pad04[0x26 - 0x04];
	bool m_isOfficial;                         // +0x26
};
class MapCache { public: const MapMetaData *findMap(AsciiString map); };
extern MapCache *TheMapCache;

class PlayerTemplateStore { public: int getPlayerTemplateCount() const; };
extern PlayerTemplateStore *ThePlayerTemplateStore;
class MultiplayerSettings { public: int getNumColors(); };
extern MultiplayerSettings *TheMultiplayerSettings;
class Shell { public: void pop(); };
extern Shell *TheShell;
class GameState
{
public:
	AsciiString portableMapPathToRealMapPath(const AsciiString &path) const;
	AsciiString getMapLeafName(const AsciiString &path) const;
};
extern GameState *TheGameState;
class WindowManager { public: void add(void *movie, const char *function, int count, const char *argument, int, int, int, int); };
extern WindowManager *g_rva012F19E8WindowManager;

// Screen members whose matched bodies are recorded under other class views.
// Call view: 0x005409A0 has no C++ row on this branch.
class OnlineCustomMatchCalls00541480
{
public:
	void rva005409A0();
};
class BfmeAptScreenOnlineCustomMatch
{
public:
	bool Rva005406E0();
	void applyStagingRoomRefresh();
};
class Rva005397D0AptScreen { public: void rva005397D0PopulateGroupRoomListbox(); };

void HandleBuddyResponses();
void HandlePersistentStorageResponses();
void GameSpyCloseAllOverlays();
void GSMessageBoxOk(UnicodeString title, UnicodeString body, void (*okFunc)());
void TearDownGameSpy();
void SendStatsToOtherPlayers(const GameInfo *game);
bool WouldMapTransfer(GameInfo *game);
void postPeerRequest19();
bool ParseAsciiStringToGameInfo(GameInfo *game, AsciiString options, bool flag);
std::wstring MultiByteToWideCharSingleLine(const char *orig);
// Declared nonthrowing: the caller gives the compared temporary no unwind state.
bool operator==(const StringBase<char> &, const char *) throw();

static inline void appendChar(AsciiString &text, char c)
{
	((StringBase<char> *)&text)->concat(&c, 1);
}

struct AptOnlineCustomMatchOwner
{
	unsigned char pad000[0x250];
	void *m_movie; // +0x250
};

class AptOnlineCustomMatch
{
public:
	virtual void ProcessGameSpyResponses();

private:
	// Fills a PlayerInfo from a player response. Its matched body never reads ECX, but
	// all six calls here load it with this.
	void FillPlayerInfo(const PeerResponse *response, PlayerInfo *info);
	void enterStagingRoom() { ((OnlineCustomMatchCalls00541480 *)this)->rva005409A0(); }
	void returnToLobby() { ((BfmeAptScreenOnlineCustomMatch *)this)->Rva005406E0(); }
	void refreshGamesList() { ((BfmeAptScreenOnlineCustomMatch *)this)->applyStagingRoomRefresh(); }
	void populateGroupRooms() { ((Rva005397D0AptScreen *)this)->rva005397D0PopulateGroupRoomListbox(); }

	unsigned char pad004[0x34 - 0x04];
	AptOnlineCustomMatchOwner *m_owner;        // +0x034
	unsigned char pad038[0x40 - 0x38];
	MpGameSetup m_setup;                       // +0x040
	unsigned char pad044[0x50 - 0x44];
	bool m_setupChanged;                       // +0x050
	unsigned char pad051[0x188 - 0x51];
	int m_state;                               // +0x188
	unsigned char pad18C[0x198 - 0x18C];
	GameWindow *m_chatWindow;                  // +0x198
	unsigned char pad19C[0x1B4 - 0x19C];
	bool m_passwordPopUp;                      // +0x1B4
	unsigned char pad1B5[0x1BC - 0x1B5];
	int m_localSlot;                           // +0x1BC
	unsigned int field1C0;
	unsigned int m_lastSlotlistTime;           // +0x1C4
	bool m_initialAcceptEnable;                // +0x1C8
};

void AptOnlineCustomMatch::ProcessGameSpyResponses()
{
	HandleBuddyResponses();
	HandlePersistentStorageResponses();
	int allowedMessages = TheGameSpyInfo->getMaxMessagesPerUpdate();
	PeerResponse response;
	bool sawImportantMessage = false;
	while (allowedMessages-- && !sawImportantMessage && TheGameSpyPeerMessageQueue->getResponse(response))
	{
		switch (response.peerResponseType)
		{
		case PeerResponse::PEERRESPONSE_CREATESTAGINGROOM:
			if (response.createStagingRoom.result == 0)
			{
				TheGameSpyInfo->markAsStagingRoomHost();
				TheGameSpyInfo->setGameOptions();
				GameSpyStagingRoom *game = TheGameSpyInfo->getCurrentStagingRoom();
				if (game)
					enterStagingRoom();
			}
			else
			{
				GSMessageBoxOk(TheGameText->fetch("APT:CreateGame"), TheGameText->fetch("GUI:GSFailedToHost"), 0);
				returnToLobby();
			}
			break;
		case PeerResponse::PEERRESPONSE_JOINGROUPROOM:
			sawImportantMessage = true;
			if (response.joinGroupRoom.ok)
			{
				TheGameSpyInfo->setCurrentGroupRoom(response.joinGroupRoom.id);
				TheGameSpyInfo->slot38(response.joinGroupRoom.id);
				TheGameSpyInfo->getPlayerInfoMap()->clear();
				populateGroupRooms();
			}
			else
			{
				TheGameSpyInfo->joinBestGroupRoom(true);
				populateGroupRooms();
			}
			break;
		case PeerResponse::PEERRESPONSE_STAGINGROOMLISTCOMPLETE:
			TheGameSpyInfo->sawFullGameList();
			refreshGamesList();
			break;
		case PeerResponse::PEERRESPONSE_STAGINGROOM:
		{
			GameSpyStagingRoom room;
			switch (response.stagingRoom.action)
			{
			case PEER_CLEAR:
				TheGameSpyInfo->clearStagingRoomList();
				break;
			case PEER_ADD:
			case PEER_UPDATE:
			{
				if (response.stagingRoom.percentComplete == 100)
					TheGameSpyInfo->sawFullGameList();
				bool hasMap = true;
				if (response.stagingRoomMapName.size() == 0)
					hasMap = false;
				bool own = operator==((const StringBase<char> &)TheGameSpyInfo->getLocalName(),
									  response.stagingRoomPlayerNames[0].c_str());
				if (own || !hasMap)
				{
					room.m_id = response.stagingRoom.id;
					TheGameSpyInfo->removeStagingRoom(room);
					break;
				}
				room.setGameName(UnicodeString(response.stagingServerName.c_str()));
				room.m_useStats = response.stagingRoom.useStats;
				room.m_id = response.stagingRoom.id;
				room.m_requiresPassword = response.stagingRoom.requiresPassword;
				room.m_version = response.stagingRoom.version;
				room.m_exeCRC = response.stagingRoom.exeCRC;
				room.m_iniCRC = response.stagingRoom.iniCRC;
				room.m_rva438 = response.stagingRoom.rvaPayload18;
				room.m_allowObservers = response.stagingRoom.allowObservers;
				room.setPingString(AsciiString(response.stagingServerPingString.c_str()));
				room.setLadderIP(AsciiString(response.stagingServerLadderIP.c_str()));
				room.m_ladderPort = response.stagingRoom.ladderPort;
				room.m_reportedNumPlayers = response.stagingRoom.numPlayers;
				room.m_reportedMaxPlayers = response.stagingRoom.maxPlayers;
				room.m_reportedNumObservers = response.stagingRoom.numObservers;
				AsciiString map(response.stagingRoomMapName.c_str()), normalised("");
				for (int i = 0; i < map.getLength(); ++i)
				{
					char read = map.getCharAt(i);
					if (read != '/')
						appendChar(normalised, read);
					else
						appendChar(normalised, '\\');
				}
				room.setMap(TheGameState->portableMapPathToRealMapPath(normalised));
				for (int i = 0; i < MAX_SLOTS; ++i)
				{
					GameSpyGameSlot *slot = room.getGameSpySlot(i);
					if (slot)
					{
						slot->setWins(response.stagingRoom.wins[i]);
						slot->setLosses(response.stagingRoom.losses[i]);
						slot->setProfileID(response.stagingRoom.profileID[i]);
						slot->setPlayerTemplate(response.stagingRoom.faction[i]);
						slot->setColor(response.stagingRoom.color[i]);
						int id = response.stagingRoom.profileID[i];
						if (id == 2)
						{
							GameSlotConnectInfo connect = {0, 0};
							slot->setState(SLOT_EASY_AI, UnicodeString::TheEmptyString, &connect);
						}
						else if (id == 3)
						{
							GameSlotConnectInfo connect = {0, 0};
							slot->setState(SLOT_MED_AI, UnicodeString::TheEmptyString, &connect);
						}
						else if (id == 4)
						{
							GameSlotConnectInfo connect = {0, 0};
							slot->setState(SLOT_BRUTAL_AI, UnicodeString::TheEmptyString, &connect);
						}
						else if (response.stagingRoomPlayerNames[i].size() > 0)
						{
							UnicodeString name;
							name.translate(AsciiString(response.stagingRoomPlayerNames[i].c_str()));
							GameSlotConnectInfo connect = {0, 0};
							slot->setState(SLOT_PLAYER, name, &connect);
						}
						else
						{
							GameSlotConnectInfo connect = {0, 0};
							slot->setState(SLOT_OPEN, UnicodeString::TheEmptyString, &connect);
						}
					}
				}
				if (response.stagingRoom.action == PEER_ADD)
					TheGameSpyInfo->addStagingRoom(room);
				else
					TheGameSpyInfo->updateStagingRoom(room);
				break;
			}
			case PEER_REMOVE:
				room.m_id = response.stagingRoom.id;
				TheGameSpyInfo->removeStagingRoom(room);
				break;
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_JOINSTAGINGROOM:
		{
			sawImportantMessage = true;
			if (m_passwordPopUp)
			{
				m_passwordPopUp = false;
				void *movie = m_owner->m_movie;
				g_rva012F19E8WindowManager->add(movie, "CallChild", 1, "ClosePassword", 0, 0, 0, 0);
			}
			bool isHostPresent = true;
			if (response.joinStagingRoom.ok == true)
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (!room)
					isHostPresent = false;
				else
				{
					isHostPresent = false;
					for (int i = 0; i < MAX_SLOTS; ++i)
					{
						AsciiString hostName;
						hostName.translate(room->getConstSlot(0)->getName());
						const char *playerName = response.stagingRoomPlayerNames[i].c_str();
						char buf[256] = "";
						strncpy(buf, playerName, 255);
						if (strcmp(hostName.str(), buf) == 0)
							isHostPresent = true;
					}
				}
			}
			if (response.joinStagingRoom.ok == true && isHostPresent)
			{
				GameSpyStagingRoom *joined = TheGameSpyInfo->getCurrentStagingRoom();
				if (joined)
					enterStagingRoom();
			}
			else
			{
				UnicodeString error;
				switch (response.joinStagingRoom.result)
				{
				case 1:
					error = TheGameText->fetch("GUI:JoinFailedRoomFull");
					break;
				case 2:
					error = TheGameText->fetch("GUI:JoinFailedInviteOnly");
					break;
				case 3:
					error = TheGameText->fetch("GUI:JoinFailedBannedFromRoom");
					break;
				case 4:
					error = TheGameText->fetch("GUI:JoinFailedBadPassword");
					break;
				case 5:
					error = TheGameText->fetch("GUI:JoinFailedAlreadyInRoom");
					break;
				case 7:
					error = TheGameText->fetch("GUI:JoinFailedNoConnection");
					break;
				case 9:
					error = TheGameText->fetch("GUI:JoinFailedGameInPlay");
					break;
				default:
					error = TheGameText->fetch("GUI:JoinFailedDefault");
					break;
				}
				GSMessageBoxOk(TheGameText->fetch("GUI:JoinFailedDefault"), error, 0);
				returnToLobby();
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_FAILEDTOHOST:
			TheGameSpyInfo->addText(TheGameText->fetch("GUI:GSFailedToHost"), GameSpyColor[GSCOLOR_DEFAULT], 0);
			break;
		case PeerResponse::PEERRESPONSE_GAMESTART:
		{
			sawImportantMessage = true;
			GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
			if (room && room->m_inGame && TheGameSpyGame)
			{
				SendStatsToOtherPlayers(TheGameSpyGame);
				m_setup.notifyLeave();
				room->m_seed = response.gameStart.seed;
				*TheGameSpyGame = *room;
				TheGameSpyGame->startGame(0);
				m_state = STATE_GAME_STARTING;
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_PLAYERCHANGEDFLAGS:
		{
			PlayerInfo info;
			FillPlayerInfo(&response, &info);
			TheGameSpyInfo->updatePlayerInfo(info, AsciiString::TheEmptyString);
			m_setupChanged = true;
			break;
		}
		case PeerResponse::PEERRESPONSE_PLAYERINFO:
		{
			PlayerInfo info;
			FillPlayerInfo(&response, &info);
			TheGameSpyInfo->updatePlayerInfo(info, AsciiString::TheEmptyString);
			m_setupChanged = true;
			TheGameSpyInfo->setGameOptions();
			break;
		}
		case PeerResponse::PEERRESPONSE_22:
		{
			PlayerInfo info;
			FillPlayerInfo(&response, &info);
			TheGameSpyInfo->updatePlayerInfo(info, AsciiString::TheEmptyString);
			m_setupChanged = true;
			break;
		}
		case PeerResponse::PEERRESPONSE_PLAYERJOIN:
		{
			if (response.player.roomType == 1)
			{
				PlayerInfo info;
				FillPlayerInfo(&response, &info);
				TheGameSpyInfo->updatePlayerInfo(info, AsciiString::TheEmptyString);
			}
			else if (response.player.roomType == 2)
			{
				sawImportantMessage = true;
				PlayerInfo info;
				FillPlayerInfo(&response, &info);
				TheGameSpyInfo->updatePlayerInfo(info, AsciiString::TheEmptyString);
				if (info.m_profileID)
				{
					if (!TheGameSpyPSMessageQueue->findPlayerStatsByID(info.m_profileID).id)
					{
						PSRequest request;
						request.player.id = info.m_profileID;
						request.requestType = PSRequest::PSREQUEST_READPLAYERSTATS;
						TheGameSpyPSMessageQueue->addRequest(request);
					}
				}
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				bool kicked = false;
				if (TheGameSpyInfo->amIHost() && room)
				{
					if (TheNAT)
					{
						PeerRequest request;
						request.peerRequestType = PeerRequest::PEERREQUEST_UTMPLAYER;
						request.UTM.isStagingRoom = true;
						request.id = "KICK/";
						request.nick = info.m_name.str();
						request.options = "GameStarted";
						TheGameSpyPeerMessageQueue->addRequest(request);
					}
					else
					{
						for (int i = 0; i < MAX_SLOTS; ++i)
							if (room->getSlot(i)->isOccupied())
								room->getSlot(i);
						TheMapCache->findMap(room->getMap());
						int openSlotIndex = -1;
						for (int i = 0; i < MAX_SLOTS; ++i)
						{
							const GameSlot *slot = room->getConstSlot(i);
							if (slot && slot->isOpen())
							{
								openSlotIndex = i;
								break;
							}
						}
						if (openSlotIndex >= 0)
						{
							GameSlot newSlot;
							UnicodeString name;
							name.translate(info.m_baseName);
							GameSlotConnectInfo connect = {0, 0};
							newSlot.setState(SLOT_PLAYER, name, &connect);
							newSlot.m_ipPort = IPPort(htonl(response.player.IP), 0x1F98);
							room->setSlot(openSlotIndex, newSlot);
							room->resetAccepted();
						}
						else
						{
							PeerRequest request;
							request.peerRequestType = PeerRequest::PEERREQUEST_UTMPLAYER;
							request.UTM.isStagingRoom = true;
							request.id = "KICK/";
							request.nick = info.m_name.str();
							request.options = "GameFull";
							TheGameSpyPeerMessageQueue->addRequest(request);
							kicked = true;
						}
						TheGameSpyInfo->setGameOptions();
						if (!kicked)
							postPeerRequest19();
					}
				}
				else
					postPeerRequest19();
				m_setupChanged = true;
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_PLAYERLEFT:
		{
			sawImportantMessage = true;
			PlayerInfo info;
			FillPlayerInfo(&response, &info);
			TheGameSpyInfo->playerLeftGroupRoom(AsciiString(response.nick.c_str()));
			if (TheGameSpyGame && TheGameSpyGame->m_inProgress)
				break;
			if (!TheNAT)
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (room && TheGameSpyInfo->amIHost())
				{
					int which = room->getSlotNum(AsciiString(info.m_baseName.str()));
					if (which >= 0)
					{
						GameSlotConnectInfo connect = {0, 0};
						room->getSlot(which)->setState(SLOT_OPEN, UnicodeString::TheEmptyString, &connect);
						room->resetAccepted();
					}
				}
				TheGameSpyInfo->setGameOptions();
				m_setupChanged = true;
				if (room && !TheGameSpyInfo->amIHost() && room->getSlotNum(AsciiString(info.m_baseName.str())) == 0)
				{
					room->reset();
					TheGameSpyInfo->leaveStagingRoom();
					m_setup.notifyLeave();
					GSMessageBoxOk(TheGameText->fetch("GUI:HostLeftTitle"), TheGameText->fetch("GUI:HostLeft"), 0);
					returnToLobby();
				}
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_MESSAGE:
			if (m_chatWindow)
				TheGameSpyInfo->addChat(AsciiString(response.nick.c_str()), response.message.profileID,
										UnicodeString(response.text.c_str()), !response.message.isPrivate,
										response.message.isAction, m_chatWindow);
			break;
		case PeerResponse::PEERRESPONSE_SYSTEMTEXT:
			if (m_chatWindow)
				TheGameSpyInfo->addText(UnicodeString(response.text.c_str()), GameSpyColor[GSCOLOR_DEFAULT], m_chatWindow);
			break;
		case PeerResponse::PEERRESPONSE_DISCONNECT:
		{
			sawImportantMessage = true;
			UnicodeString title, body;
			AsciiString key;
			key.format("GUI:GSDisconReason%d", response.discon.reason);
			title = TheGameText->fetch("GUI:GSErrorTitle");
			body = TheGameText->fetchKey(key);
			GameSpyCloseAllOverlays();
			GSMessageBoxOk(title, body, 0);
			TheGameSpyInfo->reset();
			TheShell->pop();
			TearDownGameSpy();
			break;
		}
		case PeerResponse::PEERRESPONSE_ROOMUTM:
		{
			if (m_state == STATE_GAME_STARTING)
				break;
			sawImportantMessage = true;
			if (!strcmp(response.command.c_str(), "SL"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				PlayerInfoMap::iterator it = TheGameSpyInfo->getPlayerInfoMap()->find(AsciiString(response.nick.c_str()));
				AsciiString senderName;
				if (it != TheGameSpyInfo->getPlayerInfoMap()->end())
					senderName = it->second.m_baseName;
				else
					senderName = response.nick.c_str();
				bool isValidSlotList =
					room && room->getSlot(0) && room->getSlot(0)->isPlayer(senderName) && !TheGameSpyInfo->amIHost();
				if (!isValidSlotList)
				{
					if (!room)
					{
					}
					else
					{
						if (!room->getSlot(0))
						{
						}
						else
						{
							if (TheGameSpyInfo->amIHost())
							{
							}
						}
					}
				}
				else
				{
					AsciiString oldMap = room->getMap();
					unsigned oldMapCRC, newMapCRC;
					oldMapCRC = room->m_mapCRC;
					AsciiString options(response.commandOptions.c_str());
					options.trim();
					unsigned ips[8];
					unsigned short ports[8];
					for (int i = 0; i < MAX_SLOTS; ++i)
					{
						if (room->getConstSlot(i))
						{
							ips[i] = room->getConstSlot(i)->m_ipPort.m_ip;
							ports[i] = room->getConstSlot(i)->m_ipPort.m_port;
						}
						else
						{
							ips[i] = 0;
							ports[i] = 0;
						}
					}
					bool optionsOK = ParseAsciiStringToGameInfo(room, AsciiString(options.str()), false);
					// Zero Hour restores the saved addresses after the parse; here the copies are never read.
					int oldLocalSlot = m_localSlot;
					bool wasInGame = oldLocalSlot >= 0;
					m_localSlot = room->m_inGame ? room->getLocalSlotNum() : -1;
					bool isInGame = m_localSlot >= 0;
					if (!optionsOK)
						break;
					if (!isInGame)
					{
						for (int i = 0; i < MAX_SLOTS; ++i)
						{
							GameSpyGameSlot *slot = room->getGameSpySlot(i);
							if (slot && slot->isHuman())
							{
								UnicodeString debug;
								debug.format(L"\t%d: %ls", i, slot->getName().str());
							}
						}
					}

					m_setupChanged = true;
					newMapCRC = room->m_mapCRC;
					if (isInGame)
					{
						m_lastSlotlistTime = timeGetTime();
						if ((oldMapCRC ^ newMapCRC) || !wasInGame)
						{
							UnicodeString hostName = TheGameSpyInfo->getCurrentStagingRoom()->getSlot(0)->getName();
							AsciiString asciiName;
							asciiName.translate(hostName);
							PeerRequest request;
							request.peerRequestType = PeerRequest::PEERREQUEST_UTMPLAYER;
							request.UTM.isStagingRoom = true;
							request.id = "MAP";
							request.nick = asciiName.str();
							request.options = room->getSlot(m_localSlot)->m_hasMap ? "1" : "0";
							TheGameSpyPeerMessageQueue->addRequest(request);
							if (!room->getSlot(m_localSlot)->m_hasMap)
							{
								UnicodeString text, display;
								const MapMetaData *meta = TheMapCache->findMap(room->getMap());
								bool transfer;
								if (meta)
								{
									display.format(L"%ls", meta->m_displayName.str());
									transfer = !meta->m_isOfficial;
								}
								else
								{
									display.format(L"%hs", TheGameState->getMapLeafName(room->getMap()).str());
									transfer = WouldMapTransfer(room);
								}
								if (transfer)
									text.format(TheGameText->fetch("GUI:LocalPlayerNoMapWillTransfer"), display.str());
								else
									text.format(TheGameText->fetch("GUI:LocalPlayerNoMap"), display.str());
								TheGameSpyInfo->addText(text, GameSpyColor[GSCOLOR_DEFAULT], m_chatWindow);
							}
						}
						if (!m_initialAcceptEnable)
							m_initialAcceptEnable = true;
					}
					else if (m_lastSlotlistTime && m_lastSlotlistTime < timeGetTime() - 10000)
					{
						{
							GameSpyStagingRoom *current = TheGameSpyInfo->getCurrentStagingRoom();
							if (current)
								current->reset();
						}
						TheGameSpyInfo->leaveStagingRoom();
						GSMessageBoxOk(TheGameText->fetch("GUI:GSErrorTitle"), TheGameText->fetch("GUI:GSKicked"), 0);
						m_setup.notifyLeave();
						returnToLobby();
					}
				}
			}
			else if (!strcmp(response.command.c_str(), "PN"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				AsciiString senderName;
				PlayerInfoMap::iterator it = TheGameSpyInfo->getPlayerInfoMap()->find(AsciiString(response.nick.c_str()));
				if (it != TheGameSpyInfo->getPlayerInfoMap()->end())
					senderName = it->second.m_baseName;
				else
					senderName = response.nick.c_str();
				bool valid = room && room->getSlot(0) && room->getSlot(0)->isPlayer(senderName) && !TheGameSpyInfo->amIHost();
				if (!valid)
					break;
				{
					int index = -1;
					char equal = ' ';
					std::string name;
					std::istringstream stream(response.commandOptions);
					stream >> index >> equal >> name;
					if (index >= 0 && index < MAX_SLOTS && equal == '=')
					{
						GameSlot *slot = room->getSlot(index);
						if (slot && !name.empty())
						{
							UnicodeString wide(MultiByteToWideCharSingleLine(name.c_str()).c_str());
							slot->setName(wide);
						}
					}
				}
			}
			else if (!strcmp(response.command.c_str(), "HWS"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (room && room->m_inGame && room->getSlot(0) && room->getSlot(0)->isPlayer(AsciiString(response.nick.c_str())))
				{
					GameSlot *local = room->getSlot(room->getLocalSlotNum());
					if (local && !local->m_isAccepted)
						TheGameSpyInfo->addText(TheGameText->fetch("GUI:HostWantsToStart"), GameSpyColor[GSCOLOR_DEFAULT],
												m_chatWindow);
				}
			}
			else if (!strcmp(response.command.c_str(), "DUI"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (room && room->m_inGame && !room->slot10() && room->getSlot(0) &&
					room->getSlot(0)->isPlayer(AsciiString(response.nick.c_str())))
					((Rva00523340Object *)&m_setup)->dispatchOnce();
			}
			else if (!strcmp(response.command.c_str(), "EUI"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (room && room->m_inGame && !room->slot10() && room->getSlot(0) &&
					room->getSlot(0)->isPlayer(AsciiString(response.nick.c_str())))
					((BfmeE976 *)&m_setup)->bfmeGo976E();
			}
			else if (!_strcmpi(response.command.c_str(), "NAT"))
			{
				if (TheNAT)
					TheNAT->processGlobalMessage(-1, response.commandOptions.c_str());
			}
			else if (!_strcmpi(response.command.c_str(), "Pings"))
			{
				GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
				if (room && !TheGameSpyInfo->amIHost())
				{
					AsciiString pings(response.commandOptions.c_str()), token;
					for (int i = 0; i < MAX_SLOTS; ++i)
					{
						GameSpyGameSlot *slot = room->getGameSpySlot(i);
						if (pings.nextToken(&token, ","))
						{
							token.trim();
							slot->setPingString(token);
						}
						else
							slot->setPingString(AsciiString(""));
					}
				}
			}
			break;
		}
		case PeerResponse::PEERRESPONSE_PLAYERUTM:
		{
			sawImportantMessage = true;
			if (!strcmp(response.command.c_str(), "STATS"))
			{
				PSPlayerStats stats =
					GameSpyPSMessageQueueInterface::parsePlayerKVPairs(std::string(response.commandOptions.c_str()));
				if (stats.id && !TheGameSpyPSMessageQueue->findPlayerStatsByID(stats.id).id)
					TheGameSpyPSMessageQueue->trackPlayerStats(stats);
				break;
			}
			GameSpyStagingRoom *room = TheGameSpyInfo->getCurrentStagingRoom();
			if (!room)
				break;
			PlayerInfoMap::iterator it = TheGameSpyInfo->getPlayerInfoMap()->find(AsciiString(response.nick.c_str()));
			AsciiString senderName;
			if (it != TheGameSpyInfo->getPlayerInfoMap()->end())
				senderName = it->second.m_baseName;
			else
				senderName = response.nick.c_str();
			int slotNum = room->getSlotNum(senderName);
			if (slotNum >= 0 && slotNum < MAX_SLOTS && !_strcmpi(response.command.c_str(), "NAT") && TheNAT)
				TheNAT->processGlobalMessage(slotNum, response.commandOptions.c_str());
			if (slotNum <= 0 && !TheGameSpyInfo->amIHost())
			{
				if (!strcmp(response.command.c_str(), "KICK"))
				{
					{
						GameSpyStagingRoom *current = TheGameSpyInfo->getCurrentStagingRoom();
						if (current)
							current->reset();
					}
					TheGameSpyInfo->leaveStagingRoom();
					UnicodeString error = TheGameText->fetch("GUI:GSKicked");
					AsciiString options(response.commandOptions.c_str());
					options.trim();
					if (options.compare("GameStarted") == 0)
						error = TheGameText->fetch("GUI:GSKickedGameStarted");
					else if (options.compare("GameFull") == 0)
						error = TheGameText->fetch("GUI:GSKickedGameFull");
					GSMessageBoxOk(TheGameText->fetch("GUI:GSErrorTitle"), error, 0);
					m_setup.notifyLeave();
					returnToLobby();
				}
			}
			else if (slotNum > 0 && TheGameSpyInfo->amIHost())
			{
				if (!strcmp(response.command.c_str(), "accept"))
				{
					room->getSlot(slotNum)->m_isAccepted = true;
					((Gen_00523380 *)&m_setup)->bfmeSetSlot((unsigned short)slotNum, 1);
					TheGameSpyInfo->setGameOptions();
					m_setupChanged = true;
				}
				else if (!strcmp(response.command.c_str(), "MAP"))
				{
					bool hasMap = atoi(response.commandOptions.c_str()) != 0;
					room->getSlot(slotNum)->setMapAvailability(hasMap);
					if (!hasMap)
					{
						UnicodeString display;
						const MapMetaData *meta = TheMapCache->findMap(room->getMap());
						bool transfer = WouldMapTransfer(room);
						if (meta)
							display.format(L"%ls", const_cast<MapMetaData *>(meta)->bfme_getDisplayName().str());
						else
							display.format(L"%hs", room->getMap().str());
						UnicodeString text;
						if (transfer)
							text.format(TheGameText->fetch("GUI:PlayerNoMapWillTransfer"),
										room->getSlot(slotNum)->getName().str(), display.str());
						else
							text.format(TheGameText->fetch("GUI:PlayerNoMap"), room->getSlot(slotNum)->getName().str(),
										display.str());
						TheGameSpyInfo->addText(text, GameSpyColor[GSCOLOR_DEFAULT], m_chatWindow);
					}
					m_setupChanged = true;
				}
				else if (!strcmp(response.command.c_str(), "REQ"))
				{
					AsciiString options(response.commandOptions.c_str());
					options.trim();
					bool change = false;
					bool shouldUnaccept = false;
					AsciiString key;
					options.nextToken(&key, "=");
					int val = atoi(options.str() + 1);
					unsigned uVal = atoi(options.str() + 1);
					GameSpyGameSlot *slot = room->getGameSpySlot(slotNum);
					if (!slot)
						break;
					if (key.compare("Color") == 0)
					{
						if (val >= -1 && val < TheMultiplayerSettings->getNumColors() && val != slot->m_color &&
							slot->m_playerTemplate != PLAYERTEMPLATE_OBSERVER)
						{
							bool colorAvailable = true;
							if (val != -1)
							{
								for (int i = 0; i < MAX_SLOTS; i++)
								{
									GameSlot *checkSlot = room->getSlot(i);
									if (val == checkSlot->m_color && slot != checkSlot)
									{
										colorAvailable = false;
										break;
									}
								}
							}
							if (colorAvailable)
								slot->m_color = val;
							change = true;
						}
					}
					else if (key.compare("PlayerTemplate") == 0)
					{
						if (val >= PLAYERTEMPLATE_OBSERVER && val < ThePlayerTemplateStore->getPlayerTemplateCount() &&
							val != slot->m_playerTemplate)
						{
							slot->setPlayerTemplate(val);
							if (val == PLAYERTEMPLATE_OBSERVER)
							{
								slot->m_color = -1;
								slot->m_startPos = -1;
								slot->m_teamNumber = -1;
							}
							change = true;
							shouldUnaccept = true;
						}
					}
					else if (key.compare("StartPos") == 0)
					{
						if (val >= -1 && val < MAX_SLOTS && val != slot->m_startPos &&
							slot->m_playerTemplate != PLAYERTEMPLATE_OBSERVER)
						{
							bool startPosAvailable = true;
							if (val != -1)
							{
								for (int i = 0; i < MAX_SLOTS; i++)
								{
									GameSlot *checkSlot = room->getSlot(i);
									if (val == checkSlot->m_startPos && slot != checkSlot)
									{
										startPosAvailable = false;
										break;
									}
								}
							}
							if (startPosAvailable)
								slot->m_startPos = val;
							change = true;
							shouldUnaccept = true;
						}
					}
					else if (key.compare("Team") == 0)
					{
						if (val >= -1 && val < 4 && val != slot->m_teamNumber &&
							slot->m_playerTemplate != PLAYERTEMPLATE_OBSERVER)
						{
							slot->m_teamNumber = val;
							change = true;
							shouldUnaccept = true;
						}
					}
					else if (key.compare("IP") == 0)
					{
						if (uVal != slot->m_ipPort.m_ip)
						{
							slot->setIP(uVal);
							change = true;
							shouldUnaccept = true;
						}
					}
					else if (key.compare("NAT") == 0)
					{
						if (val >= 0 && val <= 128)
						{
							slot->m_natBehavior = val;
							change = true;
						}
					}
					else if (key.compare("Ping") == 0)
					{
						slot->setPingString(AsciiString(options.str() + 1));
						TheGameSpyInfo->setGameOptions();
					}
					else if (key.compare("LadderRank_1v1") == 0)
					{
						slot->m_ladderRank1v1 = atoi(options.str());
						TheGameSpyInfo->setGameOptions();
					}
					else if (key.compare("LadderRank_2v2") == 0)
					{
						slot->m_ladderRank2v2 = atoi(options.str());
						TheGameSpyInfo->setGameOptions();
					}
					if (change)
					{
						if (shouldUnaccept)
							room->resetAccepted();
						TheGameSpyInfo->setGameOptions();
						m_setupChanged = true;
					}
				}
			}
			break;
		}
		}
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?rva005409A0@OnlineCustomMatchCalls00541480@@QAEXXZ=?j_00027327@@YAXXZ")
