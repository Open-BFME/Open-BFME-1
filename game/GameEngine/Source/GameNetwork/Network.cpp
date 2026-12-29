// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/languagefilter /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it

#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "PreRTS.h"

#include "Common/GameEngine.h"
#include "Common/MessageStream.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "Common/RandomValue.h"
#include "GameClient/Shell.h"
#include "GameClient/MessageBox.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/ScriptActions.h"
#include "GameLogic/ScriptEngine.h"
#include "GameNetwork/NetworkInterface.h"
#include "GameNetwork/Transport.h"
#include "GameNetwork/Udp.h"

// Native Network.cpp owns this singleton (Zero Hour Network.cpp:98).
// Matched BFME createTheNetwork stores its constructed pointer at RVA
// 0x0068236A into VA 0x012F7714, then invokes init through that pointer.
// Retail .data starts with four zero bytes at this cell.
NetworkInterface *TheNetwork = 0;

// Zero Hour Network.cpp:62-64: release builds initialise NET_CRC_INTERVAL to 100.
// Retail .data holds 0x00000064 at VA 0x012A7040; GameInfo::reset copies it
// into m_crcInterval (Zero Hour GameInfo.cpp:305).
// Matched data provider: ?NET_CRC_INTERVAL@@3HA.
Int NET_CRC_INTERVAL = 100;

extern "C" void __identifier("?dup_00681910@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00681920@@YAXXZ")() throw(...);
extern "C" void __identifier("?update@Network@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00681960@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeSetPair@Gen_00681980@@QAEXPBVBfmePairCW@@@Z")() throw(...);
extern "C" void __identifier("?set@Rva006819C0Owner@@QAEXPAVBfmeThingHT@@@Z")() throw(...);
extern "C" void __identifier("?go@Rva006819B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?is@Rva00681A00@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00682310@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00681A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva00681A20@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva00681A40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?go@Rva00681A80@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoNF@BfmeThingNF@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?get@Rva00681A90Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?call@Rva00681B40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00681B60@@QAEHXZ")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00681B80@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00681bc0@@QAEDXZ")() throw(...);
extern "C" void __identifier("?bfmeGoND@BfmeThingND@@QAEHXZ")() throw(...);
extern "C" void __identifier("?at00681C10@Rva00681C10@@QBEMXZ")() throw(...);
extern "C" void __identifier("?at00681C70@Rva00681C10@@QBEMXZ")() throw(...);
extern "C" void __identifier("?at00681CA0@Rva00681C10@@QBEMXZ")() throw(...);
extern "C" void __identifier("?at00681CD0@Rva00681C10@@QBEMXZ")() throw(...);
extern "C" void __identifier("?at00681D00@Rva00681C10@@QBEMXZ")() throw(...);
extern "C" void __identifier("?bfmeRemaining@Gen_00681D30@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva00681D60DwordGetter@@QBEIXZ")() throw(...);
extern "C" void __identifier("?bfmeSlot@Gen_00681DB0@@QBEHH@Z")() throw(...);
extern "C" void __identifier("?isSet@Rva00681BD0@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?bfmeForward@Gen_00681DD0@@QAE_NPAX@Z")() throw(...);

// A jump to SYMBOL that keeps the slot's own signature (compare BFME_TABLE_SLOT).
#define NETWORK_TABLE_SLOT( RET, METHOD, PARAMS, ARGS, SYMBOL )               \
	virtual RET METHOD PARAMS                                                 \
	{                                                                         \
		struct __single_inheritance Body {};                                  \
		union { void (*symbol)(); RET (Body::*member) PARAMS; } call;         \
		call.symbol = &__identifier( SYMBOL );                                \
		return (reinterpret_cast<Body *>(this)->*call.member) ARGS;           \
	}

class Network : public NetworkInterface
{
public:
	Network();
	~Network();

	virtual void init(void);
	virtual void liteupdate(Bool phase);
	Bool deinit(void);

	void startGame(void);	// Zero Hour virtual; no slot of retail's table is proven to be it

	virtual void sendChat(UnicodeString text, Int playerMask);
	virtual void sendDisconnectChat(UnicodeString text);

	virtual void sendFile(AsciiString path, UnsignedByte playerMask, UnsignedShort commandID);
	virtual UnsignedShort sendFileAnnounce(AsciiString path, UnsignedByte playerMask);
	virtual Int getFileTransferProgress(Int playerID, AsciiString path);

	virtual void quitGame();

	virtual Bool isPacketRouter(void);

	virtual Real getIncomingPacketsPerSecond(void);

	virtual void updateLoadProgress(Int percent);

