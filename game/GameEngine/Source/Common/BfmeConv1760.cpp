class BfmeEntryBV
{
public:
	unsigned char m_bfmeHeadBV[8];
	void *m_bfmeKeyBV;
	int m_bfmeKindBV;
	unsigned short m_bfmeIdBV;
	unsigned char m_bfmePadBV[2];
	int m_bfmeTagBV;
};

class BfmeNodeBV
{
public:
	BfmeEntryBV *m_bfmeEntryBV;
	BfmeNodeBV *m_bfmeNextBV;
};

enum NetCommandType
{
	NETCOMMANDTYPE_UNKNOWN = 0,
	NETCOMMANDTYPE_ACKBOTH,
	NETCOMMANDTYPE_ACKSTAGE1,
	NETCOMMANDTYPE_FRAMEINFO,
	NETCOMMANDTYPE_GAMECOMMAND,
	NETCOMMANDTYPE_REQUEST_GAMESPY_STATS_AUTHKEY,
	NETCOMMANDTYPE_GAMESPY_STATS_AUTHKEY,
	NETCOMMANDTYPE_REQUESTPLAYERLEAVE,
	NETCOMMANDTYPE_INFORMPLAYERLEAVEFRAME,
	NETCOMMANDTYPE_REQUESTFRAMEDATA,
	NETCOMMANDTYPE_PLAYERLEAVE,
	NETCOMMANDTYPE_DESTROYPLAYER,
	NETCOMMANDTYPE_KEEPALIVE,
	NETCOMMANDTYPE_DISCONNECTCHAT,
	NETCOMMANDTYPE_CHAT,
	NETCOMMANDTYPE_PROGRESS,
	NETCOMMANDTYPE_LOADCOMPLETE,
	NETCOMMANDTYPE_TIMEOUTSTART,
	NETCOMMANDTYPE_WRAPPER,
	NETCOMMANDTYPE_FILE,
	NETCOMMANDTYPE_FILEANNOUNCE,
	NETCOMMANDTYPE_FILEPROGRESS,
	NETCOMMANDTYPE_UNUSED22,
	NETCOMMANDTYPE_UNUSED23,
	NETCOMMANDTYPE_DISCONNECTKEEPALIVE,
	NETCOMMANDTYPE_DISCONNECTPLAYER,
	NETCOMMANDTYPE_DISCONNECTVOTE,
	NETCOMMANDTYPE_DISCONNECTFRAME,
	NETCOMMANDTYPE_DISCONNECTSCREENOFF
};

int DoesCommandRequireACommandID(NetCommandType type);

class BfmeOwnBV
{
public:
	BfmeNodeBV *bfmeFindBV(unsigned short id, unsigned char kind, void *key);

	unsigned char m_bfmeHeadBV[4];
	BfmeNodeBV *m_bfmeListBV;
};

BfmeNodeBV *BfmeOwnBV::bfmeFindBV(unsigned short id, unsigned char kind, void *key)
{
	for (BfmeNodeBV *node = m_bfmeListBV; node != 0; node = node->m_bfmeNextBV)
	{
		int tag = node->m_bfmeEntryBV->m_bfmeTagBV;

		if (!(char)DoesCommandRequireACommandID((NetCommandType)tag))
			continue;

		if (node->m_bfmeEntryBV->m_bfmeIdBV != id)
			continue;

		if (node->m_bfmeEntryBV->m_bfmeKindBV != kind)
			continue;

		if (node->m_bfmeEntryBV->m_bfmeKeyBV == key)
			return node;
	}

	return 0;
}

// ---- names the disconnect code calls ----------------------------------------
//
// DisconnectManager.cpp and native_connection_timing.cpp reach these bodies
// under other class names or with another return type. Each definition jumps to
// the body retail's call reaches.

class ConnectionManager;
class NetCommandRef;
class MatchedBodyView {};
extern "C" void __identifier( "?isPlayerSlotActive@BFMEConnectionManager@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?isPlayerInGame@BFMEConnectionManager@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?isPlayerConnectedDefaultTimeout@BFMEConnectionManager@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?isPlayerInGame@DisconnectManager@@IAE_NHPAVConnectionManager@@@Z" )() throw( ... );
extern "C" void __identifier( "?getSlot@NetDisconnectVoteCommandMsg@@QAEEXZ" )() throw( ... );
extern "C" void __identifier( "?getVoteFrame@NetDisconnectVoteCommandMsg@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeFindBV@BfmeOwnBV@@QAEPAVBfmeNodeBV@@GEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?_bfme_updateScreen@DisconnectMenu@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?ShowDisconnectWindow@@YAXXZ" )() throw( ... );

