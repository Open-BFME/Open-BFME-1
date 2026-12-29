// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Oy
// stlport
//
// Retail 0x0064ECC0: PeerThread's joinRoomCallback, complete 626-byte body.
// Identity: retail pushes 0x0064ECC0 as the callback argument, with the
// PeerThreadClass pointer as param and PEERTrue blocking, at
// peerJoinGroupRoom call sites 0x0064F778 and 0x00650BD3, and at the
// 0x00858B70 join call at 0x006503B8 (ZH PeerThread.cpp passes
// joinRoomCallback to peerJoinGroupRoom and peerJoinStagingRoom).  This TU keeps the measured callback
// ABI local because PeerThread.cpp's current stats-key/class layout is four
// bytes later than this retail body.

#include <map>
#include <string>

typedef void *PEER;
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/ScalarTypes/Source/PEERBool.h"



enum
{
	PEERFalse,
	PEERTrue
};

enum RoomType
{
	TitleRoom,
	GroupRoom,
	StagingRoom
};

enum PEERJoinResult
{
	PEERJoinSuccess,
	PEERFullRoom,
	PEERInviteOnlyRoom,
	PEERBannedFromRoom,
	PEERBadPassword,
	PEERAlreadyInRoom,
	PEERNoTitleSet,
	PEERNoConnection,
	PEERAutoMatching,
	PEERJoinFailed
};

#include "../../../../Include/Common/Enums/GameSpyBuddyStatus.h"











typedef std::map<std::string, int> PlayerStatMap;

class PeerResponse
{
public:
	PeerResponse();
	~PeerResponse();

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
			Int id;
			Bool ok;
		} joinGroupRoom;

		struct
		{
			Int id;
			Bool ok;
			Bool isHostPresent;
			Int result;
		} joinStagingRoom;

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

extern void updateBuddyStatus(volatile GameSpyBuddyStatus status,
	Int groupRoom = 0, std::string gameName = "");
extern std::string WideCharStringToMultiByte(const wchar_t *text);

extern "C" void peerGetRoomKeysA(PEER peer, int roomType, const char *nick,
	int num, const char **keys, void *callback, void *param, int blocking);
extern "C" void peerEnumPlayers(PEER peer, int roomType, void *callback,
	void *param);

typedef void (*RoomKeyCallback)(PEER, PEERBool, RoomType, const char *,
	int, char **, char **, void *);
extern void getRoomKeysCallback(PEER, PEERBool, RoomType, const char *, int,
	char **, char **, void *);

typedef void (*RoomPlayerCallback)(PEER, PEERBool, RoomType, int,
	const char *, int, void *);
extern void stagingRoomPlayerEnum(PEER, PEERBool, RoomType, int,
	const char *, int, void *);

// The retail callback asks for all eight persisted player-stat keys.  The
// matched dispatchSix body separately proves that the first six are also the
// keys pushed when joining a room.
static const char *s_roomKeys[8] =
{
	"b_locale", "b_wins", "b_losses", "b_points", "b_side", "b_pre",
	"b_rank1v1", "b_rank2v2"
};

// 0x00643BC0 and 0x00643C10 are the ledger's byte-matched dump bodies
// ?d_00643bc0 and ?d_00643c10 (DualIndexedDispatchThunk.cpp): thiscall over
// the PeerThreadClass pointer with one PEER argument, callee-popped.  They are
// called through their dump symbols, typed as fastcall with the PEER wrapped
// in a one-word struct so it stays on the stack and ECX carries the owner.
// 0x00643BC0 and 0x00643C10 are the bodies DualIndexedDispatchThunk.cpp emits
// as ?dispatchSix@DualIndexedDispatchThunk@@QAEXPAX@Z and
// ?dispatch@DualIndexedDispatchThunk@@QAEXPAX@Z (the rows that reproduce them
// are named after the census's ?d_ placeholders). Naming the emitted symbols
// here resolves both calls to the same addresses without a second pin: the
// object-symbol alias already gives each one a single ledger address, and
// retail's ILT slot for each target contradicts a freshly pinned spelling
// (ilt_oracle: 55881:32784-32799, 6724:6431-6443), so no pin is added.
extern "C" void __identifier("?dispatchSix@DualIndexedDispatchThunk@@QAEXPAX@Z")();
extern "C" void __identifier("?dispatch@DualIndexedDispatchThunk@@QAEXPAX@Z")();

struct DualIndexedPeerArg
{
	PEER peer;
};

typedef void (__fastcall *DualIndexedDispatchCall)(void *owner,
	DualIndexedPeerArg arg);

// The measured retail body at 0x00647780 copies the std::wstring at +0x218.
// Its source identity and extent are independently matched in
// RvaStringAccessor.cpp.
class Rva00647780Host
{
public:
	std::wstring copyStringAt218(void);
};