	virtual UnicodeString getPlayerName(Int playerNum);

	virtual Int getSlotAverageFPS(Int slot);

	virtual void setSawCRCMismatch(void);
	virtual void _bfme_clearSawCRCMismatch(void);	// slot 42, no Zero Hour counterpart
	virtual Bool isPlayerConnected(Int playerID);

	virtual Int getPingsSent();
	virtual Int getPingsRecieved();

	// Declared by BFME only.
	virtual Int IsFrameReady(void);
	virtual Int PeekFrameReady(void);
	virtual Int _bfme_getFrameHeadroom(void);
	virtual Bool _bfme_isSlotLocalOrLive(Int slot);

	// Slots whose matched body the ledger holds under another name.
	NETWORK_TABLE_SLOT( void, reset, (void), (), "?dup_00681910@@YAXXZ" )	// 4
	NETWORK_TABLE_SLOT( void, update, (void), (), "?Rva00681920@@YAXXZ" )	// 5
	NETWORK_TABLE_SLOT( void, unidentifiedSlot10, (Bool phase), (phase), "?update@Network@@UAEX_N@Z" )	// 10
	NETWORK_TABLE_SLOT( void, parseUserList, (const GameInfo *game), (game), "?bfmeForward@Gen_00681960@@QAEXPAX@Z" )	// 11
	NETWORK_TABLE_SLOT( void, setLocalAddress, (const struct TransportAddress *address), (address), "?bfmeSetPair@Gen_00681980@@QAEXPBVBfmePairCW@@@Z" )	// 12
	NETWORK_TABLE_SLOT( void, attachTransport, (Transport *transport), (transport), "?set@Rva006819C0Owner@@QAEXPAVBfmeThingHT@@@Z" )	// 13
	NETWORK_TABLE_SLOT( void, initTransport, (void), (), "?go@Rva006819B0@@QAEXXZ" )	// 14
	NETWORK_TABLE_SLOT( Bool, unidentifiedSlot18, (void), (), "?is@Rva00681A00@@QBE_NXZ" )	// 18
	NETWORK_TABLE_SLOT( void, unidentifiedSlot19, (void), (), "?invoke@Rva00682310@@QAEXXZ" )	// 19
	NETWORK_TABLE_SLOT( Bool, areAllQueuesEmpty, (void), (), "?invoke@Rva00681A10@@QAEXXZ" )	// 25
	NETWORK_TABLE_SLOT( void, unidentifiedSlot26, (void), (), "?apply@Rva00681A20@@QAEXXZ" )	// 26
	NETWORK_TABLE_SLOT( void, unidentifiedSlot27, (void), (), "?apply@Rva00681A40@@QAEXXZ" )	// 27
	NETWORK_TABLE_SLOT( void, loadProgressComplete, (void), (), "?go@Rva00681A80@@QAEXXZ" )	// 29
	NETWORK_TABLE_SLOT( void, voteForPlayerDisconnect, (Int slot), (slot), "?bfmeGoNF@BfmeThingNF@@QAEXPAX@Z" )	// 31
	NETWORK_TABLE_SLOT( UnsignedInt, getPingFrame, (void), (), "?get@Rva00681A90Owner@@QAEHXZ" )	// 32
	NETWORK_TABLE_SLOT( Int, getPacketRouterSlot, (void), (), "?call@Rva00681B40@@QAEHXZ" )	// 36
	NETWORK_TABLE_SLOT( Int, getNumPlayers, (void), (), "?bfmeForward@Gen_00681B60@@QAEHXZ" )	// 37
	NETWORK_TABLE_SLOT( UnsignedInt, getLocalPlayerID, (void), (), "?bfmeForward@Gen_00681B80@@QAEHXZ" )	// 38
	NETWORK_TABLE_SLOT( Bool, sawCRCMismatch, (void), (), "?m@Gen_00681bc0@@QAEDXZ" )	// 40
	NETWORK_TABLE_SLOT( Int, unidentifiedSlot44, (void), (), "?bfmeGoND@BfmeThingND@@QAEHXZ" )	// 44
	NETWORK_TABLE_SLOT( Real, getIncomingBytesPerSecond, (void), (), "?at00681C10@Rva00681C10@@QBEMXZ" )	// 45
	NETWORK_TABLE_SLOT( Real, getOutgoingBytesPerSecond, (void), (), "?at00681C70@Rva00681C10@@QBEMXZ" )	// 47
	NETWORK_TABLE_SLOT( Real, getOutgoingPacketsPerSecond, (void), (), "?at00681CA0@Rva00681C10@@QBEMXZ" )	// 48
	NETWORK_TABLE_SLOT( Real, getUnknownBytesPerSecond, (void), (), "?at00681CD0@Rva00681C10@@QBEMXZ" )	// 49
	NETWORK_TABLE_SLOT( Real, getUnknownPacketsPerSecond, (void), (), "?at00681D00@Rva00681C10@@QBEMXZ" )	// 50
	NETWORK_TABLE_SLOT( Int, unidentifiedSlot51, (void), (), "?bfmeRemaining@Gen_00681D30@@QBEHXZ" )	// 51
	NETWORK_TABLE_SLOT( UnsignedInt, unidentifiedSlot52, (void), (), "?get@Rva00681D60DwordGetter@@QBEIXZ" )	// 52
	NETWORK_TABLE_SLOT( Int, unidentifiedSlot54, (Int slot), (slot), "?bfmeSlot@Gen_00681DB0@@QBEHH@Z" )	// 54
	NETWORK_TABLE_SLOT( Bool, unidentifiedSlot55, (void), (), "?isSet@Rva00681BD0@@QBE_NXZ" )	// 55
	NETWORK_TABLE_SLOT( Bool, unidentifiedSlot56, (Int slot), (slot), "?bfmeForward@Gen_00681DD0@@QAE_NPAX@Z" )	// 56

protected:
	void GetCommandsFromCommandList(void);
	void SendCommandsToConnectionManager(void);
private:
	// Private: retail mangles this row ?AllCommandsReady@Network@@AAE_NI@Z.
	Bool AllCommandsReady(UnsignedInt frame);
protected:
	void RelayCommandsToCommandList(UnsignedInt frame);
	Bool isTransferCommand(GameMessage *msg);
	Bool processCommand(GameMessage *msg);
	void processFrameSynchronizedNetCommand(NetCommandRef *msg);
	void processRunAheadCommand(NetRunAheadCommandMsg *msg);
	void processDestroyPlayerCommand(NetDestroyPlayerCommandMsg *msg);
	void endOfGameCheck(void);
	Bool timeForNewFrame(void);

