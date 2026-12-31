// ?handleRequestJoinRva0068C400@LANAPI@@QAEXPAULANMessage@@PAUBfmeNetAddress@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// LANAPI::handleRequestJoin at 0x0068C400 (2,248 bytes): the host's answer to a
// request to join its LAN game. It denies the request when the game is running, a
// checksum differs, the serial number or the player name is taken, or no slot is
// free, and otherwise puts the player into the first open slot. Zero Hour has the
// same handler; the BFME 2 version confirms the extra checksum and the addresses.
//  - StringBase<wchar>::compare is taken not to throw: no EH state for the name;
//  - the serial denial keeps two identical arms on `player == 0`;
//  - NoConnectInfo is an eight-byte temporary; response is a plain structure;
//  - LANGameSlot has no written destructor.

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef unsigned short WideChar;
typedef unsigned char UnsignedByte;
typedef bool Bool;

extern "C" __declspec(dllimport) UnsignedInt __stdcall timeGetTime(void);

#include "../../../Libraries/Source/string/StringBase.h"
extern const unsigned short BFMEEmptyUnicodeString;
template <> inline StringBase<char>::~StringBase() { releaseBuffer(); }
template <> inline void StringBase<char>::clear() { releaseBuffer(); }
template <> inline const char *StringBase<char>::str() const { return m_data ? m_data->data : ""; }
template <> inline const unsigned short *StringBase<unsigned short>::str() const
{
	return m_data ? m_data->data : &BFMEEmptyUnicodeString;
}
#include <ascii_string.h>
#include <unicode_string.h>
inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::UnicodeString(const wchar_t *p) { ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(p); }
inline UnicodeString::UnicodeString(const UnicodeString &o)
{
	((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(*(const StringBase<wchar_t> *)&o);
}
inline UnicodeString::~UnicodeString() { ((StringBase<wchar_t> *)this)->releaseBuffer(); }
// Declared as not throwing: retail keeps no exception state around this call.
template <> int StringBase<unsigned short>::compare(const unsigned short *text) const throw();
struct BfmeNetAddress
{
	UnsignedInt m_ip;
	UnsignedShort m_port;
	bool operator==(const BfmeNetAddress &r) const { return m_ip == r.m_ip && m_port == r.m_port; }
};

struct NoAddress : BfmeNetAddress
{
	NoAddress()
	{
		m_ip = 0;
		m_port = 0;
	}
	BfmeNetAddress *self() { return this; }
};
#pragma pack(push, 1)
struct GameSlotConnectInfo
{
	Int m_nat;
	UnsignedShort m_port;
	UnsignedShort pad;
};

struct NoConnectInfo : GameSlotConnectInfo
{
	NoConnectInfo()
	{
		m_nat = 0;
		m_port = 0;
	}
	const GameSlotConnectInfo *self() const { return this; }
};
enum SlotState
{
	SLOT_OPEN = 0,
	SLOT_CLOSED,
	SLOT_EASY_AI,
	SLOT_MED_AI,
	SLOT_BRUTAL_AI,
	SLOT_PLAYER
};

#pragma pack(pop)
class GameSlot
{
public:
	GameSlot(const GameSlot &);
	virtual void slot0() {}
	virtual void slot1() {}
	virtual void slot2() {}
	bool isHuman() const;
	bool isOccupied() const;
	bool isOpen() const;
	void setState(SlotState state, UnicodeString name, const GameSlotConnectInfo *connectInfo);

	UnicodeString getName(void) const;
	void setIP(UnsignedInt ip) { m_address.m_ip = ip; }
	void setPort(UnsignedInt port) { m_address.m_port = port; }
	void setAddress(const BfmeNetAddress &a) { m_address = a; }

public:
	Int m_state;
	Bool m_isAccepted, m_hasMap, m_isMuted;
	Int m_color, m_startPos, m_playerTemplate, m_team, m_oldColor, m_oldStart, m_oldTemplate;
	UnicodeString m_name;
	AsciiString m_ipString;
	BfmeNetAddress m_address;
	unsigned m_x38, m_x3c;
	unsigned char m_x40;
};

class LANPlayer
{
public:
	LANPlayer(const LANPlayer &);
	UnicodeString m_name;
	UnicodeString m_login;
	UnicodeString m_host;
	UnsignedByte m_bfmeTail[0x1c - 0x0c];
};

class Rva0068AEC0Host
{
public:
	AsciiString copyStringAt60() const;
};

class LANGameSlot : public GameSlot
{
public:
	LANGameSlot(void);
	LANGameSlot(const LANGameSlot &o) : GameSlot(o), m_user(o.m_user), m_serial(o.m_serial), m_lastHeard(o.m_lastHeard) {}

	AsciiString getSerial() const;
	void setSerial(AsciiString s) { m_serial = s; }

	void setLogin(AsciiString name);
	void setHost(AsciiString name);
	void setLastHeard(UnsignedInt time) { m_lastHeard = time; }
	UnicodeString getName(void) const;

private:
	LANPlayer m_user;
	AsciiString m_serial;
	UnsignedInt m_lastHeard;
};

typedef char BfmeGameSlotSizeCheck[sizeof(GameSlot) == 0x44 ? 1 : -1];
typedef char BfmeLANGameSlotSizeCheck[sizeof(LANGameSlot) == 0x68 ? 1 : -1];

class GameInfo
{
public:
	void enterGame(void);
	void setMapForwarder(AsciiString mapName);
	AsciiString getMap() const;

protected:
	void *m_vptr;
	Int m_preorderMask;
	Int m_crcInterval;
	Bool m_inGame;
	Bool m_inProgress;
	Bool m_surrendered;
	Int m_gameID;
	GameSlot *m_slots[8];
	UnsignedInt m_localIP;
	Int m_extra38;
	AsciiString m_mapName;
	UnsignedInt m_mapCRC;
	UnsignedInt m_mapSize;
	Int m_mapMask;
	Int m_seed;
	Int m_useStats;
	Int m_tail;
};

struct Rva0068D3E0Slot;
class Rva0068D3E0Arr
{
public:
	Rva0068D3E0Slot *at(int index);
};

class LANGameInfo : public GameInfo
{
public:
	LANGameInfo(void);
	~LANGameInfo(void);

	void setSlot(Int slot, LANGameSlot slotInfo);
	BfmeNetAddress *hostAddress() { return (BfmeNetAddress *)((char *)this + 0x88); }
	bool inProgress() { return *(bool *)((char *)this + 0xd); }
	GameSlot *getSlot(Int slot);
	void setName(UnicodeString name);

	Int getSeed(void) const { return m_seed; }
	void setNext(LANGameInfo *next) { m_next = next; }
	void setIsDirectConnect(Bool direct) { m_isDirectConnect = direct; }
	void setLastHeard(UnsignedInt time) { m_lastHeard = time; }
	UnicodeString getName(void);

private:
	LANGameSlot m_LANSlot[8];
	LANGameInfo *m_next;
	UnsignedInt m_lastHeard;
	UnicodeString m_gameName;
	Bool m_isDirectConnect;
};

typedef char BfmeGameInfoSizeCheck[sizeof(GameInfo) == 0x58 ? 1 : -1];
typedef char BfmeLANGameInfoSizeCheck[sizeof(LANGameInfo) == 0x3a8 ? 1 : -1];

extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
extern "C" __declspec(dllimport) WideChar *__cdecl wcsncpy(WideChar *, const WideChar *, unsigned);
struct LANMessage;
class LANAPI
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void requestOptions(bool, BfmeNetAddress *) = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual void slot26() = 0;
	virtual void slot27() = 0;
	virtual void slot28() = 0;
	virtual void slot29() = 0;
	virtual void onJoin(int, UnicodeString) = 0;
	virtual void slot31() = 0;
	virtual void slot32() = 0;
	virtual void slot33() = 0;
	virtual void slot34() = 0;
	virtual void slot35() = 0;
	virtual void slot36() = 0;
	virtual void slot37() = 0;
	virtual void slot38() = 0;
	virtual void slot39() = 0;
	virtual void slot40() = 0;
	virtual void slot41() = 0;
	virtual void slot42() = 0;
	virtual void slot43() = 0;
	virtual void slot44() = 0;
	virtual void slot45() = 0;
	virtual void slot46() = 0;
	virtual void slot47() = 0;
	virtual void slot48() = 0;
	virtual void fillInLANMessage(LANMessage *) = 0;
	virtual void slot50() = 0;
	virtual bool skipCRC() = 0;
	virtual void slot52() = 0;
	virtual void slot53() = 0;
	virtual void slot54() = 0;
	virtual BfmeNetAddress *localAddress() = 0;

	void handleRequestJoinRva0068C400(LANMessage *, BfmeNetAddress *);

protected:
	void sendMessage(LANMessage *msg, UnsignedInt ip);

public:
	char pad[0x3d - 4];
	bool inLobby;
	char pad3e[2];
	LANGameInfo *current;
};
#pragma pack(push, 1)
struct LANMessage
{
	unsigned type;
	WideChar name[13];
	char user[2], host[2];
	union
	{
		struct
		{
			unsigned gameIP, exeCRC, iniCRC, extraCRC;
			char serial[23];
		} request;
		struct
		{
			WideChar gameName[17];
			unsigned gameIP;
			unsigned short gamePort;
			unsigned playerIP;
			unsigned short playerPort;
			int reason;
			bool exeOK, iniOK, extraOK;
		} reply;
		char body[442];
	};
};
#pragma pack(pop)
typedef char CheckMessage[sizeof(LANMessage) == 476 ? 1 : -1];
struct GlobalData
{
	char prefix[0xbc8];
	unsigned iniCRC;
	unsigned xBCC;
	unsigned exeCRC;
	unsigned extraCRC;
};
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
class MapMetaData
{
public:
	char prefix[0x20];
	int players;
};
class MapCache
{
public:
	const MapMetaData *findMap(AsciiString);
};
extern MapCache *TheMapCache;
int Rva0009B4B0(int, int);
bool GetStringFromRegistry(AsciiString, AsciiString, AsciiString &);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Counts as a use of v for the register allocator, but leaves no code.
#define KEEP_USE(v)                                                                                                              \
	{                                                                                                                            \
		if (v)                                                                                                                   \
			_ReadWriteBarrier();                                                                                                 \
		else                                                                                                                     \
			_ReadWriteBarrier();                                                                                                 \
	}

void LANAPI::handleRequestJoinRva0068C400(LANMessage *msg, BfmeNetAddress *sender)
{
	BfmeNetAddress response = *sender;
	if (msg->request.gameIP != localAddress()->m_ip)
		return;
	LANMessage reply;
	fillInLANMessage(&reply);
	if (!inLobby && current && *current->hostAddress() == *localAddress())
	{
		if (current->inProgress())
		{
			reply.type = 5;
			reply.reply.reason = 6;
			reply.reply.gameIP = localAddress()->m_ip;
			reply.reply.gamePort = (unsigned short)localAddress()->m_port;
			reply.reply.playerIP = sender->m_ip;
			reply.reply.playerPort = (unsigned short)sender->m_port;
		}
		else
		{
			bool canJoin = true;
			if (!skipCRC())
			{
				bool exeOK = msg->request.exeCRC == Rva0009B4B0(TheGlobalData->exeCRC, TheGlobalData->exeCRC);
				bool iniOK = msg->request.iniCRC == TheGlobalData->iniCRC;
				bool extraOK = msg->request.extraCRC == TheGlobalData->extraCRC;
				if (!exeOK || !iniOK || !extraOK)
				{
					reply.type = 5;
					reply.reply.reason = 4;
					reply.reply.gameIP = localAddress()->m_ip;
					reply.reply.gamePort = (unsigned short)localAddress()->m_port;
					reply.reply.playerIP = sender->m_ip;
					reply.reply.playerPort = (unsigned short)sender->m_port;
					reply.reply.exeOK = exeOK;
					reply.reply.iniOK = iniOK;
					reply.reply.extraOK = extraOK;
					canJoin = false;
				}
			}
			int player;
			// The same serial number must not be in the game already.
			AsciiString serial;
			for (player = 0; canJoin && player < 8; ++player)
			{
				LANGameSlot *slot = ((LANGameSlot *)((Rva0068D3E0Arr *)current)->at(player));
				serial.clear();
				if (player == 0)
					GetStringFromRegistry("\\ergc", "", serial);
				else if (slot->isHuman())
				{
					serial = ((const Rva0068AEC0Host *)slot)->copyStringAt60(); // getSerial
					if (serial.isEmpty())
						serial = "<Munkee>";
				}
				if (serial.isNotEmpty() && !strncmp(serial.str(), msg->request.serial, 23))
				{
					if (player == 0)
					{
						reply.reply.reason = 5;
						reply.type = 5;
					}
					else
					{
						reply.reply.reason = 5;
						reply.type = 5;
					}
					reply.reply.gameIP = localAddress()->m_ip;
					reply.reply.gamePort = (unsigned short)localAddress()->m_port;
					reply.reply.playerIP = sender->m_ip;
					reply.reply.playerPort = (unsigned short)sender->m_port;
					reply.reply.exeOK = false;
					reply.reply.iniOK = false;
					reply.reply.extraOK = false;
					canJoin = false;
					break;
				}
			}
			for (player = 0; canJoin && player < 8; ++player)
			{
				LANGameSlot *slot = ((LANGameSlot *)((Rva0068D3E0Arr *)current)->at(player));
				KEEP_USE(player)
				if (slot->isHuman() && ((const StringBase<unsigned short> &)slot->GameSlot::getName()).compare(msg->name) == 0)
				{
					reply.type = 5;
					reply.reply.reason = 3;
					reply.reply.gameIP = localAddress()->m_ip;
					reply.reply.gamePort = (unsigned short)localAddress()->m_port;
					reply.reply.playerIP = sender->m_ip;
					reply.reply.playerPort = (unsigned short)sender->m_port;
					reply.reply.exeOK = false;
					reply.reply.iniOK = false;
					reply.reply.extraOK = false;
					canJoin = false;
					break;
				}
			}
			int numPlayers = 0;
			for (player = 0; player < 8; ++player)
			{
				if (((LANGameSlot *)((Rva0068D3E0Arr *)current)->at(player))->isOccupied() && ((LANGameSlot *)((Rva0068D3E0Arr *)current)->at(player))->m_playerTemplate != -2)
					++numPlayers;
			}
			int spots = 8;
			const MapMetaData *map = TheMapCache->findMap(current->getMap());
			if (map)
				spots = map->players;
			if (numPlayers < spots)
			{
				for (player = 0; canJoin && player < 8; ++player)
				{
					if (((LANGameSlot *)((Rva0068D3E0Arr *)current)->at(player))->isOpen())
					{
						reply.type = 4;
						wcsncpy(reply.reply.gameName, current->getName().str(), 16);
						reply.reply.gameName[16] = 0;
						reply.reply.reason = player;
						reply.reply.gameIP = localAddress()->m_ip;
						reply.reply.gamePort = (unsigned short)localAddress()->m_port;
						reply.reply.playerIP = sender->m_ip;
						reply.reply.playerPort = (unsigned short)sender->m_port;
						LANGameSlot newSlot;
						newSlot.setState(SLOT_PLAYER, UnicodeString(msg->name), NoConnectInfo().self());
						newSlot.setAddress(*sender);
						newSlot.setLastHeard(timeGetTime());
						newSlot.setSerial(msg->request.serial);
						current->setSlot(player, newSlot);
						onJoin(player, UnicodeString(msg->name));
						response = NoAddress();
						break;
					}
				}
			}
			if (canJoin && player == 8)
			{
				reply.type = 5;
				wcsncpy(reply.reply.gameName, current->getName().str(), 16);
				reply.reply.gameName[16] = 0;
				reply.reply.reason = 2;
				reply.reply.gameIP = localAddress()->m_ip;
				reply.reply.gamePort = (unsigned short)localAddress()->m_port;
				reply.reply.playerIP = sender->m_ip;
				reply.reply.playerPort = (unsigned short)sender->m_port;
				reply.reply.exeOK = false;
				reply.reply.iniOK = false;
				reply.reply.extraOK = false;
			}
		}
	}
	else
	{
		reply.type = 5;
		reply.reply.reason = 8;
		reply.reply.gameIP = localAddress()->m_ip;
		reply.reply.gamePort = (unsigned short)localAddress()->m_port;
		reply.reply.playerIP = sender->m_ip;
		reply.reply.playerPort = (unsigned short)sender->m_port;
		reply.reply.exeOK = false;
		reply.reply.iniOK = false;
		reply.reply.extraOK = false;
	}
	sendMessage(&reply, (UnsignedInt)&response);
	requestOptions(true, NoAddress().self());
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?copyStringAt60@Rva0068AEC0Host@@QBE?AVAsciiString@@XZ=?copyStringAt60@Rva0068AEC0Host@@QAE?AV?$BFMERetailStringBase@D@@XZ")
