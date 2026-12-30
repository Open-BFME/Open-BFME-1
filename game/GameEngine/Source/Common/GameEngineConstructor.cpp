// cl: /DNDEBUG /MD /EHsc
//
// The GameEngine constructor, retail RVA 0x00078640, 502 bytes.
//
// Identity: it installs GameEngine's vtable 0x01075BC8, calls timeBeginPeriod( 1 )
// like the Zero Hour constructor and clears the same first members; ilt_oracle
// confirms ??0GameEngine@@QAE@XZ exactly.  dir32_addresses.csv records the vtable
// as ??_7Rva0006B690TailDtor@@6B@, the spelling of the matched destructor
// 0x0006B690, so the class keeps that name here until the record is renamed.
// BFME 2 twin: GameEngineInit.cpp, the constructor at 0x0022DA66.
//
// The seven child process handles are cleared through an index that is only kept in
// encoded form.  Its operators are the wrappers of BigObfHookWrappers.cpp, here
// inlined.  The hook is tested first and read again on the hot path, and the
// slot's key pair is one 64-bit value: both decide the registers.  The state
// constructors have their bodies here, as in BigObfHookWrappers.cpp, because the
// compiler has to see that they keep neither argument address.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Enable_Per_Texture_Time_Stamp@ThumbnailManagerClass@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?Gen_0006c170@@YAXXZ")() throw(...);
extern "C" void __identifier("?_bfme_updateClientSubsystems@GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?_bfme_updateNetworkAndLogic@GameEngine@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?createFileSystem@GameEngine@@MAEPAVFileSystem@@XZ")() throw(...);
extern "C" void __identifier("?createMessageStream@GameEngine@@MAEPAVMessageStream@@XZ")() throw(...);
extern "C" void __identifier("?execute@GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getFramesPerSecondLimit@GameEngine@@UAEHXZ")() throw(...);
extern "C" void __identifier("?getQuitting@GameEngine@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?init@GameEngine@@UAEXHQAPAD@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0006b6b0@@QAEDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0006b700@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva0007B420@Rva01075C14Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?serviceWindowsOS@GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?setFramesPerSecondLimit@GameEngine@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?setGameInProgress@GameInfo@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@GameEngine@@UAEXXZ")() throw(...);

extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod( unsigned int period );

typedef int (__cdecl *BigObfHook)( __int64, __int64 );

struct BigObfSlot
{
	BigObfHook  m_hook;
	BigObfHook  m_alt;
	char        m_pad[ 0x80 ];
	__int64     m_key;
};
extern BigObfSlot g_Slot012BC544;

struct BigObfSelectorRecord
{
	unsigned int m_key[ 5 ];
	unsigned int m_seed[ 5 ];
};

// VC7.1 can't read esp or ebp as a C++ value, hence the one-instruction selector.
extern BigObfSelectorRecord g_ObfRecord012A72DC;
extern BigObfSelectorRecord g_ObfRecord012A732C;
extern BigObfSelectorRecord g_ObfRecord012A7354;

#define OBF_STATE( ADDR, RECORD, SELECTOR, C1, C2, C3 )                    \
	class Obf##ADDR                                                       \
	{                                                                     \
	public:                                                               \
		__declspec(noinline) Obf##ADDR( int *a, int *b );                  \
		unsigned int m_bits[ 8 ];                                         \
	};                                                                    \
	inline Obf##ADDR::Obf##ADDR( int *a, int *b )                         \
	{                                                                     \
		unsigned int selector = 0;                                         \
		__asm { mov selector, SELECTOR }                                   \
		unsigned int index = selector & 3;                                 \
		unsigned int key = RECORD.m_key[ index ];                          \
		m_bits[ 0 ] = RECORD.m_seed[ index ];                              \
		m_bits[ 1 ] = C1;                                                  \
		m_bits[ 2 ] = C2;                                                  \
		m_bits[ 3 ] = C3;                                                  \
		m_bits[ 4 ] = *a;                                                  \
		m_bits[ 5 ] = *b;                                                  \
		m_bits[ 1 ] ^= key * key;                                          \
		m_bits[ 2 ] ^= m_bits[ 1 ] * key;                                 \
		m_bits[ 3 ] ^= m_bits[ 2 ] * key;                                 \
		m_bits[ 4 ] ^= m_bits[ 3 ] * key;                                 \
		m_bits[ 5 ] ^= m_bits[ 4 ] * key;                                 \
		m_bits[ 6 ] ^= m_bits[ 5 ] * key;                                 \
		m_bits[ 7 ] ^= m_bits[ 6 ] * key;                                 \
	}

OBF_STATE( 00076550, g_ObfRecord012A72DC, ebp, 0x008C0A84, 0x008C0A80, 0x1C0C404F )
OBF_STATE( 00076710, g_ObfRecord012A732C, ebp, 0x008C0A84, 0x008C0A80, 0x0C844203 )
OBF_STATE( 000767F0, g_ObfRecord012A7354, esp, 0x008C0A84, 0x008C0A80, 0x502808C8 )

extern "C" void __identifier("?d_0006ef90@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen0006EF90(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_0006ef90@@YAXXZ"))(a, b);
}
extern "C" void __identifier("?d_0006f200@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen0006F200(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_0006f200@@YAXXZ"))(a, b);
}
extern "C" void __identifier("?d_0006f330@@YAXXZ")() throw(...);
static __forceinline int __cdecl Gen0006F330(int a, int b)
{
    typedef int (__cdecl *Function)(int, int);
    return reinterpret_cast<Function>(&__identifier("?d_0006f330@@YAXXZ"))(a, b);
}
int __cdecl Rva000771C0( int a, int b );

