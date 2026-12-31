// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC  /Iinputs/reference/shims/gamewindow /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// BFMENetworkBackend::Thread_Function, retail 0x0065CA50 (3,292 bytes): the
// persistent-storage thread's request loop. Derived from EA's
// PSThreadClass::Thread_Function (PersistentStorageThread.cpp, GPL-3.0-or-later)
// and the finished Open-BFME-2 body; layouts, offsets and callees are BFME 1's.
// BFME polls the owner's exit mutex (+0x68) instead of a running flag and adds
// requests 5 to 7 (stats game open, snapshot, close), 10 and 11 (ladder ranks)
// and the pending ladder HTTP requests (+0x5C).
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#define ASCIISTRING_H
#include "ascii_string.h"
#include <functional>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include "PreRTS.h"
#include "Common/UserPreferences.h"
#include <map>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// GameSpy 2004 gpersist.h callback type; the vendor networking header requires
// Platform SDK socket types absent from the engine sweep shim.
typedef enum { pd_private_ro, pd_private_rw, pd_public_ro, pd_public_rw } persisttype_t;
typedef std::map<int,unsigned int> PerGeneralMap;
class PSPlayerStats
{
public:
 PSPlayerStats();PSPlayerStats(const PSPlayerStats&);~PSPlayerStats();PSPlayerStats&operator=(const PSPlayerStats&);
	Int id;                             // +0x000
	PerGeneralMap wins;                 // +0x004
	PerGeneralMap losses;               // +0x010
	PerGeneralMap currentWinStreaks;    // +0x01c
	PerGeneralMap currentLossStreaks;   // +0x028
	PerGeneralMap worstLossStreaks;     // +0x034
	PerGeneralMap bestWinStreaks;       // +0x040
	PerGeneralMap games;                // +0x04c
	PerGeneralMap duration;             // +0x058
	PerGeneralMap unitsKilled;          // +0x064
	PerGeneralMap unitsLost;            // +0x070
	PerGeneralMap unitsBuilt;           // +0x07c
	PerGeneralMap buildingsKilled;      // +0x088
	PerGeneralMap buildingsLost;        // +0x094
	PerGeneralMap buildingsBuilt;       // +0x0a0
	PerGeneralMap earnings;             // +0x0ac
	PerGeneralMap discons;              // +0x0b8
	PerGeneralMap desyncs;              // +0x0c4
	PerGeneralMap surrenders;           // +0x0d0
	PerGeneralMap gamesOf2p;            // +0x0dc
	PerGeneralMap gamesOf3p;            // +0x0e8
	PerGeneralMap gamesOf4p;            // +0x0f4
	PerGeneralMap gamesOf5p;            // +0x100
	PerGeneralMap gamesOf6p;            // +0x10c
	PerGeneralMap gamesOf7p;            // +0x118
	PerGeneralMap gamesOf8p;            // +0x124
	PerGeneralMap customGames;          // +0x130
	PerGeneralMap QMGames;              // +0x13c
	Int locale;                         // +0x148
	std::string dateCreated;            // +0x14c
	Int gamesAsRandom;                  // +0x158
	std::string options;                // +0x15c
	std::string systemSpec;             // +0x168
	Real lastFPS;                       // +0x174
	Int lastSide;                       // +0x178
	Int gamesInRowWithLastSide;         // +0x17c
	Int challengeMedals;                // +0x180
	Int battleHonors;                   // +0x184
	Int winsInARow;                     // +0x188
	Int maxWinsInARow;                  // +0x18c
	Int lossesInARow;                   // +0x190
	Int maxLossesInARow;                // +0x194
	Int gamesOn1_1_Ladder;              // +0x198
	Int gamesOn2_2_Ladder;              // +0x19c
	Int disconsInARow;                  // +0x1a0
	Int maxDisconsInARow;               // +0x1a4
	Int desyncsInARow;                  // +0x1a8
	Int maxDesyncsInARow;               // +0x1ac
	Int best1v1LadderRank;              // +0x1b0
	Int best2v2LadderRank;              // +0x1b4
	std::string lastLadderPlayed;       // +0x1b8
};


