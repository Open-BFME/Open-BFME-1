// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// BuddyThreadClass::connectCallback, retail 0x0063E490, 1188 bytes with its
// jump table. Zero Hour BuddyThread.cpp plus BFME's buddy status update, the
// automatic new-account request and the disconnect report to the buddy queue.
// Evidence: targets/game/reverse/identity_evidence/0063e490-connect-callback.md
#include <string>
#include <string.h>
#include "ascii_string.h"
#include "../../../../Include/Common/ScalarTypes/Source/GPProfile.h"
#include "../../../../Include/Common/ScalarTypes/Source/GPEnum.h"

// GameSpy Presence SDK declarations (gp.h), values as shipped.
typedef void *GPConnection;
enum GPResult { GP_NO_ERROR, GP_MEMORY_ERROR, GP_PARAMETER_ERROR, GP_NETWORK_ERROR, GP_SERVER_ERROR };
enum GPErrorCode
{
	GP_LOGIN_TIMEOUT = 0x0101,
	GP_LOGIN_BAD_NICK,
	GP_LOGIN_BAD_EMAIL,
	GP_LOGIN_BAD_PASSWORD,
	GP_LOGIN_BAD_PROFILE,
	GP_LOGIN_PROFILE_DELETED,
	GP_LOGIN_CONNECTION_FAILED,
	GP_LOGIN_SERVER_AUTH_FAILED,
	GP_NEWUSER_BAD_NICK = 0x0201,
	GP_NEWUSER_BAD_PASSWORD,
	GP_NEWPROFILE_BAD_NICK = 0x0401,
	GP_NEWPROFILE_BAD_OLD_NICK
};
enum { GP_FATAL = 1 };
struct GPConnectResponseArg
{
	GPResult result;
	GPProfile profile;
};

typedef int Int;
typedef bool Bool;

enum GameSpyBuddyStatus
{
	BUDDY_OFFLINE,
	BUDDY_ONLINE
};
void updateBuddyStatus( GameSpyBuddyStatus status, Int groupRoom = 0, std::string gameName = "" );
bool GetStringFromRegistry( AsciiString path, AsciiString key, AsciiString &val );

class BuddyRequest
{
public:
	enum
	{
		BUDDYREQUEST_LOGIN,
		BUDDYREQUEST_RELOGIN,
		BUDDYREQUEST_LOGOUT,
		BUDDYREQUEST_MESSAGE,
		BUDDYREQUEST_LOGINNEW
	} buddyRequestType;

	union
	{
		struct
		{
			char nick[31];
			char email[51];
			char password[31];
			Bool hasFirewall;
			char m_unmodelled76[0x200];
			char m_registryKey[65];
			Bool m_unmodelled2B7;
		} login;
	} arg;
};

class BuddyResponse
{
public:
	enum
	{
		BUDDYRESPONSE_LOGIN,
		BUDDYRESPONSE_DISCONNECT
	} buddyResponseType;

	GPProfile profile;
	GPResult result;
	Int m_unmodelled0C;
	GPErrorCode errorCode;
	char errorString[128];
	GPEnum fatal;
	char m_unmodelled98[0x7CC];
};

// The constructors and destructors are the matched PeerDefs.cpp and
// WOLLoginMenu.cpp bodies; only the members used here are modelled.
class PeerRequest
{
public:
	enum
	{
		PEERREQUEST_LOGIN
	} peerRequestType;

	std::string nick;
	std::string m_unmodelled10;
	std::string password;
	std::string email;
	char m_unmodelled34[0xE4 - 0x34];
	Int profileID;
	char m_unmodelledE8[0x194 - 0xE8];

	PeerRequest();
	~PeerRequest();
};