class PeerThreadClass
{
public:
	void clearStatsForJoinCallback(RoomType roomType)
	{
		switch (roomType)
		{
		case GroupRoom:
			m_groupRoomStats.clear();
			break;
		case StagingRoom:
			m_stagingRoomStats.clear();
			break;
		}
	}

	Int getLocalRoomID(void)
	{
		return *reinterpret_cast<Int *>(reinterpret_cast<char *>(this) + 0x224);
	}

	void roomJoined(Bool value)
	{
		*reinterpret_cast<Bool *>(reinterpret_cast<char *>(this) + 0x3c0) = value;
	}

	Int getQMGroupRoom(void)
	{
		return *reinterpret_cast<Int *>(reinterpret_cast<char *>(this) + 0x3c4);
	}

private:
	char m_bfmeHead[0x94];
	PlayerStatMap m_groupRoomStats;
	PlayerStatMap m_stagingRoomStats;
};

typedef char PeerThreadStatsOffsetCheck[
	(sizeof(PeerThreadClass) >= 0xac) ? 1 : -1];

// Retail constructs and destroys PeerResponse through the incremental-link
// thunks at 0x00042069 and 0x00044733 (both bodies walk the std::string
// members), so the local objects are raw storage and the ctor/dtor calls are
// issued against those two addresses directly.
extern "C" void __identifier("??0PeerResponse@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1PeerResponse@@QAE@XZ")() throw(...);

struct __declspec(align(4)) PeerResponseSlot
{
	__forceinline PeerResponseSlot(void)
	{
		union
		{
			void (*fn)();
			void (PeerResponse::*ctor)();
		} u = { __identifier("??0PeerResponse@@QAE@XZ") };
		(reinterpret_cast<PeerResponse *>(this)->*u.ctor)();
	}

	__forceinline ~PeerResponseSlot(void)
	{
		union
		{
			void (*fn)();
			void (PeerResponse::*dtor)();
		} u = { __identifier("??1PeerResponse@@QAE@XZ") };
		(reinterpret_cast<PeerResponse *>(this)->*u.dtor)();
	}

	char raw[sizeof(PeerResponse)];
};

#pragma optimize("y", on)
void joinRoomCallback(PEER peer, PEERBool success, PEERJoinResult result,
	RoomType roomType, void *param)
{
	PeerThreadClass *t = (PeerThreadClass *)param;
	if (!t)
		return;

	if (success)
	{
		DualIndexedPeerArg arg = { peer };
		reinterpret_cast<DualIndexedDispatchCall>(&__identifier("?dispatchSix@DualIndexedDispatchThunk@@QAEXPAX@Z"))(t, arg);
		reinterpret_cast<DualIndexedDispatchCall>(&__identifier("?dispatch@DualIndexedDispatchThunk@@QAEXPAX@Z"))(t, arg);
		peerGetRoomKeysA(peer, roomType, "*", 8, s_roomKeys,
			(void *)getRoomKeysCallback, t, PEERFalse);
	}

	switch (roomType)
	{
	case GroupRoom:
		{
			t->clearStatsForJoinCallback(GroupRoom);
			PeerResponseSlot slot;
			PeerResponse &resp =
				*reinterpret_cast<PeerResponse *>(slot.raw);
			resp.peerResponseType = 7;
			resp.joinGroupRoom.id = t->getLocalRoomID();
			resp.joinGroupRoom.ok = success;
			TheGameSpyPeerMessageQueue->addResponse(resp);
			t->roomJoined(success == PEERTrue);
			if ((!t->getQMGroupRoom()) ||
				(t->getQMGroupRoom() != t->getLocalRoomID()))
			{
				updateBuddyStatus(BUDDY_LOBBY, t->getLocalRoomID());
			}
		}
		break;
	case StagingRoom:
		{
			t->clearStatsForJoinCallback(StagingRoom);
			PeerResponseSlot slot;
			PeerResponse &resp =
				*reinterpret_cast<PeerResponse *>(slot.raw);
			resp.peerResponseType = 9;
			resp.joinStagingRoom.id = t->getLocalRoomID();
			resp.joinStagingRoom.ok = success;
			resp.joinStagingRoom.result = result;
			if (success)
			{
				updateBuddyStatus(BUDDY_STAGING, 0,
					WideCharStringToMultiByte(
						reinterpret_cast<Rva00647780Host *>(t)->copyStringAt218().c_str()));
			}

			resp.joinStagingRoom.isHostPresent = false;
			peerEnumPlayers(peer, StagingRoom,
				(void *)stagingRoomPlayerEnum, &resp);
			TheGameSpyPeerMessageQueue->addResponse(resp);
		}
		break;
	}
}
#pragma optimize("y", off)
