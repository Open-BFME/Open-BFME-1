// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy /Iinputs/reference/shims/stringinline
// stlport
//
// TU-local reconstruction of the BFME PeerThread player-left callback.  The
// callback is installed in PeerThreadClass::Thread_Function at retail
// 0x0064FC70, where the PeerCallbacks.playerLeft slot receives 0x0064AF80.
// Keep the BFME response/request views local: their layouts differ from the
// Zero Hour reference header. RoomType remains Title=0 Group=1 Staging=2.

#include <string>
#include <vector>
#include <string.h>
#pragma intrinsic(strlen)

extern "C" void __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z")();

static __forceinline void assignStdString(std::string &dst, const char *src)
{
	typedef std::string &(std::string::*AssignFn)(const char *, const char *);
	union { void (*fn)(); AssignFn call; } u = { __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z") };
	(dst.*u.call)(src, src + strlen(src));
}

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


typedef void *PEER;
#include "../../../../Include/Common/ScalarTypes.h"



static const Int MAX_SLOTS = 8;

enum RoomType
{
	TitleRoom,
	GroupRoom,
	StagingRoom
};

#include "../../../../Include/Common/Enums/QMStatus.h"


















// This is the BFME request layout used by the matched queue copy body.  The
// callback only writes peerRequestType, but its ctor/dtor still cover the full
// 0x194-byte object before addRequest copies it into the queue.
class PeerRequest
{
public:
	enum
	{
		PEERREQUEST_LOGIN,
		PEERREQUEST_LOGOUT,
		PEERREQUEST_MESSAGEPLAYER,
		PEERREQUEST_MESSAGEROOM,
		PEERREQUEST_JOINGROUPROOM,
		PEERREQUEST_LEAVEGROUPROOM,
		PEERREQUEST_STARTGAMELIST,
		PEERREQUEST_STOPGAMELIST,
		PEERREQUEST_CREATESTAGINGROOM,
		PEERREQUEST_SETGAMEOPTIONS,
		PEERREQUEST_JOINSTAGINGROOM,
		PEERREQUEST_LEAVESTAGINGROOM,
		PEERREQUEST_BFMEUNKNOWN,
		PEERREQUEST_UTMPLAYER,
		PEERREQUEST_UTMROOM,
		PEERREQUEST_STARTGAME,
		PEERREQUEST_STARTQUICKMATCH,
		PEERREQUEST_WIDENQUICKMATCHSEARCH,
		PEERREQUEST_STOPQUICKMATCH,
		PEERREQUEST_PUSHSTATS,
		PEERREQUEST_GETEXTENDEDSTAGINGROOMINFO,
		PEERREQUEST_MAX
	} peerRequestType;

	std::string nick;
	std::wstring text;
	std::string password;
	std::string email;
	std::string id;
	std::string options;
	std::string ladderIP;
	std::string hostPingStr;
	std::string gameOptsMapName;
	std::string gameOptsPlayerNames[MAX_SLOTS];
	std::vector<bool> qmMaps;

	union
	{
		struct { Int value; } payload0;
		struct { Int value; } payload1;
		struct { Int value; } payload2;
		struct { Bool value; } payload3;
		struct { Bool value; } payload4;
		struct { Int value; } payload5;
		struct { Int words[8]; } payload32;
		struct { Int words[44]; } payload176;
		struct { Bool value; } payload9;
		struct { Int words[23]; } payload92;
		struct { Int words[7]; } payload28;
		struct { Int words[2]; } payload8;
	};
};

typedef char PeerRequestSizeCheck[sizeof(PeerRequest) == 0x194 ? 1 : -1];

class PeerResponse
{
public:
	int peerResponseType;

	std::string groupRoomName;
	std::string nick;
	std::string oldNick;
	std::wstring text;
	std::string locale;
	std::string stagingServerGameOptions;
	std::wstring stagingServerName;
	std::string stagingServerPingString;
	std::string stagingServerLadderIP;
	std::string stagingRoomMapName;
	std::string stagingRoomPlayerNames[MAX_SLOTS];
	std::string command;
	std::string commandOptions;

	union
	{
		struct
		{
			Int profileID;
			Int wins;
			Int losses;
			RoomType roomType;
			Int flags;
			UnsignedInt IP;
			Int rankPoints;
			Int side;
			Int preorder;
			char unknown[0x20c];
			Int rank1v1;
			Int rank2v2;
			Int lastLadder;
		} player;
		struct
		{
			Int status;
		} qmStatus;
		int words[143];
	};
};

typedef char PeerResponseSizeCheck[sizeof(PeerResponse) == 0x330 ? 1 : -1];

class GameSpyPeerMessageQueueInterface
{
public:
	virtual ~GameSpyPeerMessageQueueInterface() {}
	virtual void startThread(void) = 0;
	virtual void endThread(void) = 0;
	virtual bool isThreadRunning(void) = 0;
	virtual bool isConnected(void) = 0;
	virtual bool isConnecting(void) = 0;
	virtual void addRequest(const PeerRequest &) = 0;
	virtual bool getRequest(PeerRequest &) = 0;
	virtual void addResponse(const PeerResponse &) = 0;
};

extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;

// The retail callback reads this field at +0x228.  No broader class identity
// is claimed here; the named callback's ownership comes from its registration.
class PeerThreadClass
{
private:
	char m_prefix[0x228];
	QMStatus m_qmStatus;

public:
	QMStatus getQMStatus(void) { return m_qmStatus; }
	Int lookupStatForPlayer(RoomType, const char *, const char *);
};

// Existing matched body at RVA 0x00647920 copies the std::string at +0x3CC.
// Calling its proven address-derived utility preserves the retail by-value
// string ABI without inventing a semantic PeerThread method identity.
class Rva00647920Host
{
public:
	std::string copyStringAt3CC(void);
};

extern "C" int peerGetPlayerInfoNoWaitA(PEER, const char *, UnsignedInt *, Int *);
extern "C" int peerGetPlayerFlagsA(PEER, const char *, RoomType, Int *);

#define BFME_RANK1V1_KEY ("b_rank1v1")
#define BFME_RANK2V2_KEY ("b_rank2v2")
#define BFME_LAST_LADDER_KEY ("b_lastLadder")

__declspec(noinline) static void getPlayerInfo(PeerThreadClass *thread,
	PEER peer, const char *nick, Int &id, UnsignedInt &ip, std::string &locale,
	Int &wins, Int &losses, Int &rankPoints, Int &side, Int &preorder,
	RoomType roomType, Int &flags, Int &rank1v1, Int &rank2v2,
	Int &lastLadder)
{
	if (!thread || !nick)
		return;
	peerGetPlayerInfoNoWaitA(peer, nick, &ip, &id);
	Int localeIndex = thread->lookupStatForPlayer(roomType, nick, "b_locale");
	AsciiString tmp;
	tmp.format("%d", localeIndex);
	assignStdString(locale, tmp.str());
	wins = thread->lookupStatForPlayer(roomType, nick, "b_wins");
	losses = thread->lookupStatForPlayer(roomType, nick, "b_losses");
	rankPoints = thread->lookupStatForPlayer(roomType, nick, "b_points");
	side = thread->lookupStatForPlayer(roomType, nick, "b_side");
	preorder = thread->lookupStatForPlayer(roomType, nick, "b_pre");
	flags = 0;
	rank1v1 = thread->lookupStatForPlayer(roomType, nick, BFME_RANK1V1_KEY);
	rank2v2 = thread->lookupStatForPlayer(roomType, nick, BFME_RANK2V2_KEY);
	lastLadder = thread->lookupStatForPlayer(roomType, nick, BFME_LAST_LADDER_KEY);
	peerGetPlayerFlagsA(peer, nick, roomType, &flags);
}

extern void j_00042069();
extern void j_00044733();

class RespThunkRoute {};

class RespThunkedPeerResponse
{
public:
	inline RespThunkedPeerResponse()
	{
		typedef void (RespThunkRoute::*Route)();
		union { void (*fn)(); Route call; } u = { j_00042069 };
		(reinterpret_cast<RespThunkRoute *>(this)->*u.call)();
	}
	inline ~RespThunkedPeerResponse()
	{
		typedef void (RespThunkRoute::*Route)();
		union { void (*fn)(); Route call; } u = { j_00044733 };
		(reinterpret_cast<RespThunkRoute *>(this)->*u.call)();
	}
	char raw[sizeof(PeerResponse)];
};

#pragma optimize("y", on)
void playerLeftCallback(PEER peer, RoomType roomType, const char *nick,
	const char *reason, void *param)
{
	RespThunkedPeerResponse storage;
	PeerResponse &resp = *reinterpret_cast<PeerResponse *>(storage.raw);
	resp.peerResponseType = 11;
	assignStdString(resp.nick, nick);
	resp.player.roomType = roomType;
	resp.player.profileID = 0;

	PeerThreadClass *t = (PeerThreadClass *)param;
	if (!t)
		return;

	getPlayerInfo(t, peer, nick, resp.player.profileID, resp.player.IP,
		resp.locale, resp.player.wins, resp.player.losses,
		resp.player.rankPoints, resp.player.side, resp.player.preorder,
		roomType, resp.player.flags, resp.player.rank1v1,
		resp.player.rank2v2, resp.player.lastLadder);
	TheGameSpyPeerMessageQueue->addResponse(resp);

	if (t->getQMStatus() != QM_IDLE && t->getQMStatus() != QM_STOPPED)
	{
		if (!_strcmpi(((Rva00647920Host *)t)->copyStringAt3CC().c_str(), nick))
		{
			RespThunkedPeerResponse storage;
			PeerResponse &resp = *reinterpret_cast<PeerResponse *>(storage.raw);
			resp.peerResponseType = 17;
			resp.qmStatus.status = QM_COULDNOTFINDBOT;
			TheGameSpyPeerMessageQueue->addResponse(resp);

			PeerRequest req;
			req.peerRequestType = PeerRequest::PEERREQUEST_STOPQUICKMATCH;
			TheGameSpyPeerMessageQueue->addRequest(req);
		}
	}
}
#pragma optimize("y", off)