	// BFME's layout, not Zero Hour's. Four things fix what is here:
	//   - ~Network (0x006823B0) destroys m_conMgr and nothing else, so the
	//     std::vector<UnsignedInt> m_CRC[MAX_SLOTS] and std::list<Int>
	//     m_playersToDisconnect Zero Hour carries are not members here: their
	//     destructors would have to run.
	//   - init (0x00681E40) hands this+0x10 to QueryPerformanceFrequency and
	//     this+0x18 to QueryPerformanceCounter, and zeroes this+0x0C.
	//   - quitGame (0x006822E0) and isPlayerConnected (0x00681F30) write and
	//     test this+0x0C as the local status.
	//   - vtable slots 40/41/42 read, set and clear the byte at this+0x35.
	// NetworkInterface::createNetwork allocates 0xA8, which is what the two
	// unidentified spans hold the object to.
	ConnectionManager *m_conMgr;				// +0x08
	NetLocalStatus m_localStatus;				// +0x0C
	__int64 m_perfCountFreq;					// +0x10
	__int64 m_nextFrameTime;					// +0x18
	UnsignedByte m_bfmeUnidentifiedA[0x35 - 0x20];		// +0x20, not yet named
	Bool m_sawCRCMismatch;					// +0x35
	UnsignedByte m_bfmeUnidentifiedB[0xA8 - 0x36];		// +0x36, not yet named
};

// The matched constructor files this object under another class name.
class BFMENetwork
{
public:
	BFMENetwork();
private:
	unsigned char m_storage[ sizeof( Network ) ];
};

NetworkInterface *NetworkInterface::createNetwork()
{
	return (Network *)(void *)NEW BFMENetwork;
}

Bool Network::isPacketRouter(void)
{
	return m_conMgr && m_conMgr->isPacketRouter();
}

void Network::sendDisconnectChat(UnicodeString text)
{
	m_conMgr->sendDisconnectChat(text);
}

// BFME inlines ConnectionManager's bandwidth getters into their Network
// forwarders; retail reaches the Transport pointer at +0x12024 of the
// connection manager, which is not where the Zero Hour header puts it.
static Transport *conMgrTransport(ConnectionManager *conMgr)
{
	return *(Transport **)((char *)conMgr + 0x12024);
}

Real Network::getIncomingPacketsPerSecond(void)
{
	if (m_conMgr)
	{
		Transport *transport = conMgrTransport(m_conMgr);
		if (transport)
			return transport->getIncomingPacketsPerSecond();
	}
	return 0.0f;
}

