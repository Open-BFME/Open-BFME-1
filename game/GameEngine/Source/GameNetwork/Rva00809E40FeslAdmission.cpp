// Retail 0x00809E40: FESL game-browser admission and request.
// cl: /O2 /GX- /GS

#include <new>

char *__cdecl ji_009f70ba( char *destination, const char *source,
	unsigned int count );

class Rva007E86B0Base
{
public:
	Rva007E86B0Base();
	virtual ~Rva007E86B0Base();

	int m_field04;
};

class BfmeC994 : public Rva007E86B0Base
{
public:
	BfmeC994( char *buffer, int capacity );
	void addInt( const char *key, int value );
	void addString( const char *key, const char *value );

	int m_field08;
	int m_field0c;
	char m_pad10[ 0x0c ];
	int m_category;
	int m_field20;
	char m_pad24[ 0x0c ];
	char m_tail30;
};

class Rva007E8810Message
{
public:
	int getInt( const char *key, int defaultValue );
	bool getString( const char *key, char *out, int capacity );

	int m_field00;
	int m_field04;
	int m_field08;
	int m_field0c;
	char m_pad10[ 0x0c ];
	int m_category;
};



class Rva00802680Owner
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual int getIndex();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual void v20();
};

class Rva00802040Owner
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual int rva00801460();
	Rva00802680Owner *findFree();
};

class Rva008038F0Sender
{
public:
	void send( BfmeC994 *message );
};

class Rva00809E40Record;

class Rva00808920LanGame
{
public:
	int m_state;
	int m_maxPlayers;
	Rva00809E40Record **m_players;
};

class SnapshotDupReplica
{
public:
	SnapshotDupReplica();
	virtual void crc();
	virtual void xfer();
	virtual void loadPostProcess();
};

class Energy : public SnapshotDupReplica
{
public:
	Energy();

	void *m_owner;
	int m_energyProduction;
	int m_energyConsumption;
	int m_powerSabotagedTillFrame;
};

class Rva00809E40Record : public Energy
{
public:
	int m_field14;
	char m_field18[ 0x20 ];
};

struct Rva00809E40State
{
	char m_pad00[ 0x2d8 ];
	Rva00802040Owner *m_manager;
};

class Rva00809E40Owner
{
public:
	void rva00809E40( Rva007E8810Message *input );

	char m_pad00[ 4 ];
	Rva008038F0Sender *m_sender;
	Rva00809E40State *m_state;
	char m_pad0c[ 4 ];
	void *m_routeOwner;
	char m_pad14[ 0x44 ];
	Rva00808920LanGame *m_game;
};

struct Rva007EB810Diag
{
	virtual void v00();
	virtual void report( const char *text );
	virtual void v08();
	virtual void fail( const char *expression, const char *file, int line );
};

Rva007EB810Diag *Rva007EB810Get();
void *Rva007F93E0( void *message, void *route, void *owner );
extern const char g_feslTransactionIdKey[4];

// Named globals behind the former image-address literals. The three with a
// recorded identity keep it (targets/game/reverse/dir32_addresses.csv); the
// rest have none, so they take the honest address-derived name.
extern int g_bfmeKeyDVHD;			// 0x0112B588
extern "C" char bfmeInfoDFI[];		// 0x0112B554 (aliases bfmeInfoDFJ)
extern void *g_Va0112C7C0;			// route slot handed to Rva007F93E0
extern const char g_Va010F91BC[];
extern const char g_Va01102DE0[];
// ?g_0112B568@@3QBDB: retail 0x0112B568 matches recorded owner ?g_0112B568@@3PADA
extern char g_0112B568[];
extern const char g_Va0112B590[];
extern const char g_Va0112C878[];
extern const char g_Va0112C7D8[];
extern const char g_Va0112C88C[];
extern const char g_Va0112C89C[];
extern const char g_Va0112C8A0[];
extern const char g_Va0112C8B4[];
extern const char g_Va0112C8B8[];

class Gen007F0130
{
public:
	static void *operator new( unsigned int size );
};