class PSRequest {public:
 PSRequest();~PSRequest();
 enum RequestType {PSREQUEST_READPLAYERSTATS,PSREQUEST_UPDATEPLAYERSTATS,PSREQUEST_UPDATEPLAYERLOCALE,PSREQUEST_READCDKEYSTATS};
 RequestType requestType;PSPlayerStats player;std::string cdkey,nick,password,email;bool addDiscon,addDesync;int lastHouse,rva200;std::string results;
};
typedef char RequestExtent[sizeof(PSRequest)==0x210?1:-1];


// GameSpy 2004 gstats/gpersist entry points; the vendor header needs Platform SDK
// socket types absent from the engine sweep shim.
typedef void *statsgame_t;
typedef void (*PersAuthCallbackFn)(int localid, int profileid, int authenticated, char *errmsg, void *instance);
typedef void (*PersDataCallbackFn)(int localid, int profileid, persisttype_t type, int index, int success, time_t modified, char *data, int len, void *instance);
typedef void (*PersDataSaveCallbackFn)(int localid, int profileid, persisttype_t type, int index, int success, time_t modified, void *instance);
extern "C" int IsStatsConnected();
extern "C" int InitStatsConnection(int gameport);
extern "C" void CloseStatsConnection();
extern "C" int PersistThink();
extern "C" statsgame_t NewGame(int usebuckets);
extern "C" void FreeGame(statsgame_t game);
extern "C" int SendGameSnapShotA(statsgame_t game, const char *snapshot, int final);
extern "C" void GetPersistDataValuesA(int localid, int profileid, persisttype_t type, int index, char *keys, PersDataCallbackFn callback, void *instance);
extern "C" void SetPersistDataValuesA(int localid, int profileid, persisttype_t type, int index, char *keyvalues, PersDataSaveCallbackFn callback, void *instance);
extern "C" char *GetChallenge(statsgame_t game);
extern "C" char *GenerateAuthA(char *challenge, char *password, char response[33]);
extern "C" void PreAuthenticatePlayerCDA(int localid, const char *nick, const char *keyhash, const char *challengeresponse, PersAuthCallbackFn callback, void *instance);
extern "C" void ghttpRequestThink(int request);
extern "C" char *goastrdup(const char *src);

class MutexClass
{
	void *handle;
	unsigned locked;
public:
	class LockClass
	{
		MutexClass &mutex;
		bool failed;
	public:
		LockClass(MutexClass &m, int time);
		~LockClass();
		bool Failed() { return failed; }
	};
};

class GameSpyPSMessageQueueInterface
{
public:
	virtual ~GameSpyPSMessageQueueInterface();
	virtual void startThread();
	virtual void endThread();
	virtual bool isThreadRunning();
	virtual void addRequest(const PSRequest &req);
	virtual bool getRequest(PSRequest &req);
	virtual void addResponse(const class PSResponse &resp);
	virtual bool getResponse(class PSResponse &resp);
	virtual void trackPlayerStats(PSPlayerStats stats);
	static std::string formatPlayerKVPairs(PSPlayerStats stats);
};
class GameSpyPSMessageQueue : public GameSpyPSMessageQueueInterface
{
public:
	Int getLocalPlayerID() { return m_localPlayerID; }
	void setLocalPlayerID(Int id) { m_localPlayerID = id; }
	void setEmail(std::string email);
	void setNick(std::string nick);
	void setPassword(std::string password);
private:
	char m_queues[0x64];
	Int m_localPlayerID;
};
extern GameSpyPSMessageQueueInterface *TheGameSpyPSMessageQueue;
#define MESSAGE_QUEUE ((GameSpyPSMessageQueue *)TheGameSpyPSMessageQueue)

