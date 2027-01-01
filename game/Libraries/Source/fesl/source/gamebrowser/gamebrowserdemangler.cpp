// cl: /GX- /GS
// EA's path from fesl on: the game's asserts and WorldBuilder name
// \views\feslbuild_main\jabba\fesl\source\gamebrowser\gamebrowserdemangler.cpp. FESL was built apart
// from the game, and nothing says where it stood beside LOTR\Code; Libraries/Source/fesl is this
// repo's choice. See targets/game/reverse/identity_evidence/fesl-gamebrowserdemangler.md.
//
// The asserts also give AddressInternet, GetType, mGameBrowser and mNumProbes. Names with an address
// are not proven. The functions stand in retail's order, 0x008006C0..0x00801040.
//
// The object asks EA's demangler server how the player's address looks from outside (ECHO), and
// pings the addresses of other players (PROB).

#include <string.h>

#define FESL_FILE "\\views\\feslbuild_main\\jabba\\fesl\\source\\gamebrowser\\gamebrowserdemangler.cpp"
#define FESL_ASSERT( expression, line ) \
	do { if( !( expression ) ) Rva007EB810Get()->fail( #expression, FESL_FILE, line ); } while( 0 )

struct Rva007EB810Diag
{
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void fail( const char *expression, const char *file, int line );
};
extern Rva007EB810Diag *Rva007EB810Get();

struct Rva007E9B70Obj
{
	virtual void v00();
	virtual void v04();
	virtual unsigned int tick();
};
extern Rva007E9B70Obj *Rva007E9B70Get();

// The address and message functions stand in other files, under the ledger's names.
class Rva7F4CC0Child
{
public:
	Rva7F4CC0Child();			// 0x007E86B0
	virtual void v0();
	int m_type;
};
class Gen_007e86c0 { public: void m(); };
class BfmeThingRF { public: void *bfmeGoRF( void *key, void *defaultValue ); };
class BfmeThingUPB { public: char bfmeGoUPB( void *key, char *dest, void *destSize ); };
class BfmeThingCIB { public: void bfmeGoCIB( void *key, void *value ) throw(); };
class Gen007F0170 { public: static void operator delete( void *block ); };
struct Rva00800E50Header;
void *Rva007F93E0( void *message, void *route, void *owner ) throw();
void __cdecl Rva007F91D0( Rva00800E50Header *header, const char *direction );

extern "C" int __identifier( "??_7Rva00808CB0LanGameEntry@@6B@" );
extern "C" int __identifier( "??_7Rva00803080@@6B@" );

extern const char g_feslTransactionIdKey[4] = "TID";
extern const char g_feslTypeKey[5] = "TYPE";

enum AddressType
{
	AddressInternet = 0
};

class __declspec( novtable ) Rva007E8760Addr : public Rva7F4CC0Child
{
public:
	Rva007E8760Addr()
	{
		*(int *)this = (int)&__identifier( "??_7Rva00808CB0LanGameEntry@@6B@" );
		m_08 = 0;
		m_0c = 0;
		m_type = 0;
	}
	~Rva007E8760Addr() { ( (Gen_007e86c0 *)this )->m(); }
	Rva007E8760Addr &operator=( const Rva007E8760Addr &that )
	{
		m_type = that.m_type;
		m_08 = that.m_08;
		m_0c = that.m_0c;
		return *this;
	}

	AddressType GetType() const { return (AddressType)m_type; }
	void parse( const char *text, int port );	// 0x007E86D0

	int m_08;
	int m_0c;
};

class BfmeC994
{
public:
	BfmeC994( char *buffer, int capacity ) throw();			// 0x007E8850
	void addString( const char *key, const char *value ) throw();	// 0x007E8A10
	void addInt( const char *key, int value ) { ( (BfmeThingCIB *)this )->bfmeGoCIB( (void *)key, (void *)value ); }

	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	char m_pad10[0x0c];
	unsigned int m_type;
	int m_20;
	char m_pad24[0x0c];
	char m_ready;
	char m_pad31[3];
};

class Rva007E8810
{
public:
	Rva007E8810();				// 0x007E8810

	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	unsigned int m_type;
	int m_20;
	int m_24;
	int m_28;
	int m_2c;
	char m_30;
};

class Rva007E8810Message : public Rva007E8810
{
public:
	Rva007E8810Message() {}
	~Rva007E8810Message();			// 0x007E86C0
	int getInt( const char *key, int defaultValue ) { return (int)( (BfmeThingRF *)this )->bfmeGoRF( (void *)key, (void *)defaultValue ); }
	void getString( const char *key, char *dest, int destSize ) { ( (BfmeThingUPB *)this )->bfmeGoUPB( (void *)key, dest, (void *)destSize ); }
};

struct Rva00800E50Header
{
	unsigned int m_type;
	int m_04;
	int m_08;
	int m_0c;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
	int m_20;
};

// One outstanding probe. An id of zero marks a free slot.
struct Rva00800920Slot
{
	Rva00800920Slot() { clear(); }
	void clear();

	int m_id;				// +0x00
	int m_tries;				// +0x04
	unsigned char m_flag;			// +0x08
	int m_cookie;				// +0x0c
	Rva007E8760Addr m_addr;			// +0x10
	int m_nextTime;				// +0x20
};

inline void Rva00800920Slot::clear()
{
	m_id = 0;
	m_tries = 0;
	m_cookie = 0;
	m_nextTime = 0;
	m_flag = 0;
}

struct Rva00800920Listener
{
	virtual void onProbe( int result, int cookie );
	virtual void onConnect( int result, Rva007E8760Addr *addr, int cookie );
};

struct Rva00800920Transport
{
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void attach( void *self, int flag );
};

class Rva00803080;
class Rva007EAServiceList
{
public:
	void add( Rva00803080 *service );	// 0x007EA550

	char m_pad00[0x28c];
	int m_echoAddr[4];			// +0x28c
	char m_pad29c[4];
	Rva00800920Transport *m_transport;	// +0x2a0
};

struct Rva00800920Host
{
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual bool IsInternetConnected();

	char m_pad04[8];
	Rva007EAServiceList *m_hub;		// +0x0c
};

class __declspec( novtable ) Rva00800920Primary
{
public:
	virtual void rva00800850() = 0;
	virtual void rva00800860() = 0;
	virtual void rva00800870( int ) = 0;
	virtual void onDispatch( Rva00800E50Header *header ) = 0;
	virtual ~Rva00800920Primary() {}
};

// The service list calls it; its table is Rva00803080's.
class __declspec( novtable ) Rva00800920Sec
{
public:
	Rva00800920Sec() { *(int *)this = (int)&__identifier( "??_7Rva00803080@@6B@" ); }
	virtual void update( unsigned int now ) = 0;
};

class Rva00800920Owner : public Rva00800920Primary, public Rva00800920Sec
{
public:
	Rva00800920Owner( Rva00800920Host *gameBrowser );
	virtual ~Rva00800920Owner();
	static void operator delete( void *block, unsigned int size )
	{
		( (void ( __cdecl * )( void *, unsigned int ))&Gen007F0170::operator delete )( block, size );
	}

	virtual void rva00800850();
	virtual void rva00800860();
	virtual void rva00800870( int );
	virtual void onDispatch( Rva00800E50Header *header );
	virtual void update( unsigned int now );

	int connect( const char *name, const char *secret, int cookie );
	void onConnectReply( Rva007E8810Message *message );
	void send( void *message );
	Rva00800920Slot *find( int id );
	int rva00800a40( Rva007E8760Addr *addr, unsigned char flag, int cookie );
	void rva00800b30( Rva00800920Slot *slot );
	void rva00800bd0( int request, Rva007E8760Addr *addr, int id );
	void rva00800c80( Rva00800920Slot *slot );
	void rva00800ca0( Rva007E8810Message *message );
	void rva00800cd0( Rva007E8810Message *message );
	void notifyEcho();

private:
	Rva00800920Host *mGameBrowser;		// +0x08
	Rva00800920Listener *m_listener;	// +0x0c
	Rva00800920Transport *m_transport;	// +0x10
	bool m_busy;				// +0x14
	int m_nextId;				// +0x18
	char m_name[0x25];			// +0x1c
	char m_secret[0x80];			// +0x41
	unsigned int m_echoTime;		// +0xc4
	int m_echoId;				// +0xc8
	int m_echoTries;			// +0xcc
	int m_echoCookie;			// +0xd0
	Rva00800920Slot m_slots[8];		// +0xd4
	int mNumProbes;				// +0x1f4
};

int Rva00800920Owner::connect( const char *name, const char *secret, int cookie )
{
	if( m_busy )
	{
		m_listener->onConnect( 0, 0, cookie );
		return 0;
	}

	FESL_ASSERT( mGameBrowser->IsInternetConnected(), 0x73 );

	if( name )
	{
		strncpy( m_name, name, 0x25 );
		strncpy( m_secret, secret, 0x80 );
	}
	else
	{
		m_name[0] = 0;
		m_secret[0] = 0;
	}

	m_echoTime = Rva007E9B70Get()->tick();
	m_echoId = m_nextId;
	m_nextId = m_nextId + 1;
	m_echoCookie = cookie;
	m_echoTries = 0;
	return 0;
}

// The answer to an ECHO: the address the server saw.
void Rva00800920Owner::onConnectReply( Rva007E8810Message *message )
{
	if( message->getInt( "TID", 0 ) != m_echoId )
		return;

	m_echoId = 0;
	Rva007E8760Addr addr;
	char text[0x20];
	message->getString( "ADDR", text, 0x20 );
	int port = message->getInt( "PORT", 0 );
	addr.parse( text, port );
	m_listener->onConnect( 0, &addr, m_echoCookie );
}

void Rva00800920Owner::send( void *message )
{
	Rva007F93E0( message, "->D", m_transport );
}

void Rva00800920Owner::rva00800850()
{
}

void Rva00800920Owner::rva00800860()
{
}

void Rva00800920Owner::rva00800870( int )
{
}

Rva00800920Slot *Rva00800920Owner::find( int id )
{
	for( int i = 0; i < 8; ++i )
		if( m_slots[i].m_id == id )
			return &m_slots[i];
	return 0;
}

Rva00800920Owner::Rva00800920Owner( Rva00800920Host *gameBrowser )
{
	mGameBrowser = gameBrowser;
	m_listener = 0;
	m_busy = false;
	m_transport = gameBrowser->m_hub->m_transport;
	m_transport->attach( this, 1 );
	m_name[0] = 0;
	m_secret[0] = 0;
	m_nextId = 1;
	m_echoId = 0;
	m_echoTime = 0;
	m_echoTries = 0;
	mNumProbes = 0;
	gameBrowser->m_hub->add( (Rva00803080 *)static_cast<Rva00800920Sec *>( this ) );
}

Rva00800920Owner::~Rva00800920Owner()
{
	mGameBrowser = 0;
	m_listener = 0;
	m_transport = 0;
}

// Starts a probe of an address: takes a free slot and fills it.
int Rva00800920Owner::rva00800a40( Rva007E8760Addr *addr, unsigned char flag, int cookie )
{
	if( m_busy )
	{
		m_listener->onProbe( 0, cookie );
		return 0;
	}

	FESL_ASSERT( addr->GetType() == AddressInternet, 0x4d );

	Rva00800920Slot *slot = find( 0 );
	if( !slot )
	{
		FESL_ASSERT( false, 0x54 );
		m_listener->onProbe( -0x65, cookie );
	}

	slot->m_id = m_nextId++;
	slot->m_tries = 0;
	slot->m_cookie = cookie;
	slot->m_addr = *addr;
	slot->m_nextTime = 0;
	slot->m_flag = flag;
	++mNumProbes;
	return 0;
}

// Ends a probe: frees its slot.
void Rva00800920Owner::rva00800b30( Rva00800920Slot *slot )
{
	slot->clear();
	--mNumProbes;
	FESL_ASSERT( mNumProbes >= 0, 0x147 );
}

// Sends a PROB message, as a request or as the answer to one.
void Rva00800920Owner::rva00800bd0( int request, Rva007E8760Addr *addr, int id )
{
	char buffer[0x20];
	char isRequest = (char)request;
	BfmeC994 message( buffer, 0x20 );
	int type = addr->m_type;
	int ip = addr->m_08;
	int port = addr->m_0c;
	message.m_04 = type;
	message.m_08 = ip;
	message.m_0c = port;
	message.m_type = 'PROB';
	message.m_20 = isRequest ? (int)0xc0000000 : 0;
	message.addInt( g_feslTransactionIdKey, id );
	message.addInt( g_feslTypeKey, 1 );
	Rva007F93E0( &message, "->D", m_transport );
	( (Gen_007e86c0 *)&message )->m();
}

void Rva00800920Owner::rva00800c80( Rva00800920Slot *slot )
{
	rva00800bd0( 1, &slot->m_addr, slot->m_id );
}

// Answers another player's probe.
void Rva00800920Owner::rva00800ca0( Rva007E8810Message *message )
{
	rva00800bd0( 0, (Rva007E8760Addr *)message, message->getInt( g_feslTransactionIdKey, 0 ) );
}

// The answer to one of our probes.
void Rva00800920Owner::rva00800cd0( Rva007E8810Message *message )
{
	Rva00800920Slot *slot = find( message->getInt( "TID", 0 ) );
	if( slot )
	{
		m_listener->onProbe( 0, slot->m_cookie );
		rva00800b30( slot );
	}
}

// Sends the ECHO message connect() asked for.
void Rva00800920Owner::notifyEcho()
{
	char buffer[0x100];
	BfmeC994 message( buffer, sizeof( buffer ) );

	int *addr = mGameBrowser->m_hub->m_echoAddr;
	message.m_04 = addr[1];
	message.m_08 = addr[2];
	message.m_0c = addr[3];
	message.m_type = 'ECHO';
	message.m_20 = 0;
	message.m_ready = 1;
	message.addInt( g_feslTransactionIdKey, m_echoId );
	message.addInt( g_feslTypeKey, 1 );
	if( m_name[0] )
	{
		message.addString( "UGID", m_name );
		message.addString( "SECRET", m_secret );
	}
	Rva007F93E0( &message, "->D", m_transport );
	( (Gen_007e86c0 *)&message )->m();
}

// A message came in.
void Rva00800920Owner::onDispatch( Rva00800E50Header *header )
{
	int flags = header->m_04;
	char request;
	if( ( flags & 0x80000000 ) && ( flags & 0x40000000 ) )
		request = 1;
	else
		request = 0;

	Rva007F91D0( header, "<-D" );

	Rva007E8810Message message;
	int m0c = header->m_0c;
	int m08 = header->m_08;
	int m04 = header->m_04;
	message.m_10 = m08;
	int m18 = header->m_18;
	message.m_14 = m0c;
	unsigned int type = header->m_type;
	message.m_20 = m04;
	int m1c = header->m_1c;
	message.m_04 = m18;
	int m20 = header->m_20;
	message.m_type = type;
	message.m_08 = m1c;
	message.m_0c = m20;

	if( type != 'ECHO' )
	{
		if( type == 'PROB' )
		{
			if( request )
				rva00800bd0( 0, (Rva007E8760Addr *)&message, message.getInt( "TID", 0 ) );
			else
				rva00800cd0( &message );
		}
	}
	else
	{
		onConnectReply( &message );
	}
}

// Repeats what has had no answer for 200 ms, and gives up after some tries.
void Rva00800920Owner::update( unsigned int now )
{
	if( m_echoId != 0 && now > m_echoTime )
	{
		if( ++m_echoTries > 4 )
			m_echoId = 0;
		else
		{
			m_echoTime = now + 200;
			notifyEcho();
		}
	}

	if( mNumProbes != 0 )
	{
		for( int i = 0; i < 8; ++i )
		{
			Rva00800920Slot *slot = &m_slots[i];
			if( slot->m_id != 0 && now > (unsigned int)slot->m_nextTime )
			{
				if( ++slot->m_tries > ( slot->m_flag ? 20 : 4 ) )
				{
					m_listener->onProbe( -0x66, slot->m_cookie );
					rva00800b30( slot );
				}
				else
				{
					slot->m_nextTime = now + 200;
					rva00800c80( slot );
				}
			}
		}
	}
}
