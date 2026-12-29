// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy
// stlport

#include <string>
#include <string.h>
#pragma intrinsic(strlen)

extern "C" void __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z")();

static __forceinline void assignStdString(std::string &dst, const char *src)
{
	typedef std::string &(std::string::*AssignFn)(const char *, const char *);
	union { void (*fn)(); AssignFn call; } u = { __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z") };
	(dst.*u.call)(src, src + strlen(src));
}

typedef void *PEER;
#include "../../../../Include/Common/ScalarTypes/Source/PEERBool.h"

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
	std::string stagingRoomPlayerNames[8];
	std::string command;
	std::string commandOptions;

	union
	{
		struct
		{
			int profileID;
			int wins;
			int losses;
			int roomType;
			int flags;
			unsigned int IP;
			int rankPoints;
			int side;
			int preorder;
			char unknown[0x20c];
			int rank1v1;
			int rank2v2;
			int lastLadder;
		} player;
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

extern "C" void __identifier("??0PeerResponse@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1PeerResponse@@QAE@XZ")() throw(...);

class RespThunkRoute {};

class RespThunkedPeerResponse
{
public:
	inline RespThunkedPeerResponse()
	{
		typedef void (RespThunkRoute::*Route)();
		union { void (*fn)(); Route call; } u = { __identifier("??0PeerResponse@@QAE@XZ") };
		(reinterpret_cast<RespThunkRoute *>(this)->*u.call)();
	}
	inline ~RespThunkedPeerResponse()
	{
		typedef void (RespThunkRoute::*Route)();
		union { void (*fn)(); Route call; } u = { __identifier("??1PeerResponse@@QAE@XZ") };
		(reinterpret_cast<RespThunkRoute *>(this)->*u.call)();
	}
	char raw[sizeof(PeerResponse)];
};

#pragma optimize("y", on)
void playerUTMCallback(PEER peer, const char *nick, const char *command,
	const char *parameters, PEERBool authenticated, void *param)
{
	RespThunkedPeerResponse storage;
	PeerResponse &resp = *reinterpret_cast<PeerResponse *>(storage.raw);
	resp.peerResponseType = 16;
	if (nick)
	{
		assignStdString(resp.nick, nick);
		assignStdString(resp.command, command);
		assignStdString(resp.commandOptions, parameters);
		TheGameSpyPeerMessageQueue->addResponse(resp);
	}
}
#pragma optimize("y", off)
