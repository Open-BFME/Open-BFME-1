// cl: /GX- /GS
// jabba gamebrowserdemangler.cpp connect-reply @ 0x00800780 (174B).
// Matches pending TID at +0xC8; pulls ADDR/PORT, parses dotted-quad, sink notify.

class Rva007E8810Message
{
public:
	int getInt( const char *key, int defaultValue );                 // 0x007E8900
	bool getString( const char *key, char *dest, int destSize );     // 0x007E8A80
};

class Rva7F4CC0Child
{
public:
	Rva7F4CC0Child();                                                // 0x007E86B0
	virtual void v0();
	int m_04;
};

class Gen_007e86c0
{
public:
	void m();
};

extern "C" int __identifier("??_7Rva00808CB0LanGameEntry@@6B@");
#define vftable_011296B0 __identifier("??_7Rva00808CB0LanGameEntry@@6B@")
// Retail VA 0x011296B0 is the pinned ??_7Rva00808CB0LanGameEntry@@6B@
// (slot zero the deleting destructor 0x007E8E70); bind the stand-in to it.
#pragma comment(linker, "/alternatename:?vftable_011296B0@@3HA=??_7Rva00808CB0LanGameEntry@@6B@")

class Rva00800780Addr : public Rva7F4CC0Child
{
public:
	Rva00800780Addr()
	{
		*(int *)this = (int)&vftable_011296B0;
		m_08 = 0;
		m_0C = 0;
		*(int *)( (char *)this + 4 ) = 0;
	}
	void parse( const char *str, int extra );                        // 0x007E86D0

	void *m_08;
	void *m_0C;
};

struct Rva00800780Sink
{
	virtual void v0();
	virtual void notify( int status, Rva00800780Addr *addr, int cookie );
};

class Rva00800780Owner
{
public:
	void onConnectReply( Rva007E8810Message *msg );

	void *m_00;
	void *m_04;
	void *m_08;
	Rva00800780Sink *m_sink;
	char m_10[0xB8];
	int m_c8;
	int m_cc;
	int m_d0;
};

void Rva00800780Owner::onConnectReply( Rva007E8810Message *msg )
{
	if( msg->getInt( "TID", 0 ) != m_c8 )
		return;

	m_c8 = 0;
	Rva00800780Addr addr;
	char buf[0x20];
	msg->getString( "ADDR", buf, 0x20 );
	int port = msg->getInt( "PORT", 0 );
	addr.parse( buf, port );
	m_sink->notify( 0, &addr, m_d0 );
	((Gen_007e86c0 *)&addr)->m();
}

// Retail 0x00800830 (unreferenced, after int3 padding, directly after the
// connect reply above): forward one message through the pinned FESL notify
// triple at 0x007F93E0 with the "->D" route and the dword at this+0x10, the
// call shape Y4FeslEcnlNotify.cpp ends with ("->L" there). Address-derived names.
void *Rva007F93E0( void *message, void *route, void *owner );

class Rva00800830Owner
{
public:
	void send( void *message );

	char m_gap00[ 0x10 ];
	void *m_field10;
};

void Rva00800830Owner::send( void *message )
{
	Rva007F93E0( message, "->D", m_field10 );
}

// The four FESL message field accessors this unit calls are out-of-line members
// of Rva007E8810Message that no unit defines, while the ledger already rows a
// matched body at each of their pinned addresses. symbols.csv pins the call
// spellings here to those addresses, so each alias names the body retail runs:
//   getInt   0x007E8900  45 B  ?bfmeGoRF@BfmeThingRF@@QAEPAXPAX0@Z     (Common/BfmeConv908.cpp)
//   getString 0x007E8A80 57 B  ?bfmeGoUPB@BfmeThingUPB@@QAEDPAXPAD0@Z  (Common/BfmeConv1339.cpp)
#pragma comment(linker, "/alternatename:?getInt@Rva007E8810Message@@QAEHPBDH@Z=?bfmeGoRF@BfmeThingRF@@QAEPAXPAX0@Z")
#pragma comment(linker, "/alternatename:?getString@Rva007E8810Message@@QAE_NPBDPADH@Z=?bfmeGoUPB@BfmeThingUPB@@QAEDPAXPAD0@Z")

// The spellings this unit calls are pinned by symbols.csv to bodies the ledger
// already matches, so each alias names the body retail runs at that address:
//   ?parse@Rva00800780Addr@@QAEXPBDH@Z
//     -> ?parse@Rva007E8760Addr@@QAEXPBDH@Z (0x007E86D0, 92 B, GameNetwork/Y2FeslAddressFormat.cpp)
//   ??0Rva7F4CC0Child@@QAE@XZ
//     -> ??0SnapshotDupReplica@@QAE@XZ (0x007E86B0, 16 B, Common/System/SnapshotEnergyDupThunk.cpp)
#pragma comment(linker, "/alternatename:?parse@Rva00800780Addr@@QAEXPBDH@Z=?parse@Rva007E8760Addr@@QAEXPBDH@Z")
#pragma comment(linker, "/alternatename:??0Rva7F4CC0Child@@QAE@XZ=??0SnapshotDupReplica@@QAE@XZ")