class GameSpyStagingRoom
{
public:
	char m_before464[0x464];
	statsgame_t m_statsGame;
	statsgame_t getStatsGame() { return m_statsGame; }
};
extern GameSpyStagingRoom *TheGameSpyGame;

struct CDAuthInfo
{
	Bool success;
	Bool done;
	Int id;
};
void preAuthCDCallback(int localid, int profileid, int authenticated, char *errmsg, void *instance);
void getPersistentDataCallback(int localid, int profileid, persisttype_t type, int index, int success, time_t modified, char *data, int len, void *instance);
// EA setPersistentDataLocaleCallback; its body is matched under the address name.
struct Rva00651800Counter;
void Rva00651800(int localid, int profileid, int type, int index, int success, int modified, Rva00651800Counter *instance);
void setPersistentDataCallback(int localid, int profileid, persisttype_t type, int index, int success, time_t modified, void *instance);
// Matched in PSPlayerStats_Destructor.cpp against the vendor enum tag.
enum persisttype_e;
void getPreorderCallback(int localid, int profileid, persisttype_e type, int index, int success, int modified, char *data, int len, void *instance);

// Vtable 0x0111988C: slot 1 Execute 0x009DB650, slot 2 Thread_Function 0x0065CA50.
class ThreadClass
{
public:
	virtual ~ThreadClass();
	virtual void Execute();
protected:
	virtual void Thread_Function() = 0;
	char m_threadBase[0x4C];
};

class PSThreadClass : public ThreadClass
{
	friend class BFMENetworkBackend;
private:
	Bool tryConnect()
	{
		if (IsStatsConnected())
			return true;
		Int result = InitStatsConnection(0);
		if (result != 0)
			return false;
		return true;
	}
	Bool tryLogin(Int id, std::string nick, std::string password, std::string email);
public:
	void incrOpCount() { ++m_opCount; }
	void decrOpCount() { --m_opCount; }
protected:
	Bool m_loginOK;
	Bool m_doneTryingToLogin;
	Int m_opCount;
	Bool m_sawLocalData;
	std::map<Int, void *> m_requests;
	MutexClass *m_owner;
};

// Matched in BfmeConv2086.cpp: starts the overall-stats HTTP request.
class BfmeHostXK
{
public:
	void bfmeStartXK();
};

class BFMENetworkBackend : public PSThreadClass
{
public:
	virtual void Thread_Function();
	void _bfme_requestLadderRank(int profileID);
	void requestLadderPlayerCount(int ladder);
};

template <class T> inline const T &storageMin(const T &a, const T &b) { return a < b ? a : b; }

