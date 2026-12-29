// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy /Iinputs/reference/shims/stringinline
// stlport
//
// TU-local reconstruction of the BFME room-key callback and its 0x330-byte
// PeerResponse ABI.  The peer RoomType values are TitleRoom=0, GroupRoom=1,
// and StagingRoom=2.

#include <string>
#include <string.h>
#pragma intrinsic(strlen)

extern "C" void __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z")();
extern "C" void __identifier("??4?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@PBD@Z")();

static __forceinline void assignStdString(std::string &dst, const char *src)
{
	typedef std::string &(std::string::*AssignFn)(const char *, const char *);
	union { void (*fn)(); AssignFn call; } u = { __identifier("?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z") };
	(dst.*u.call)(src, src + strlen(src));
}

static __forceinline void assignStdStringOp(std::string &dst, const char *src)
{
	typedef std::string &(std::string::*AssignFn)(const char *);
	union { void (*fn)(); AssignFn call; } u = { __identifier("??4?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV01@PBD@Z") };
	(dst.*u.call)(src);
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
	void trackStatsForPlayer(RoomType, const char *, const char *, const char *);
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
		int words[143];
	};
};

// Retail reaches PeerResponse's ctor and dtor through ILT thunks at
// 0x00042069 and 0x00044733; the bodies are referenced through the thunks
// directly, so the stand-in names are never emitted.
extern "C" void __identifier("??0PeerResponse@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1PeerResponse@@QAE@XZ")() throw(...);

// Raw storage for the local response: retail constructs and destroys it
// through the thunks below, so no PeerResponse object is ever declared here.
// The inline ctor/dtor exist to keep the unwind frame and the construction
// state store that retail emits around the local.
struct PeerResponseRaw
{
	PeerResponseRaw()
	{
		typedef void (PeerResponse::*PeerResponseThunk)();
		union { void (*fn)(); PeerResponseThunk call; } ctor = { __identifier("??0PeerResponse@@QAE@XZ") };
		((*(PeerResponse *)bytes).*ctor.call)();
	}
	~PeerResponseRaw()
	{
		typedef void (PeerResponse::*PeerResponseThunk)();
		union { void (*fn)(); PeerResponseThunk call; } dtor = { __identifier("??1PeerResponse@@QAE@XZ") };
		((*(PeerResponse *)bytes).*dtor.call)();
	}

	char bytes[sizeof(PeerResponse)];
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

// Retail reaches PeerResponse's ctor and dtor through ILT thunks at
// 0x00042069 and 0x00044733; the bodies are referenced through the thunks
// directly, so the stand-in names are never emitted.

#pragma optimize("y", on)
void roomKeyChangedCallback(PEER peer, RoomType roomType, const char *nick,
	const char *key, const char *val, void *param)
{
	PeerThreadClass *t = (PeerThreadClass *)param;
	if (!t || !nick || !key || !val)
		return;

	t->trackStatsForPlayer(roomType, nick, key, val);

	PeerResponseRaw raw;
	PeerResponse &resp = *(PeerResponse *)raw.bytes;
	// Retail stores the BFME-specific response discriminator 0x16 here.
	resp.peerResponseType = 22;
	assignStdStringOp(resp.nick, nick);
	resp.player.roomType = roomType;

	getPlayerInfo(t, peer, nick, resp.player.profileID, resp.player.IP,
		resp.locale, resp.player.wins, resp.player.losses,
		resp.player.rankPoints, resp.player.side, resp.player.preorder,
		resp.player.roomType, resp.player.flags, resp.player.rank1v1,
		resp.player.rank2v2, resp.player.lastLadder);
	TheGameSpyPeerMessageQueue->addResponse(resp);
}
#pragma optimize("y", off)