#define OBF_WRAPPER( NAME, STATE, FALLBACK )                              \
	__forceinline int NAME( int a, int b )                                \
	{                                                                     \
		if ( g_Slot012BC544.m_hook )                                      \
			goto hot;                                                     \
		if ( g_Slot012BC544.m_alt )                                       \
		{                                                                 \
	hot:                                                                  \
			BigObfHook hook = g_Slot012BC544.m_hook;                      \
			__int64 key = g_Slot012BC544.m_key;                           \
			STATE o( &a, &b );                                            \
			return hook( key, (__int64)(int)&o );                         \
		}                                                                 \
		return FALLBACK( a, b );                                          \
	}
OBF_WRAPPER( slotCompare, Obf00076550, Gen0006EF90 )
OBF_WRAPPER( slotDecode, Obf000767F0, Gen0006F330 )
OBF_WRAPPER( slotNext, Obf00076710, Gen0006F200 )

/// A table index that is only ever held in encoded form.
class EncodedIndex
{
public:
	EncodedIndex() {}
	EncodedIndex( const EncodedIndex &that ) { m_code = that.m_code; }

	__forceinline void setFirst() { m_code = Rva000771C0( 0, 0 ); }
	__forceinline void setEnd() { m_code = 0xE0092DC0; }
	__forceinline void next() { m_code = slotNext( m_code, 0x0790A442 ); }
	__forceinline int get() const { return slotDecode( m_code, m_code ); }
	__forceinline bool operator!=( const EncodedIndex &that ) const
	{
		return slotCompare( m_code, that.m_code ) != (int)0xA590217B;
	}

	int m_unused;
	int m_code;
};

// The protection marker's helper, called on an empty temporary.
struct InputArg
{
	void *m_first;
	void *m_second;
};
class Rva00077a90
{
public:
	void grow( InputArg *arg );
};
extern "C" unsigned int __identifier("?g_Va012A7244@@3PAHA");
#define g_Va012A7244 __identifier("?g_Va012A7244@@3PAHA")
unsigned int g_Va012A7248 = 0x73872468;

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

	void *m_name;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Rva0006B690TailDtor : public SubsystemInterface	// GameEngine
{
public:
	Rva0006B690TailDtor();
	virtual ~Rva0006B690TailDtor();

	int m_maxFPS;			///< +0x08
	bool m_quitting;		///< +0x0C
	bool m_isActive;
	int m_childProcessCount;
	void *m_childProcesses[ 7 ];
	int m_clientFramePeriod;
	int m_clientFrameCounter;
	float m_clientFrameRatio;
	bool m_clientFrameRatioPending;
	float m_clientFrameLimit;
	float m_metric44;
	int m_metric48;
	int m_metric4C;
	int m_metric50;
	float m_metric54;
	int m_metric58;
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?m@Gen_0006b700@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@GameEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@GameEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?init@GameEngine@@UAEXHQAPAD@Z" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?execute@GameEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?setFramesPerSecondLimit@GameEngine@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot12, SubsystemInterface, "?getFramesPerSecondLimit@GameEngine@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot13, SubsystemInterface, "?Enable_Per_Texture_Time_Stamp@ThumbnailManagerClass@@QAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot14, SubsystemInterface, "?getQuitting@GameEngine@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot15, SubsystemInterface, "?Gen_0006c170@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot16, SubsystemInterface, "?serviceWindowsOS@GameEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, SubsystemInterface, "?m@Gen_0006b6b0@@QAEDXZ" )
	BFME_TABLE_SLOT( tableSlot18, SubsystemInterface, "?setGameInProgress@GameInfo@@QAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot19, SubsystemInterface, "?rva0007B420@Rva01075C14Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot20, SubsystemInterface, "?createFileSystem@GameEngine@@MAEPAVFileSystem@@XZ" )
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	BFME_TABLE_SLOT( tableSlot23, SubsystemInterface, "?createMessageStream@GameEngine@@MAEPAVMessageStream@@XZ" )
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	BFME_TABLE_SLOT( tableSlot31, SubsystemInterface, "?_bfme_updateNetworkAndLogic@GameEngine@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot32, SubsystemInterface, "?_bfme_updateClientSubsystems@GameEngine@@UAEXXZ" )
};

Rva0006B690TailDtor::Rva0006B690TailDtor()
{
	m_maxFPS = 0;
	m_quitting = false;
	m_isActive = false;
	m_childProcessCount = 0;
	m_clientFramePeriod = 0;
	m_clientFrameCounter = 1;
	m_clientFrameRatio = 0.0f;
	m_clientFrameRatioPending = false;
	m_clientFrameLimit = 1.0f;
	m_metric44 = 0.0f;
	m_metric48 = 0;
	m_metric4C = 0;
	m_metric54 = 0.0f;
	m_metric58 = 0;

	// Set the time slice size to 1 ms.
	timeBeginPeriod( 1 );

	EncodedIndex slot;
	slot.setFirst();
	EncodedIndex end;
	end.setEnd();
	while ( slot != end )
	{
		m_childProcesses[ slot.get() ] = 0;
		slot.next();
	}

	InputArg arg;
	arg.m_first = &g_Va012A7248;
	arg.m_second = &g_Va012A7244;
	Rva00077a90().grow( &arg );
}