void BFMENetworkBackend::Thread_Function()
{
	try
	{
		PSRequest req;
		for (;;)
		{
			MutexClass::LockClass lock(*m_owner, 1);
			Bool gotRequest = TheGameSpyPSMessageQueue->getRequest(req);
			if (!lock.Failed() && !gotRequest)
				break;
			if (gotRequest)
			{
				switch (req.requestType)
				{
				case 5:
					if (tryConnect() && TheGameSpyGame)
					{
						incrOpCount();
						TheGameSpyGame->m_statsGame = NewGame(0);
					}
					break;
				case 6:
					if (!IsStatsConnected())
					{
						if (TheGameSpyGame && TheGameSpyGame->m_statsGame)
						{
							FreeGame(TheGameSpyGame->getStatsGame());
							TheGameSpyGame->m_statsGame = 0;
						}
					}
					else if (TheGameSpyGame)
					{
						int remaining = req.results.size();
						int sent = 0;
						while (remaining > 0)
						{
							sent += storageMin(remaining, 511);
							remaining -= storageMin(remaining, 511);
						}
						SendGameSnapShotA(0, req.results.c_str(), 1);
						if (TheGameSpyGame->m_statsGame)
						{
							FreeGame(TheGameSpyGame->getStatsGame());
							TheGameSpyGame->m_statsGame = 0;
						}
						decrOpCount();
					}
					break;
				case 7:
					if (!IsStatsConnected())
					{
						if (TheGameSpyGame && TheGameSpyGame->m_statsGame)
						{
							FreeGame(TheGameSpyGame->getStatsGame());
							TheGameSpyGame->m_statsGame = 0;
						}
					}
					else if (TheGameSpyGame)
					{
						if (TheGameSpyGame->m_statsGame)
						{
							SendGameSnapShotA(0, "", 1);
							FreeGame(TheGameSpyGame->getStatsGame());
							TheGameSpyGame->m_statsGame = 0;
						}
						decrOpCount();
					}
					break;
				case 0:
					if (!MESSAGE_QUEUE->getLocalPlayerID())
					{
						MESSAGE_QUEUE->setLocalPlayerID(req.player.id); // first request is for ourselves
						MESSAGE_QUEUE->setEmail(req.email);
						MESSAGE_QUEUE->setNick(req.nick);
						MESSAGE_QUEUE->setPassword(req.password);
					}
					if (tryConnect())
					{
						incrOpCount();
						GetPersistDataValuesA(0, req.player.id, pd_public_rw, 0, "", getPersistentDataCallback, this);
					}
					_bfme_requestLadderRank(req.player.id);
					if (MESSAGE_QUEUE->getLocalPlayerID() == req.player.id)
					{
						requestLadderPlayerCount(1);
						requestLadderPlayerCount(2);
					}
					break;
				case 2:
					if (tryConnect() && tryLogin(req.player.id, req.nick, req.password, req.email))
					{
						char kvbuf[256];
						sprintf(kvbuf, "\\locale\\%d", req.player.locale);
						incrOpCount();
						SetPersistDataValuesA(0, req.player.id, pd_public_rw, 0, kvbuf, (PersDataSaveCallbackFn)Rva00651800, this);
					}
					break;
				case 1:
					{
						/*
						** NOTE THAT THIS IS HIGHLY DEPENDENT ON INI ORDERING FOR THE PLAYERTEMPLATES!!!
						*/
						UserPreferences pref;
						AsciiString userPrefFilename;
						userPrefFilename.format("LoTRB4MEOnline\\MiscPref%d.ini", MESSAGE_QUEUE->getLocalPlayerID());
						pref.load(userPrefFilename);
						Int addedInDesyncs2 = pref.getInt("0", 0);
						if (addedInDesyncs2 < 0)
							addedInDesyncs2 = 10;
						Int addedInDesyncs3 = pref.getInt("1", 0);
						if (addedInDesyncs3 < 0)
							addedInDesyncs3 = 10;
						Int addedInDesyncs4 = pref.getInt("2", 0);
						if (addedInDesyncs4 < 0)
							addedInDesyncs4 = 10;
						Int addedInDiscons2 = pref.getInt("3", 0);
						if (addedInDiscons2 < 0)
							addedInDiscons2 = 10;
						Int addedInDiscons3 = pref.getInt("4", 0);
						if (addedInDiscons3 < 0)
							addedInDiscons3 = 10;
						Int addedInDiscons4 = pref.getInt("5", 0);
						if (addedInDiscons4 < 0)
							addedInDiscons4 = 10;

						if (req.addDesync || req.addDiscon)
						{
							AsciiString val;
							if (req.lastHouse == 2)
							{
								val.format("%d", addedInDesyncs2 + req.addDesync);
								pref["0"] = val;
								val.format("%d", addedInDiscons2 + req.addDiscon);
								pref["3"] = val;
							}
							else if (req.lastHouse == 3)
							{
								val.format("%d", addedInDesyncs3 + req.addDesync);
								pref["1"] = val;
								val.format("%d", addedInDiscons3 + req.addDiscon);
								pref["4"] = val;
							}
							else
							{
								val.format("%d", addedInDesyncs4 + req.addDesync);
								pref["2"] = val;
								val.format("%d", addedInDiscons4 + req.addDiscon);
								pref["5"] = val;
							}
							pref.write();
							if (req.password.size() == 0)
								return;
						}
						if (!req.player.id)
							return;
						req.player.desyncs[2] += addedInDesyncs2;
						req.player.games[2] += addedInDesyncs2;
						req.player.discons[2] += addedInDiscons2;
						req.player.games[2] += addedInDiscons2;
						req.player.desyncs[3] += addedInDesyncs3;
						req.player.games[3] += addedInDesyncs3;
						req.player.discons[3] += addedInDiscons3;
						req.player.games[3] += addedInDiscons3;
						req.player.desyncs[4] += addedInDesyncs4;
						req.player.games[4] += addedInDesyncs4;
						req.player.discons[4] += addedInDiscons4;
						req.player.games[4] += addedInDiscons4;
						if (tryConnect() && tryLogin(req.player.id, req.nick, req.password, req.email))
						{
							if (TheGameSpyPSMessageQueue)
								TheGameSpyPSMessageQueue->trackPlayerStats(req.player);

							char *munkeeHack = goastrdup(GameSpyPSMessageQueueInterface::formatPlayerKVPairs(req.player).c_str()); // GS takes a char* for some reason
							incrOpCount();
							SetPersistDataValuesA(0, req.player.id, pd_public_rw, 0, munkeeHack, setPersistentDataCallback, this);
							free(munkeeHack);
						}
					}
					break;
				case 11:
					if (tryConnect() && tryLogin(req.player.id, req.nick, req.password, req.email))
					{
						incrOpCount();
						char kvbuf[128];
						if (req.player.best1v1LadderRank > 0)
							sprintf(kvbuf, "\\best1v1LadderRank\\%d", req.player.best1v1LadderRank);
						if (req.player.best2v2LadderRank > 0)
							sprintf(kvbuf + strlen(kvbuf), "\\best2v2LadderRank\\%d", req.player.best2v2LadderRank);
						SetPersistDataValuesA(0, req.player.id, pd_public_rw, 0, kvbuf, setPersistentDataCallback, this);
					}
					break;
				case 3:
					if (tryConnect())
					{
						incrOpCount();
						CDAuthInfo cdAuthInfo;
						cdAuthInfo.done = FALSE;
						cdAuthInfo.success = FALSE;
						cdAuthInfo.id = 0;
						char cdkeyHash[33] = "";
						char validationToken[33] = "";
						char *munkeeHack = goastrdup(req.cdkey.c_str()); // GenerateAuth takes a char*, not a const char* :P

						GenerateAuthA(GetChallenge(0), munkeeHack, validationToken); // validation token
						GenerateAuthA("", munkeeHack, cdkeyHash); // cdkey hash

						free(munkeeHack);

						PreAuthenticatePlayerCDA(0, "preorder", cdkeyHash, validationToken, preAuthCDCallback, &cdAuthInfo);

						for (;;)
						{
							MutexClass::LockClass running(*m_owner, 1);
							if (!running.Failed() || !IsStatsConnected() || cdAuthInfo.done)
								break;
							PersistThink();
						}
						if (cdAuthInfo.done && cdAuthInfo.success)
							GetPersistDataValuesA(0, cdAuthInfo.id, pd_public_ro, 0, "\\preorder", (PersDataCallbackFn)getPreorderCallback, this);
						else
							decrOpCount();
					}
					break;
				case 10:
					((BfmeHostXK *)this)->bfmeStartXK();
					break;
				}
			}

			// update the network
			if (IsStatsConnected())
			{
				PersistThink();
				if (m_opCount <= 0)
				{
					CloseStatsConnection();
					m_opCount = 0;
				}
			}

			for (std::map<Int, void *>::iterator it = m_requests.begin(); it != m_requests.end();)
			{
				std::map<Int, void *>::iterator next = it;
				++next;
				ghttpRequestThink(it->first);
				it = next;
			}
		}

		if (IsStatsConnected())
			CloseStatsConnection();
	}
	catch (...)
	{
	}
}
