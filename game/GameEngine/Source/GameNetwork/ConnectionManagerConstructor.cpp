// cl: /DNDEBUG /MD /GX /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline
// stlport
#include <stl/_config.h>
#undef _STLP_DEFAULT_CONSTRUCTOR_BUG
#include <map>
#include "StringInline.h"

void __cdecl operator delete(void *) throw();

class Transport
{
public:
	void reset();
	~Transport() { reset(); }
};

// Keep the one-pointer member layout while making its null initialization an
// explicit subobject construction. VC7.1 then emits the transport store before
// materializing m_localSlot's -1, matching retail's adjacent stores.
class TransportPointer00669630
{
public:
	Transport *value;
	TransportPointer00669630() : value(0) {}
	operator Transport *() const { return value; }
};

class NetCommandList { public: virtual ~NetCommandList(); };
class NetCommandWrapperList { public: virtual ~NetCommandWrapperList(); };
class FrameDataManager { public: virtual ~FrameDataManager(); };
class DisconnectManager { public: virtual ~DisconnectManager(); };

class Connection
{
public:
	~Connection() { delete m_netCommandList; }
	char unknown00[0x14];
	UnicodeString unknown14;
	NetCommandList *m_netCommandList;
};

// Zero Hour ConnectionManager.h:46-48.
typedef std::map<unsigned short, AsciiString> FileCommandMap;
typedef std::map<unsigned short, unsigned char> FileMaskMap;
typedef std::map<unsigned short, int> FileProgressMap;

#include <string.h>

struct CommandHistory00669630
{
	unsigned int words[0x800];
	CommandHistory00669630() { memset(words, 0, sizeof(words)); words[0] = 0; }
};

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@ConnectionManager@@QAEXXZ" )() throw( ... );	// Retail 0x00665350, slot 1.
class ConnectionManager
{
public:
	ConnectionManager();
	~ConnectionManager();
	virtual void init();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( reset, ConnectionManager, "?reset@ConnectionManager@@QAEXXZ" )
	virtual void update(bool isInGame, int phase);

	Connection *m_connections[8];
	CommandHistory00669630 unknown24[9];
	TransportPointer00669630 m_transport;
	int m_localSlot;
	unsigned int m_packetRouterSlot;
	unsigned int m_packetRouterFallback[8];
	unsigned int m_localAddr;
	unsigned short m_localPort;
	UnicodeString unknown12058;
	unsigned int unknown1205c;
	unsigned int unknown12060[8];
	unsigned int unknown12080[8];
	unsigned int unknown120a0[8];
	unsigned int unknown120c0[8];
	DisconnectManager *m_disconnectManager;
	FrameDataManager *m_frameData[8];
	NetCommandList *m_pendingCommands;
	NetCommandList *m_relayedCommands;
	NetCommandWrapperList *m_netCommandWrapperList;
	unsigned int unknown12110;
	bool unknown12114, unknown12115;
	FileCommandMap unknown12118;
	FileMaskMap unknown12124;
	FileProgressMap unknown12130[8];
};

ConnectionManager::ConnectionManager()
	: m_transport(), m_localSlot(-1), m_packetRouterSlot(0),
	  m_localAddr(0), m_localPort(0), unknown1205c(0),
	  m_disconnectManager(0), m_pendingCommands(0), m_relayedCommands(0), m_netCommandWrapperList(0),
	  unknown12110(0), unknown12114(false), unknown12115(true)
{
	for (int i = 0; i < 8; ++i)
	{
		m_connections[i] = 0;
		m_packetRouterFallback[i] = -1;
		m_frameData[i] = 0;
		unknown12060[i] = 0;
		unknown120a0[i] = 0;
		unknown120c0[i] = 0;
		unknown12080[i] = 0;
	}
}
