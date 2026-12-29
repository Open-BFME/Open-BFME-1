// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy /Iinputs/reference/shims/stringinline
// stlport
//
// BFME's PeerResponse carries the 0x330-byte player payload.  Keep this
// callback's ABI slice local: the public Zero Hour header has the same
// callback contract but a smaller response layout.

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

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	void releaseBuffer();
	~StringBase() { releaseBuffer(); }
	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}
	void format( AsciiString format, ... );
	const char *str( void ) const { return m_data ? m_data->m_text : ""; }
};

typedef void *PEER;
#include "../../../../Include/Common/ScalarTypes.h"


enum RoomType
{
	TitleRoom,
	GroupRoom,
	StagingRoom
};

class PeerThreadClass
{
public:
	Int lookupStatForPlayer(RoomType, const char *, const char *);
};

extern "C" int peerGetPlayerInfoNoWaitA(PEER, const char *, UnsignedInt *, Int *);
extern "C" int peerGetPlayerFlagsA(PEER, const char *, RoomType, Int *);

#define BFME_RANK1V1_KEY "b_rank1v1"
#define BFME_RANK2V2_KEY "b_rank2v2"
#define BFME_LAST_LADDER_KEY "b_lastLadder"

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
			Int profileID;
			Int wins;
			Int losses;
			int roomType;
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

// Retail reaches PeerResponse's default ctor and dtor through the ILT thunks
// at 0x42069 / 0x44733 (both called with ecx = &resp).  Route them explicitly
// instead of through the implicit ??0/??1 symbols.
extern "C" void __identifier("??0PeerResponse@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1PeerResponse@@QAE@XZ")() throw(...);

__forceinline void constructPeerResponse(PeerResponse *response)
{
	typedef PeerResponse *(PeerResponse::*Ctor)();
	union { void (*fn)(); Ctor call; } u = { __identifier("??0PeerResponse@@QAE@XZ") };
	(response->*u.call)();
}

__forceinline void destroyPeerResponse(PeerResponse *response)
{
	typedef void (PeerResponse::*Dtor)();
	union { void (*fn)(); Dtor call; } u = { __identifier("??1PeerResponse@@QAE@XZ") };
	(response->*u.call)();
}

// Raw, 4-aligned storage for the 0x330-byte response.  Its ctor/dtor route to
// the retail ILT thunks and give the function the unwind cleanup (and so the
// SEH frame) the retail body has.
struct PeerResponseBuffer
{
	int raw[sizeof(PeerResponse) / sizeof(int)];
	__forceinline PeerResponseBuffer() { constructPeerResponse((PeerResponse *)raw); }
	__forceinline ~PeerResponseBuffer() { destroyPeerResponse((PeerResponse *)raw); }
};

#pragma optimize("y", on)
void playerInfoCallback(PEER peer, RoomType roomType, const char *nick,
	UnsignedInt IP, Int profileID, void *param)
{
	if (!nick)
		return;
	PeerResponseBuffer storage;
	PeerResponse &resp = *(PeerResponse *)storage.raw;
	resp.peerResponseType = 13;
	assignStdString(resp.nick, nick);
	resp.player.roomType = roomType;

	PeerThreadClass *t = (PeerThreadClass *)param;
	if (!t)
		return;

	getPlayerInfo(t, peer, nick, resp.player.profileID, resp.player.IP,
		resp.locale, resp.player.wins, resp.player.losses,
		resp.player.rankPoints, resp.player.side, resp.player.preorder,
		roomType, resp.player.flags, resp.player.rank1v1,
		resp.player.rank2v2, resp.player.lastLadder);
	TheGameSpyPeerMessageQueue->addResponse(resp);
}
#pragma optimize("y", off)
