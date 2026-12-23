// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// GameSpyInfo::joinBestGroupRoom, retail 0x00634EC0, 483 bytes.
//
// Zero Hour's PeerDefs.cpp body plus BFME's room type argument: only rooms of
// the requested type are candidates, and the bail-out tests the current room of
// that type. The class layout is spelled as a slice because the vendored header
// has no fields at +0x60 and +0x64 and puts the extra room dword elsewhere.
//
// Witnesses for the layout:
//   slot 9 (+0x24) of the GameSpyInfo vtable 0x011188D0 is ILT 0x00041C90,
//     which jumps here; the thunk table order fits only the decorated name with
//     a GameSpyRoomType parameter (tools/ilt_oracle.py: CONFIRMED exact)
//   +0x18 group rooms, +0x4c players, +0x5c current room: PeerDefs.cpp and
//     PeerDefsGameSpyInfoReset.cpp
//   the 32-byte room record: its copy constructor 0x004F97B0

#include "ascii_string.h"
#include "unicode_string.h"
#include <map>

typedef int Int;
typedef bool Bool;

inline UnicodeString::UnicodeString(const UnicodeString &s)
{
	((StringBase<unsigned short> *)this)
		->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&s);
}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

struct AsciiComparator
{
	bool operator()(AsciiString s1, AsciiString s2) const;
};

// Only the map node destructor needs the record; this body never reads one.
class PlayerInfo
{
public:
	PlayerInfo();
	PlayerInfo(const PlayerInfo &that);
	~PlayerInfo();
};
typedef std::map<AsciiString, PlayerInfo, AsciiComparator> PlayerInfoMap;
// Out of line in retail (0x004FB170); its body is matched in WOLLobbyMenuUpdate.cpp.
template <> void PlayerInfoMap::clear();

enum GameSpyRoomType
{
	GAMESPY_ROOM_TYPE_2 = 2
};

class GameSpyGroupRoom
{
public:
	GameSpyGroupRoom();
	GameSpyGroupRoom(const GameSpyGroupRoom &that);

	AsciiString m_name;
	UnicodeString m_translatedName;
	Int m_groupID;
	Int m_numWaiting;
	Int m_maxWaiting;
	Int m_numGames;
	Int m_numPlaying;
	GameSpyRoomType m_roomType;							///< retail this+0x1c
};
typedef std::map<Int, GameSpyGroupRoom> GroupRoomMap;

class PeerRequest
{
public:
	enum
	{
		PEERREQUEST_JOINGROUPROOM = 4
	};

	PeerRequest();
	~PeerRequest();

	Int peerRequestType;
	char m_strings[0xe0];
	struct
	{
		Int id;
	} groupRoom;														///< retail this+0xe4
	char m_tail[0x194 - 0xe8];
};

class GameSpyPeerMessageQueueInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void addRequest(const PeerRequest &req) = 0;
};
extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;

class GameSpyConfigInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual Int getQMChannel() = 0;
};
extern GameSpyConfigInterface *TheGameSpyConfig;

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual UnicodeString fetch(const char *label, Bool *exists = 0) = 0;
};
extern GameTextInterface *TheGameText;

void GSMessageBoxOk(UnicodeString title, UnicodeString message, void (*callback)());

class GameSpyInfo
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
	virtual void joinBestGroupRoom(GameSpyRoomType roomType);

private:
	char m_unmodelled04[0x18 - 0x04];
	GroupRoomMap m_groupRooms;							///< retail this+0x18
	char m_unmodelled24[0x4c - 0x24];
	PlayerInfoMap m_playerInfoMap;					///< retail this+0x4c
	char m_unmodelled58[0x5c - 0x58];
	Int m_currentGroupRoomID;								///< retail this+0x5c
	Int m_rvaField60;												///< current room of type 2
	Int m_rvaField64;												///< current room of any other type
};

// ?joinBestGroupRoom@GameSpyInfo@@UAEXW4GameSpyRoomType@@@Z
void GameSpyInfo::joinBestGroupRoom(GameSpyRoomType roomType)
{
	if ((roomType == GAMESPY_ROOM_TYPE_2 ? m_rvaField60 : m_rvaField64) != 0)
	{
		m_currentGroupRoomID = 0;
		return;
	}

	if (m_groupRooms.size())
	{
		Int minID = -1;
		Int minPlayers = 1000;
		GroupRoomMap::iterator iter = m_groupRooms.begin();
		while (iter != m_groupRooms.end())
		{
			GameSpyGroupRoom room = iter->second;
			if (TheGameSpyConfig->getQMChannel() != room.m_groupID && minPlayers > 25
				&& room.m_numWaiting < minPlayers && room.m_roomType == roomType)
			{
				minID = room.m_groupID;
				minPlayers = room.m_numWaiting;
			}
			++iter;
		}

		if (minID > 0)
		{
			PeerRequest req;
			req.peerRequestType = PeerRequest::PEERREQUEST_JOINGROUPROOM;
			req.groupRoom.id = minID;
			TheGameSpyPeerMessageQueue->addRequest(req);
			m_playerInfoMap.clear();
		}
		else
		{
			GSMessageBoxOk(TheGameText->fetch("GUI:Error"), TheGameText->fetch("GUI:GSGroupRoomJoinFail"), 0);
		}
	}
	else
	{
		GSMessageBoxOk(TheGameText->fetch("GUI:Error"), TheGameText->fetch("GUI:GSGroupRoomJoinFail"), 0);
	}
}