enum DisconnectReason
{
	DISCONNECT_NICKTAKEN = 1,
	DISCONNECT_BADNICK,
	DISCONNECT_LOSTCON,
	DISCONNECT_COULDNOTCONNECT,
	DISCONNECT_GP_LOGIN_TIMEOUT,
	DISCONNECT_GP_LOGIN_BAD_NICK,
	DISCONNECT_GP_LOGIN_BAD_EMAIL,
	DISCONNECT_GP_LOGIN_BAD_PASSWORD,
	DISCONNECT_GP_LOGIN_BAD_PROFILE,
	DISCONNECT_GP_LOGIN_PROFILE_DELETED,
	DISCONNECT_GP_LOGIN_CONNECTION_FAILED,
	DISCONNECT_GP_LOGIN_SERVER_AUTH_FAILED,
	DISCONNECT_SERIAL_INVALID,
	DISCONNECT_SERIAL_NOT_PRESENT,
	DISCONNECT_SERIAL_BANNED,
	DISCONNECT_GP_NEWUSER_BAD_NICK,
	DISCONNECT_GP_NEWUSER_BAD_PASSWORD,
	DISCONNECT_GP_NEWPROFILE_BAD_NICK,
	DISCONNECT_GP_NEWPROFILE_BAD_OLD_NICK
};

class PeerResponse
{
public:
	enum
	{
		PEERRESPONSE_LOGIN,
		PEERRESPONSE_DISCONNECT
	} peerResponseType;

	char m_unmodelled04[0xF4 - 4];
	DisconnectReason reason;
	char m_unmodelledF8[0x330 - 0xF8];

	PeerResponse();
	~PeerResponse();
};

class GameSpyBuddyMessageQueueInterface
{
public:
	virtual ~GameSpyBuddyMessageQueueInterface();
	virtual void startThread( void ) = 0;
	virtual void endThread( void ) = 0;
	virtual Bool isThreadRunning( void ) = 0;
	virtual Bool isConnected( void ) = 0;
	virtual Bool isConnecting( void ) = 0;
	virtual void addRequest( const BuddyRequest& req ) = 0;
	virtual Bool getRequest( BuddyRequest& req ) = 0;
	virtual void addResponse( const BuddyResponse& resp ) = 0;
};

class GameSpyPeerMessageQueueInterface
{
public:
	virtual ~GameSpyPeerMessageQueueInterface();
	virtual void startThread( void ) = 0;
	virtual void endThread( void ) = 0;
	virtual Bool isThreadRunning( void ) = 0;
	virtual Bool isConnected( void ) = 0;
	virtual Bool isConnecting( void ) = 0;
	virtual void addRequest( const PeerRequest& req ) = 0;
	virtual Bool getRequest( PeerRequest& req ) = 0;
	virtual void addResponse( const PeerResponse& resp ) = 0;
};

extern GameSpyBuddyMessageQueueInterface *TheGameSpyBuddyMessageQueue;
extern GameSpyPeerMessageQueueInterface *TheGameSpyPeerMessageQueue;

class BuddyThreadClass
{
public:
	void connectCallback( GPConnection *con, GPConnectResponseArg *arg );

private:
	char m_threadClass[0x50];
	Bool m_isNewAccount;
	Bool m_isConnecting;
	Bool m_isConnected;
	GPProfile m_profileID;
	Int m_lastErrorCode;
	Bool m_isdeleting;
	std::string m_nick, m_email, m_pass;
};

