// ?roomMessageCallback@@YAXPAXW4RoomType@@PBD2W4MessageType@@0@Z
// exact probe score=1.0 date=2026-09-12
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy /Iinputs/reference/shims/stringinline /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// The PeerCallbacks.roomMessage slot is filled at Thread_Function RVA
// 0x0064FC48 with 0x00649ED0.  The complete retail body runs through
// 0x0064A208 (825 bytes); 0x00649FC0 is an interior address from an old
// structural row, not a function entry.
//
// RoomType keeps the authentic Peer.h values TitleRoom=0, GroupRoom=1 and
// StagingRoom=2.  The BFME response object below is local because its retail
// layout is 0x330 bytes, while the public callback layouts are narrower.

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

#include "strtok_r.h"

typedef void *PEER;
#include "../../../../Include/Common/ScalarTypes.h"



enum RoomType
{
	TitleRoom,
	GroupRoom,
	StagingRoom
};

// GameSpy's peer callback ABI includes NoticeMessage even though the common
// room-message path only uses NormalMessage and ActionMessage.
#include "../../../../Include/Common/Enums/MessageType.h"






#include "../../../../Include/Common/Enums/QMStatus.h"


















class PeerResponse
{
public:
	enum ResponseType
	{
		PEERRESPONSE_LOGIN,
		PEERRESPONSE_DISCONNECT,
		PEERRESPONSE_MESSAGE = 2,
		PEERRESPONSE_GROUPROOM,
		PEERRESPONSE_STAGINGROOM,
		PEERRESPONSE_STAGINGROOMLISTCOMPLETE,
		PEERRESPONSE_STAGINGROOMPLAYERINFO,
		PEERRESPONSE_JOINGROUPROOM,
		PEERRESPONSE_CREATESTAGINGROOM,
		PEERRESPONSE_JOINSTAGINGROOM,
		PEERRESPONSE_PLAYERJOIN,
		PEERRESPONSE_PLAYERLEFT,
		PEERRESPONSE_PLAYERCHANGEDNICK,
		PEERRESPONSE_PLAYERINFO,
		PEERRESPONSE_PLAYERCHANGEDFLAGS,
		PEERRESPONSE_ROOMUTM,
		PEERRESPONSE_PLAYERUTM,
		PEERRESPONSE_QUICKMATCHSTATUS = 17,
		PEERRESPONSE_GAMESTART,
		PEERRESPONSE_FAILEDTOHOST,
		PEERRESPONSE_MAX = 20
	} peerResponseType;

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
	std::string stagingRoomPlayerNames[8];
	std::string command;
	std::string commandOptions;

	union
	{
		struct
		{
			Bool isPrivate;
			Bool isAction;
			Int profileID;
		} message;

		struct
		{
			Int status;
			Int poolSize;
		} qmStatus;

		int words[143];
	};
};

typedef char PeerResponseSizeCheck[sizeof(PeerResponse) == 0x330 ? 1 : -1];

class PeerRequest;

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
extern std::wstring MultiByteToWideCharSingleLine(const char *);
extern "C" int peerGetPlayerInfoNoWaitA(PEER, const char *, UnsignedInt *, Int *);
// BFME's import is the decorated parser at 0x00F59384; CRT atoi has a
// different relocation and does not reproduce retail here.

extern "C" int strcmp(const char *, const char *);

// These offsets are independently present in the retail body: QM status is
// read at PeerThread+0x228 and ladder at PeerThread+0x320.
class PeerThreadClass
{
	char m_beforeQMStatus[0x228];
	QMStatus m_qmStatus;
	char m_betweenQMStatusAndLadder[0xf4];
	Int m_qmLadder;

public:
	QMStatus getQMStatus(void) { return m_qmStatus; }
	Int getQMLadder(void) { return m_qmLadder; }
};

// This is the static PeerThread.cpp variable at retail VA 0x012F750C.
extern Int g_012F750C;
#define MATCHBOT_PROFILE_ID g_012F750C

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
void roomMessageCallback(PEER peer, RoomType roomType, const char *nick,
	const char *message, MessageType messageType, void *param)
{
	PeerThreadClass *t = (PeerThreadClass *)param;
	RespThunkedPeerResponse storage;
	PeerResponse &resp = *reinterpret_cast<PeerResponse *>(storage.raw);
	if (messageType == NoticeMessage)
	{
		resp.peerResponseType = PeerResponse::PEERRESPONSE_MAX;
		resp.text = MultiByteToWideCharSingleLine(message);
		TheGameSpyPeerMessageQueue->addResponse(resp);
	}
	else
	{
		resp.peerResponseType = PeerResponse::PEERRESPONSE_MESSAGE;
		assignStdString(resp.nick, nick);
		resp.text = MultiByteToWideCharSingleLine(message);
		resp.message.isPrivate = false;
		resp.message.isAction = (messageType == ActionMessage);
		TheGameSpyPeerMessageQueue->addResponse(resp);

		UnsignedInt IP;
		peerGetPlayerInfoNoWaitA(peer, nick, &IP, &resp.message.profileID);
		if (t && (t->getQMStatus() != QM_IDLE && t->getQMStatus() != QM_STOPPED))
		{
			if (resp.message.profileID == MATCHBOT_PROFILE_ID)
			{
				char *lastStr = NULL;
				char *cmd = strtok_r((char *)message, " ", &lastStr);
				if (cmd && strcmp(cmd, "MBOT:POOLSIZE") == 0)
				{
					Int poolSize = 0;
					while (1)
					{
						char *poolStr = strtok_r(NULL, " ", &lastStr);
						char *sizeStr = strtok_r(NULL, " ", &lastStr);
						if (poolStr && sizeStr)
						{
							Int pool = atoi(poolStr);
							Int size = atoi(sizeStr);
							if (pool == t->getQMLadder())
							{
								poolSize = size;
								break;
							}
						}
						else
						{
							break;
						}
					}

					RespThunkedPeerResponse storage;
					PeerResponse &resp = *reinterpret_cast<PeerResponse *>(storage.raw);
					resp.peerResponseType = PeerResponse::PEERRESPONSE_QUICKMATCHSTATUS;
					resp.qmStatus.status = QM_POOLSIZE;
					resp.qmStatus.poolSize = poolSize;
					TheGameSpyPeerMessageQueue->addResponse(resp);
				}
			}
		}
	}
}
#pragma optimize("y", off)