// Retail reaches BFME-native helpers on the connection manager that the Zero
// Hour header does not declare; these carry their own retail symbol names.
class BFMEConnectionManager
{
public:
	void sendChat(UnicodeString text, Int playerMask);
	void sendProgressCommand(Int percent);

	// BFME grew the connection manager before its disconnect manager pointer;
	// the published Zero Hour header does not describe this offset.
	char m_bfmePad[0x1205c];
	Int m_frameCeiling;
	char m_bfmePadAfterFrameCeiling[0x80];
	DisconnectManager *m_disconnectManager;
};

// BFME's normal chat path forwards the by-value text and player mask through
// the expanded connection manager.  The retail body is the vtable slot-20
// implementation at 0x00682440.
void Network::sendChat(UnicodeString text, Int playerMask)
{
	((BFMEConnectionManager *)m_conMgr)->sendChat(text, playerMask);
}

void Network::updateLoadProgress(Int percent)
{
	if (m_conMgr != NULL)
		((BFMEConnectionManager *)m_conMgr)->sendProgressCommand(percent);
}

// BFME keeps DisconnectManager at +0x120e0 in ConnectionManager. The null
// checks and tail calls match the retail vtable forwarders at 0x00681ac0 and
// 0x00681af0; the getter bodies themselves are the matched implementations in
// DisconnectManager.cpp.
Int Network::getPingsSent()
{
	if (m_conMgr != NULL)
	{
		BFMEConnectionManager *conMgr = (BFMEConnectionManager *)m_conMgr;
		if (conMgr->m_disconnectManager != NULL)
			return conMgr->m_disconnectManager->getPingsSent();
	}
	return 0;
}

Int Network::getPingsRecieved()
{
	if (m_conMgr != NULL)
	{
		BFMEConnectionManager *conMgr = (BFMEConnectionManager *)m_conMgr;
		if (conMgr->m_disconnectManager != NULL)
			return conMgr->m_disconnectManager->getPingsRecieved();
	}
	return 0;
}

// BFME inlines ConnectionManager::getSlotAverageFPS into this forwarder. The
// per-slot frame metrics live in an array at +0x24 of the connection manager
// with a 0x2000 stride, and the accessor on the element stays out of line at
// 0x006630F0 -- unnamed in the image, so it carries an address-derived
// placeholder rather than a guessed FrameMetrics name.
//
// The residue this row was closed on before -- "retail lea ecx,[eax+ecx+0x24]
// encodes a different SIB base/index order than MSVC emits" -- was a
// misreading: retail is 8d 4c 08 24 and every one of eight indexing spellings
// probed here emits 8d 4c 08 24 too. The real discriminator is the null guard's
// SHAPE: Zero Hour's `if (m_conMgr != NULL) { ... } return -1;` nesting puts
// the fallthrough return at the END of the body, which is where retail's
// `xor eax,eax; ret 4` sits. Spelling it as an early `if (m_conMgr == NULL)
// return 0;` hoists that return to the top and moves five bytes.
class Gen_006630f0
{
public:
	Int m(void);
private:
	char m_retailData[0x2000];
};

Int Network::getSlotAverageFPS(Int slot)
{
	if (m_conMgr != NULL)
	{
		if (slot < 0 || slot >= 9)
			return -1;
		return ((Gen_006630f0 *)((char *)m_conMgr + 0x24))[slot].m();
	}
	return 0;
}

// A ternary, not Zero Hour's if/return: with two return statements MSVC builds
// each result straight into the caller's buffer, and the temporary with its own
// unwind state -- which retail has, tracked in bl and released at 0x008881D0 --
// never appears.
UnicodeString Network::getPlayerName(Int playerNum)
{
	return m_conMgr != NULL ? m_conMgr->getPlayerName(playerNum) : UnicodeString::TheEmptyString;
}

// Retail 0x006823B0. Writes Network's vtable (0x0111A968), releases the
// connection manager, then restores NetworkInterface's (0x0111A850) on the way
// into ??1SubsystemInterface@@UAE@XZ -- the pair of vptr stores that identifies
// both tables.
Network::~Network()
{
	delete m_conMgr;
}

void Network::setSawCRCMismatch(void)
{
	m_sawCRCMismatch = TRUE;
}

// Vtable slot 42, wedged between setSawCRCMismatch and isPlayerConnected with
// no Zero Hour counterpart. Named for what it does, not recovered: it clears
// the same byte slot 41 sets and slot 40 reads.
void Network::_bfme_clearSawCRCMismatch(void)
{
	m_sawCRCMismatch = FALSE;
}