void Rva00809E40Owner::rva00809E40( Rva007E8810Message *input )
{
	char buffer[ 0x40 ];
	BfmeC994 message( buffer, 0x40 );
	message.m_category = input->m_category;
	void *value = (void *)( long )input->getInt(
		(const char *)const_cast<char *>(g_feslTransactionIdKey), -1 );
	if( value != (void *)-1 )
		message.addInt( (const char *)const_cast<char *>(g_feslTransactionIdKey), (int)( long )value );

	message.m_field04 = input->m_field04;
	message.m_field08 = input->m_field08;
	message.m_field0c = input->m_field0c;

	Rva00802040Owner *manager = m_state->m_manager;
	if( manager == 0 )
	{
		message.m_field20 = 'ngam';
		Rva007F93E0( &message, (void *)&g_Va0112C7C0, m_routeOwner );
		return;
	}

	Rva00802680Owner *slot = manager->findFree();
	if( slot == 0 )
	{
		Rva007EB810Get()->report( g_Va0112C8B8 );
		message.m_field20 = 'jden';
		message.addString( (const char *)&g_bfmeKeyDVHD, g_Va0112C8B4 );
		Rva007F93E0( &message, (void *)&g_Va0112C7C0, m_routeOwner );
		return;
	}
	if( manager->rva00801460() != 0 )
	{
		Rva007EB810Get()->report( g_Va0112C8A0 );
		message.m_field20 = 'jden';
		message.addString( (const char *)&g_bfmeKeyDVHD, g_Va0112C89C );
		Rva007F93E0( &message, (void *)&g_Va0112C7C0, m_routeOwner );
		return;
	}

	int index = slot->getIndex();
	if( m_game == 0 )
		Rva007EB810Get()->fail(
			g_Va0112C88C,
			g_Va0112C7D8,
			0x307 );
	Rva00809E40Record **players = m_game->m_players;
	if( players[ index ] != 0 )
		Rva007EB810Get()->fail(
			g_Va0112C878,
			g_Va0112C7D8,
			0x309 );

	void *raw = Gen007F0130::operator new( 0x38 );
	Rva00809E40Record *record = raw != 0
		? reinterpret_cast< Rva00809E40Record * >( new( raw ) Energy )
		: (Rva00809E40Record *)0;
	players[ index ] = record;
	record->m_owner = (void *)( long )input->m_field04;
	record->m_energyProduction = input->m_field08;
	record->m_energyConsumption = input->m_field0c;
	int state = m_game->m_state;
	++m_game->m_state;
	record->m_powerSabotagedTillFrame = state;
	record->m_field14 = reinterpret_cast< Rva007E8810Message * >( input )->getInt(
		g_0112B568, 0 );
	Rva007F93E0( &message, (void *)&g_Va0112C7C0, m_routeOwner );

	{
		char first[ 0x20 ];
		input->getString( g_Va010F91BC, first, 0x20 );
		{
			char second[ 0x20 ];
			input->getString( g_Va01102DE0, second, 0x20 );
			ji_009f70ba( record->m_field18, second, 0x20 );
		}

		BfmeC994 request( buffer, 0x40 );
		request.m_category = 'EGRQ';
		request.addString( g_Va010F91BC, first );
		request.addInt( bfmeInfoDFI, record->m_powerSabotagedTillFrame );
		request.addString( g_Va0112B590, "ticket" );
		m_sender->send( &request );
	}
}

// Retail 0x00808C60 (25 B): forward one message on the admission route. Reads
// the route owner at +0x10 and sends the caller's message through Rva007F93E0
// with the same &g_Va0112C7C0 route global this TU already uses.
// Identity of the owning forwarder is not recovered, so the name is
// address-derived.
class Rva00808C60Owner
{
public:
	void rva00808C60( void *message );
	char m_pad00[ 0x10 ];
	void *m_routeOwner;
};

void Rva00808C60Owner::rva00808C60( void *message )
{
	Rva007F93E0( message, (void *)&g_Va0112C7C0, m_routeOwner );
}

// @?rva00808C60@Rva00808C60Owner@@QAEXPAX@Z 0x00808C60

// The four FESL message field accessors this unit calls are out-of-line members
// of Rva007E8810Message that no unit defines, while the ledger already rows a
// matched body at each of their pinned addresses. symbols.csv pins the call
// spellings here to those addresses, so each alias names the body retail runs:
//   addInt   0x007E88D0  44 B  ?bfmeGoCIB@BfmeThingCIB@@QAEXPAX0@Z   (Common/BfmeConv606.cpp)
//   getInt   0x007E8900  45 B  ?bfmeGoRF@BfmeThingRF@@QAEPAXPAX0@Z     (Common/BfmeConv908.cpp)
//   getString 0x007E8A80 57 B  ?bfmeGoUPB@BfmeThingUPB@@QAEDPAXPAD0@Z  (Common/BfmeConv1339.cpp)
#pragma comment(linker, "/alternatename:?addInt@BfmeC994@@QAEXPBDH@Z=?bfmeGoCIB@BfmeThingCIB@@QAEXPAX0@Z")
#pragma comment(linker, "/alternatename:?getInt@Rva007E8810Message@@QAEHPBDH@Z=?bfmeGoRF@BfmeThingRF@@QAEPAXPAX0@Z")
#pragma comment(linker, "/alternatename:?getString@Rva007E8810Message@@QAE_NPBDPADH@Z=?bfmeGoUPB@BfmeThingUPB@@QAEDPAXPAD0@Z")

// The spellings this unit calls are pinned by symbols.csv to bodies the ledger
// already matches, so each alias names the body retail runs at that address:
//   ?ji_009f70ba@@YAPADPADPBDI@Z
//     -> ?ji_009f70ba@@YAXXZ (0x009F70BA, 6 B, game/gen_small/imports_000.cpp)
#pragma comment(linker, "/alternatename:?ji_009f70ba@@YAPADPADPBDI@Z=?ji_009f70ba@@YAXXZ")