void BuddyThreadClass::connectCallback( GPConnection *con, GPConnectResponseArg *arg )
{
	BuddyResponse loginResponse;
	if (arg->result == GP_NO_ERROR)
	{
		updateBuddyStatus( BUDDY_ONLINE );
		loginResponse.buddyResponseType = BuddyResponse::BUDDYRESPONSE_LOGIN;
		loginResponse.result = arg->result;
		loginResponse.profile = arg->profile;
		TheGameSpyBuddyMessageQueue->addResponse( loginResponse );
		m_profileID = arg->profile;

		if (!TheGameSpyPeerMessageQueue->isConnected() && !TheGameSpyPeerMessageQueue->isConnecting())
		{
			PeerRequest req;
			req.peerRequestType = PeerRequest::PEERREQUEST_LOGIN;
			req.nick = m_nick.c_str();
			req.password = m_pass;
			req.email = m_email;
			req.profileID = arg->profile;
			TheGameSpyPeerMessageQueue->addRequest(req);
		}
		m_isConnected = true;
	}
	else
	{
		if (!TheGameSpyPeerMessageQueue->isConnected() && !TheGameSpyPeerMessageQueue->isConnecting())
		{
			if (m_lastErrorCode == GP_LOGIN_BAD_NICK || m_lastErrorCode == GP_LOGIN_BAD_EMAIL)
			{
				// no such account yet: create it
				BuddyRequest req;
				req.buddyRequestType = BuddyRequest::BUDDYREQUEST_LOGINNEW;
				strcpy(req.arg.login.nick, m_nick.c_str());
				strcpy(req.arg.login.email, m_email.c_str());
				strcpy(req.arg.login.password, m_pass.c_str());
				req.arg.login.hasFirewall = true;
				AsciiString key;
				GetStringFromRegistry("\\ergc", "", key);
				strcpy(req.arg.login.m_registryKey, key.str());
				TheGameSpyBuddyMessageQueue->addRequest( req );
				return;
			}
			if (m_lastErrorCode == GP_NEWUSER_BAD_NICK)
			{
				m_isNewAccount = false;
				// they just hit 'create account' instead of 'log in'.  Fix them.
				BuddyRequest req;
				req.buddyRequestType = BuddyRequest::BUDDYREQUEST_LOGIN;
				strcpy(req.arg.login.nick, m_nick.c_str());
				strcpy(req.arg.login.email, m_email.c_str());
				strcpy(req.arg.login.password, m_pass.c_str());
				req.arg.login.hasFirewall = true;
				TheGameSpyBuddyMessageQueue->addRequest( req );
				return;
			}
			PeerResponse resp;
			resp.peerResponseType = PeerResponse::PEERRESPONSE_DISCONNECT;
			resp.reason = DISCONNECT_COULDNOTCONNECT;
			switch (m_lastErrorCode)
			{
			case GP_LOGIN_TIMEOUT:
				resp.reason = DISCONNECT_GP_LOGIN_TIMEOUT;
				break;
			case GP_LOGIN_BAD_NICK:
				resp.reason = DISCONNECT_GP_LOGIN_BAD_NICK;
				break;
			case GP_LOGIN_BAD_EMAIL:
				resp.reason = DISCONNECT_GP_LOGIN_BAD_EMAIL;
				break;
			case GP_LOGIN_BAD_PASSWORD:
				resp.reason = DISCONNECT_GP_LOGIN_BAD_PASSWORD;
				break;
			case GP_LOGIN_BAD_PROFILE:
				resp.reason = DISCONNECT_GP_LOGIN_BAD_PROFILE;
				break;
			case GP_LOGIN_PROFILE_DELETED:
				resp.reason = DISCONNECT_GP_LOGIN_PROFILE_DELETED;
				break;
			case GP_LOGIN_CONNECTION_FAILED:
				resp.reason = DISCONNECT_GP_LOGIN_CONNECTION_FAILED;
				break;
			case GP_LOGIN_SERVER_AUTH_FAILED:
				resp.reason = DISCONNECT_GP_LOGIN_SERVER_AUTH_FAILED;
				break;
			case GP_NEWUSER_BAD_NICK:
				resp.reason = DISCONNECT_GP_NEWUSER_BAD_NICK;
				break;
			case GP_NEWUSER_BAD_PASSWORD:
				resp.reason = DISCONNECT_GP_NEWUSER_BAD_PASSWORD;
				break;
			case GP_NEWPROFILE_BAD_NICK:
				resp.reason = DISCONNECT_GP_NEWPROFILE_BAD_NICK;
				break;
			case GP_NEWPROFILE_BAD_OLD_NICK:
				resp.reason = DISCONNECT_GP_NEWPROFILE_BAD_OLD_NICK;
				break;
			}
			TheGameSpyPeerMessageQueue->addResponse(resp);

			BuddyResponse response;
			response.buddyResponseType = BuddyResponse::BUDDYRESPONSE_DISCONNECT;
			response.result = GP_SERVER_ERROR;
			response.errorCode = GP_LOGIN_CONNECTION_FAILED;
			response.fatal = GP_FATAL;
			TheGameSpyBuddyMessageQueue->addResponse(response);
		}
	}
	m_isConnecting = false;
}