class BFMEConnectionManager
{
public:
	bool isPlayerSlotActive( int slot );
	bool isPlayerInGame( int slot );
};

class BfmeSlotStateConnectionManager
{
public:
	bool _bfme_slotStateInRange( int slot );
	bool _bfme_slotIsLocalOrLive( int slot );
};

class BfmeDisconnectRoster
{
public:
	bool isPlayerInGame( int slot, ConnectionManager *conMgr );
};

class BfmeDisconnectVoteMsg
{
public:
	unsigned char getSlot();
	unsigned int getVoteFrame();
};

class NetCommandList
{
public:
	NetCommandRef *findMessage( unsigned short id, unsigned char player, unsigned int frame );
};

// ?isPlayerSlotActive@BFMEConnectionManager@@QAE_NH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool BFMEConnectionManager::isPlayerSlotActive( int slot )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( int ); } call;
	call.symbol = &__identifier( "?isPlayerSlotActive@BFMEConnectionManager@@QAEHH@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( slot );
}

// ?isPlayerInGame@BFMEConnectionManager@@QAE_NH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool BFMEConnectionManager::isPlayerInGame( int slot )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( int ); } call;
	call.symbol = &__identifier( "?isPlayerInGame@BFMEConnectionManager@@QAEHH@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( slot );
}

// ?_bfme_slotStateInRange@BfmeSlotStateConnectionManager@@QAE_NH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool BfmeSlotStateConnectionManager::_bfme_slotStateInRange( int slot )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( int ); } call;
	call.symbol = &__identifier( "?isPlayerSlotActive@BFMEConnectionManager@@QAEHH@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( slot );
}

// Retail's call goes through the ILT at 0x0001F136.
// ?_bfme_slotIsLocalOrLive@BfmeSlotStateConnectionManager@@QAE_NH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool BfmeSlotStateConnectionManager::_bfme_slotIsLocalOrLive( int slot )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( int ); } call;
	call.symbol = &__identifier( "?isPlayerConnectedDefaultTimeout@BFMEConnectionManager@@QAE_NH@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( slot );
}

// ?isPlayerInGame@BfmeDisconnectRoster@@QAE_NHPAVConnectionManager@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
bool BfmeDisconnectRoster::isPlayerInGame( int slot, ConnectionManager *conMgr )
{
	union { void ( *symbol )(); bool ( MatchedBodyView::*member )( int, ConnectionManager * ); } call;
	call.symbol = &__identifier( "?isPlayerInGame@DisconnectManager@@IAE_NHPAVConnectionManager@@@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( slot, conMgr );
}

// ?getSlot@BfmeDisconnectVoteMsg@@QAEEXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
unsigned char BfmeDisconnectVoteMsg::getSlot()
{
	union { void ( *symbol )(); unsigned char ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "?getSlot@NetDisconnectVoteCommandMsg@@QAEEXZ" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}

// ?getVoteFrame@BfmeDisconnectVoteMsg@@QAEIXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
unsigned int BfmeDisconnectVoteMsg::getVoteFrame()
{
	union { void ( *symbol )(); unsigned int ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "?getVoteFrame@NetDisconnectVoteCommandMsg@@QAEIXZ" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}

// ?findMessage@NetCommandList@@QAEPAVNetCommandRef@@GEI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
NetCommandRef *NetCommandList::findMessage( unsigned short id, unsigned char player, unsigned int frame )
{
	union { void ( *symbol )(); NetCommandRef *( MatchedBodyView::*member )( unsigned short, unsigned char, unsigned int ); } call;
	call.symbol = &__identifier( "?bfmeFindBV@BfmeOwnBV@@QAEPAVBfmeNodeBV@@GEPAX@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( id, player, frame );
}

// ?bfmeUpdateDisconnectScreen@@YAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
void bfmeUpdateDisconnectScreen()
{
	__identifier( "?_bfme_updateScreen@DisconnectMenu@@QAEXXZ" )();
}

// ?bfmeShowDisconnectScreen@@YAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
void bfmeShowDisconnectScreen()
{
	__identifier( "?ShowDisconnectWindow@@YAXXZ" )();
}
