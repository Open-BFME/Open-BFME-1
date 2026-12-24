// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// PeerThreadClass::connectCallback, retail 0x00649790, 667 bytes.
//
// Peer calls this when a chat connection attempt ends. A failure is reported as a
// disconnect. On success the login response gets the profile, the nick, the two
// login texts and both IP addresses; the persistent storage thread is asked for the
// player's statistics, and Peer is asked to list the group rooms.
//
// Reference: Zero Hour GameSpy/Thread/PeerThread.cpp connectCallback, and the BFME 2
// body in Open-BFME-2 PeerThread.cpp, which has the same preferred-address fallback,
// login texts and room type key.

#include <string>
#include <string.h>
#include "ascii_string.h"

typedef void *PEER;
typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
enum PEERBool { PEERFalse, PEERTrue };

enum { DISCONNECT_COULDNOTCONNECT = 4 };

class PeerResponse
{
public:
	PeerResponse();
	~PeerResponse();

	enum { PEERRESPONSE_LOGIN = 0, PEERRESPONSE_DISCONNECT = 1 };

	Int peerResponseType;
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
			Int reason;
		} discon;
		struct
		{
			Int profileID;
			Int unknown04[8];
			UnsignedInt internalIP;
			UnsignedInt externalIP;
			char loginTextA[256];
			char loginTextB[256];
			Bool loginComplete;
		} player;
		Int words[143];
	};
};

class GameSpyPeerMessageQueueInterface
{
public:
	virtual ~GameSpyPeerMessageQueueInterface() {}
	virtual void startThread() = 0;
	virtual void endThread() = 0;
	virtual Bool isThreadRunning() = 0;
	virtual Bool isConnected() = 0;
	virtual Bool isConnecting() = 0;
	virtual void addRequest(const void *request) = 0;
	virtual Bool getRequest(void *request) = 0;
	virtual void addResponse(const PeerResponse &response) = 0;
};

class PSRequest
{
public:
	PSRequest();
	~PSRequest();

	enum { PSREQUEST_READPLAYERSTATS = 0 };

	Int requestType;
	Int playerID;
	Int m_playerStats[(0x1C8 - 0x08) / 4];
	std::string cdkey;
	std::string nick;
	std::string password;
	std::string email;
	Int m_unknown1F8[3];
	std::string results;
};

class GameSpyPSMessageQueueInterface
{
public:
	virtual ~GameSpyPSMessageQueueInterface() {}
	virtual void startThread() = 0;
	virtual void endThread() = 0;
	virtual Bool isThreadRunning() = 0;
	virtual void addRequest(const PSRequest &request) = 0;
};

class OptionPreferences
{
public:
	OptionPreferences();
	virtual ~OptionPreferences();
	UnsignedInt getOnlineIPAddress();

private:
	Int m_unknown04[4];
};

// Stores the address the chat layer binds to.
class Rva0085A850
{
public:
	static void store(Int address);
};

class PeerThreadClass
{
public:
	void connectCallback(PEER peer, PEERBool success);

private:
	char m_unknown00[0x51];
	Bool m_isConnected;
	char m_unknown52[2];
	std::string m_loginName;
	std::string m_originalName;
	std::string m_password;
	std::string m_email;
	Int m_profileID;
};

extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;
extern GameSpyPSMessageQueueInterface *TheGameSpyPSMessageQueue;
extern UnsignedInt localIP;
extern char g_Va012F71D0[256];
extern char g_Va012F72D0[256];

Bool GetLocalChatConnectionAddress(AsciiString serverName, UnsignedShort serverPort, UnsignedInt &address);
void listGroupRoomsCallback(PEER peer, Int success, Int groupID, void *server, const char *name,
	Int numWaiting, Int maxWaiting, Int numGames, Int numPlaying, void *param);

extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long address);
extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long address);
extern "C" UnsignedInt peerGetLocalIP(PEER peer);
extern "C" void peerListGroupRoomsA(PEER peer, const char *fields,
	void (*callback)(PEER, Int, Int, void *, const char *, Int, Int, Int, Int, void *),
	void *param, Int blocking);

void PeerThreadClass::connectCallback(PEER peer, PEERBool success)
{
	PeerResponse resp;
	if (!success)
	{
		resp.peerResponseType = PeerResponse::PEERRESPONSE_DISCONNECT;
		resp.discon.reason = DISCONNECT_COULDNOTCONNECT;
		resp.player.loginComplete = false;
		TheGameSpyPeerMessageQueue->addResponse(resp);
		return;
	}

	m_isConnected = true;
	resp.peerResponseType = PeerResponse::PEERRESPONSE_LOGIN;
	resp.player.profileID = m_profileID;
	resp.nick = m_loginName;

	Bool gotAddress = GetLocalChatConnectionAddress("peerchat.gamespy.com", 6667, localIP);
	Rva0085A850::store(localIP);
	if (!gotAddress)
	{
		OptionPreferences pref;
		localIP = ntohl(pref.getOnlineIPAddress());
	}
	UnsignedInt externalIP = peerGetLocalIP(peer);
	resp.player.internalIP = htonl(localIP);
	resp.player.externalIP = htonl(externalIP);
	strcpy(resp.player.loginTextA, g_Va012F72D0);
	strcpy(resp.player.loginTextB, g_Va012F71D0);
	resp.player.loginComplete = true;
	TheGameSpyPeerMessageQueue->addResponse(resp);

	PSRequest psReq;
	psReq.requestType = PSRequest::PSREQUEST_READPLAYERSTATS;
	psReq.playerID = m_profileID;
	psReq.nick = m_originalName;
	psReq.email = m_email;
	psReq.password = m_password;
	TheGameSpyPSMessageQueue->addRequest(psReq);

	peerListGroupRoomsA(peer, "\\roomType", listGroupRoomsCallback, this, PEERTrue);
}
