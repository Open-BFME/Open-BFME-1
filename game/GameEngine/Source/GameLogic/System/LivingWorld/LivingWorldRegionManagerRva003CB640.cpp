// cl: /DNDEBUG /MD
// Retail 0x003CB640 (248 bytes). The owner is established by the 0x003C8880
// constructor's vtable at 0x010EE010 and by the caller at 0x003CB790; the
// method's own name is unknown. It clears three totals, then adds up three
// counters of every region whose key at +0xB4 passes the obfuscated hook wrapper
// 0x003C92A0 (BigObfHookWrappers.cpp), which retail inlines here.

class LivingWorldRegion
{
public:
	char m_unmodelled00[ 0x78 ];
	int m_count78;
	int m_count7C;
	int m_count80;
	char m_pad84[ 0x30 ];
	int m_key;
};

struct LivingWorldRegionVector
{
	LivingWorldRegion **m_begin;
	LivingWorldRegion **m_end;
	LivingWorldRegion **m_capacity;

	unsigned int size() const { return m_end - m_begin; }
	LivingWorldRegion *operator[]( unsigned int i ) const { return m_begin[ i ]; }
};

class Rva003CB640Campaign
{
public:
	char m_unmodelled00[ 0x30 ];
	LivingWorldRegionVector m_regions;
};

struct Rva003CB640Totals
{
	int m_at34;
	int m_at38;
	int m_at3C;

	void clear()
	{
		m_at34 = 0;
		m_at38 = 0;
		m_at3C = 0;
	}
};

class LivingWorldRegionManager
{
public:
	virtual ~LivingWorldRegionManager();

	void rva003CB640();

private:
	Rva003CB640Campaign *m_campaign;
	char m_unmodelled08[ 0x2C ];
	Rva003CB640Totals m_totals;
};

struct BigObfSlot
{
	int (__cdecl *m_hook)( __int64, __int64 );
	int (__cdecl *m_alt)( __int64, __int64 );
	char m_pad08[ 0x80 ];
	__int64 m_context;
};

extern BigObfSlot g_Slot012BE394;

class Obf003C87A0
{
public:
	Obf003C87A0( int *a, int *b );
	unsigned int m_bits[ 8 ];
};

// The constructor body is in BigObfHookWrappers.cpp.

extern "C" void __identifier("?d_003c78b0@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen003C78B0(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_003c78b0@@YAXXZ"))(a, b);
}

typedef int (__cdecl *BigObfHook)( __int64, __int64 );

// The hook is read again once the slot is known to be active, and the slot's two
// context words are passed on as one 64-bit argument.
static __forceinline int inlinedRva003C92A0( int a, int b )
{
	if( g_Slot012BE394.m_hook )
		goto hot;
	if( g_Slot012BE394.m_alt )
	{
hot:
		BigObfHook hook = g_Slot012BE394.m_hook;
		__int64 context = g_Slot012BE394.m_context;
		Obf003C87A0 state( &a, &b );
		return hook( context, (__int64)(int)&state );
	}
	return Gen003C78B0( a, b );
}

void LivingWorldRegionManager::rva003CB640()
{
	m_totals.clear();

	const LivingWorldRegionVector &regions = m_campaign->m_regions;
	for( unsigned int i = 0; i < regions.size(); ++i )
	{
		LivingWorldRegion *region = regions[ i ];
		int key = region->m_key;
		if( inlinedRva003C92A0( key, key ) == 1 )
		{
			m_totals.m_at34 += region->m_count7C;
			m_totals.m_at38 += region->m_count78;
			m_totals.m_at3C += region->m_count80;
		}
	}
}
