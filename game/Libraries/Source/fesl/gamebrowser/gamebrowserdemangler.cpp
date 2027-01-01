// cl: /GX- /GS
// EA's file: the asserts below name fesl\source\gamebrowser\gamebrowserdemangler.cpp, and so does
// WorldBuilder. They also give AddressInternet, GetType, mGameBrowser and mNumProbes. Names with an
// address are not proven. The unit's other functions still stand in GameEngine/Source/GameNetwork
// and GameEngine/Source/Common.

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

enum AddressType
{
	AddressInternet = 0
};

class Rva007E8760Addr
{
public:
	virtual void v00();
	AddressType GetType() const { return m_type; }
	Rva007E8760Addr &operator=( const Rva007E8760Addr &that )
	{
		m_type = that.m_type;
		m_08 = that.m_08;
		m_0c = that.m_0c;
		return *this;
	}

private:
	AddressType m_type;			// +0x04
	int m_08;
	int m_0c;
};

// One outstanding probe. An id of zero marks a free slot.
struct Rva00800920Slot
{
	// Retail also has this one out of line, at 0x008008C0.
	void clear()
	{
		m_id = 0;
		m_tries = 0;
		m_cookie = 0;
		m_nextTime = 0;
		m_flag = 0;
	}

	int m_id;				// +0x00
	int m_tries;				// +0x04
	unsigned char m_flag;			// +0x08
	int m_cookie;				// +0x0c
	Rva007E8760Addr m_addr;			// +0x10
	int m_nextTime;				// +0x20
};

struct Rva00800920Listener
{
	virtual void v00( int result, int cookie );
};

class Rva00800920Owner
{
public:
	int rva00800a40( Rva007E8760Addr *addr, unsigned char flag, int cookie );
	void rva00800b30( Rva00800920Slot *slot );

private:
	// Retail also has this one out of line, at 0x00800880.
	Rva00800920Slot *find( int id )
	{
		for( int i = 0; i < 8; ++i )
			if( m_slots[i].m_id == id )
				return &m_slots[i];
		return 0;
	}

	void *m_vftables[2];			// +0x00
	void *mGameBrowser;			// +0x08
	Rva00800920Listener *m_listener;	// +0x0c
	void *m_10;
	unsigned char m_14;
	int m_nextId;				// +0x18
	char m_pad1c[0xb8];
	Rva00800920Slot m_slots[8];		// +0xd4
	int mNumProbes;				// +0x1f4
};

// Starts a probe of an address: takes a free slot and fills it.
int Rva00800920Owner::rva00800a40( Rva007E8760Addr *addr, unsigned char flag, int cookie )
{
	if( m_14 )
	{
		m_listener->v00( 0, cookie );
		return 0;
	}

	FESL_ASSERT( addr->GetType() == AddressInternet, 0x4d );

	Rva00800920Slot *slot = find( 0 );
	if( !slot )
	{
		FESL_ASSERT( false, 0x54 );
		m_listener->v00( -0x65, cookie );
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
