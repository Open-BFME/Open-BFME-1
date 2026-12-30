// cl: /DNDEBUG /MD
// Thirty-two 100-byte __cdecl wrappers, one shape.  Retail:
//
//     hook = G.m_hook;                       ; G is a global at a fixed base
//     if (hook) goto hot;
//     if (G.m_alt) { hot: ... }
//     return real(a, b);                     ; out-of-line tail block
//   hot:
//     pa = G.m_a; pb = G.m_b;                ; G+0x88 and G+0x8C
//     State o(&a, &b);                       ; 32-byte local, __thiscall ctor
//     return hook(pa, pb, (__int64)(int)&o); ; __cdecl, four pushed dwords
//
// WHAT THE BYTES SHOW.  `mov esi,[G]` once, kept in esi across the constructor
// call, and `call esi` at the end: the hook is read into a LOCAL, not re-read at
// the call -- re-reading it emits `call dword ptr [G]` instead.  The same holds
// for [G+0x88] and [G+0x8C]: a global load cannot be hoisted across an unknown
// call, so ebx/edi being loaded BEFORE the constructor call and used after it
// means the source copied them into locals first.  All four loads sit at
// offsets 0, 4, 0x88 and 0x8C from ONE base in every one of the thirty-two
// members, which is what makes them one object rather than four globals.
//
// `lea eax,<local>` then `cdq` then `push edx`/`push eax` pushes a SIGN-EXTENDED
// 64-bit value built from the local's address, so the hook's third parameter is
// 64-bit and the source casts the pointer through a signed 32-bit integer.
//
// THE BLOCK ORDER IS WHY THE `goto` IS HERE, and it is the only thing that
// decided this spelling.  `if (hook || G.m_alt) { hot } return real(a,b);` and
// every if/else, early-return and nested-if rewriting of it compiles the
// FALLBACK block first and the hot block last; retail falls through the second
// test straight into the hot block and parks the fallback after the hot block's
// `ret`.  Only the `goto` into the second test's body reproduces that layout.
// The two spellings are semantically identical, so the bytes -- not taste --
// are what picked this one.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.  The four
// global loads are DIR32 relocation sites (the byte gate takes them from the
// target); the constructor and the fallback are REL32 and are pinned per
// member in targets/game/reverse/symbols.csv.  Ten distinct global bases are shared among
// the thirty-two members, so ten slot objects are declared, not thirty-two.

typedef int (__cdecl *BigObfHook)( void *, void *, __int64 );

struct BigObfSlot
{
	BigObfHook  m_hook;
	BigObfHook  m_alt;
	char        m_pad[ 0x80 ];
	void       *m_a;
	void       *m_b;
};

#define BFME_OBF_SLOT( BASE )                                             \
	extern BigObfSlot g_Slot##BASE;

#define BFME_OBF_STATE( ADDR )                                            \
	class Obf##ADDR                                                       \
	{                                                                     \
	public:                                                               \
		Obf##ADDR( int *a, int *b );                                      \
		unsigned int m_bits[ 8 ];                                         \
	};

struct BigObfSelectorRecord
{
	unsigned int m_key[ 5 ];
	unsigned int m_seed[ 5 ];
};

struct BigObfSelectorRecord012B7ABC
{
	unsigned int m_key[ 4 ];
	unsigned int m_padding;
	unsigned int m_seed[ 4 ];
};

struct BigObfSelectorRecord012B7788
{
	unsigned int m_key[ 4 ];
	unsigned int m_padding;
	unsigned int m_seed[ 4 ];
};


BigObfSelectorRecord g_ObfRecord012B90B8 = {
	{ 0xC961F98F, 0xF88B8B8F, 0xBAEA698F, 0x5692630F, 0 },
	{ 0xD9C9B94B, 0xB403CB4B, 0xEA46294B, 0x1ABE23CB, 0 }
};

// The constructors use the same two-bit selector helpers already recovered in
// Q3SelectorRecordReaders.cpp and R3SelectorRecordReadersEbp.cpp.  VC7.1 has
// no intrinsic for rdtsc, and neither esp nor ebp can be read as a C++ value,
// so these one-instruction selectors are the only non-C++ part of the bodies.
// The xor chain is ordinary C++; its final two inputs are intentionally the
// pre-existing object words, as the retail anti-tamper code reads them before
// writing them.

#define BFME_OBF_RECORD( ADDR )                                           \
	extern BigObfSelectorRecord g_ObfRecord##ADDR;

#define BFME_OBF_CTOR_BODY( ADDR, RECORD, SELECTOR, C1, C2, C3 )          \
	Obf##ADDR::Obf##ADDR( int *a, int *b )                                \
	{                                                                     \
		unsigned int selector = 0;                                         \
		SELECTOR                                                           \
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

#define BFME_OBF_SELECT_STACK __asm { mov selector, esp }
#define BFME_OBF_SELECT_FRAME __asm { mov selector, ebp }
#define BFME_OBF_SELECT_TIMESTAMP __asm { rdtsc } __asm { mov selector, eax }

#define BFME_OBF_FALLBACK( ADDR )                                         \
	int __cdecl Gen##ADDR( int a, int b );

#define BFME_OBF_FALLBACK_TO( ADDR, BODY )                                 \
	extern "C" void BODY() throw(...);                                    \
	static __forceinline int __cdecl Gen##ADDR( int a, int b )            \
	{                                                                     \
		return reinterpret_cast<int (__cdecl *)( int, int )>( &BODY )( a, b ); \
	}

#define BFME_OBF_WRAPPER( NAME, SLOT, STATE, FALLBACK )                   \
	int __cdecl NAME( int a, int b )                                      \
	{                                                                     \
		BigObfHook hook = SLOT.m_hook;                                    \
		if ( hook )                                                       \
			goto hot;                                                     \
		if ( SLOT.m_alt )                                                 \
		{                                                                 \
	hot:                                                                  \
			void *pa = SLOT.m_a;                                          \
			void *pb = SLOT.m_b;                                          \
			STATE o( &a, &b );                                            \
			return hook( pa, pb, (__int64)(int)&o );                      \
		}                                                                 \
		return FALLBACK( a, b );                                          \
	}

BFME_OBF_SLOT( 012BC544 )
BFME_OBF_SLOT( 012BC6C8 )
BFME_OBF_SLOT( 012BC84C )
BFME_OBF_SLOT( 012BCB54 )
BFME_OBF_SLOT( 012BCFE0 )
BFME_OBF_SLOT( 012BD774 )
BFME_OBF_SLOT( 012BE394 )
BFME_OBF_SLOT( 012BEE30 )
BFME_OBF_SLOT( 012BF440 )
BFME_OBF_SLOT( 012C233C )

BFME_OBF_STATE( 00062D90 )
BFME_OBF_STATE( 00076550 )
BFME_OBF_STATE( 00076630 )
BFME_OBF_STATE( 00076710 )
BFME_OBF_STATE( 000767F0 )
BFME_OBF_STATE( 0009A430 )
BFME_OBF_STATE( 003881E0 )
BFME_OBF_STATE( 003882C0 )
BFME_OBF_STATE( 003C86C0 )
BFME_OBF_STATE( 003C87A0 )
BFME_OBF_STATE( 00526C80 )
BFME_OBF_STATE( 00526D60 )
BFME_OBF_STATE( 00526E40 )
BFME_OBF_STATE( 00526F20 )
BFME_OBF_STATE( 0054DBC0 )
BFME_OBF_STATE( 0054DCA0 )
BFME_OBF_STATE( 0054DD80 )
BFME_OBF_STATE( 0054DE60 )
BFME_OBF_STATE( 0054DF40 )
BFME_OBF_STATE( 0054E020 )
BFME_OBF_STATE( 0054E100 )
BFME_OBF_STATE( 0054E1E0 )
BFME_OBF_STATE( 0054E2C0 )
BFME_OBF_STATE( 0054E3A0 )
BFME_OBF_STATE( 0056D5E0 )
BFME_OBF_STATE( 0056D6C0 )
BFME_OBF_STATE( 0056D7A0 )
BFME_OBF_STATE( 0056D880 )
BFME_OBF_STATE( 00590A70 )
BFME_OBF_STATE( 00590B50 )
BFME_OBF_STATE( 00590C30 )
BFME_OBF_STATE( 00619E50 )

BigObfSelectorRecord g_ObfRecord012A6FF4 =
{
	{ 0x12B786CEu, 0x24EEA20Eu, 0xB834394Eu, 0xEB43118Eu, 0x00000000u },
	{ 0x029B968Bu, 0x68E2FA4Bu, 0xE490230Bu, 0xB36B4BCBu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012A72DC =
{
	{ 0xCB87740Au, 0xD00CE54Au, 0x3E79A00Au, 0xBB33AC4Au, 0x00000000u },
	{ 0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu, 0xEB9FBC0Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012A7304 =
{
	{ 0xD9E795CAu, 0x7AE8328Au, 0x8917134Au, 0x0947890Au, 0x00000000u },
	{ 0xC94FDD8Bu, 0x326072CBu, 0x893F0B0Bu, 0x0167914Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012A732C =
{
	{ 0x7AE8328Au, 0x8917134Au, 0x0947890Au, 0x1DB904CAu, 0x00000000u },
	{ 0x326072CBu, 0x893F0B0Bu, 0x0167914Bu, 0x0119148Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012A7354 =
{
	{ 0xC188738Au, 0xCB87740Au, 0xD00CE54Au, 0x3E79A00Au, 0x00000000u },
	{ 0x99AC6BCBu, 0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012A7D38 =
{
	{ 0x162921CE, 0x1CA40D0E, 0xC6F8CD0E, 0xD7F1AD0E, 0 },
	{ 0x5E893B8B, 0x54885F4B, 0xC2D49F4B, 0x9F5DBF4B, 0 }
};
BFME_OBF_RECORD( 012B446C )
BFME_OBF_RECORD( 012B4494 )
BFME_OBF_RECORD( 012B4864 )
BFME_OBF_RECORD( 012B488C )
BFME_OBF_RECORD( 012B7710 )
BFME_OBF_RECORD( 012B7738 )
BFME_OBF_RECORD( 012B7760 )
extern BigObfSelectorRecord012B7788 g_ObfRecord012B7788;
BFME_OBF_RECORD( 012B79A4 )
BFME_OBF_RECORD( 012B79CC )
BFME_OBF_RECORD( 012B79F4 )
BFME_OBF_RECORD( 012B7A1C )
BFME_OBF_RECORD( 012B7A44 )
BFME_OBF_RECORD( 012B7A6C )
BFME_OBF_RECORD( 012B7A94 )
extern BigObfSelectorRecord012B7ABC g_ObfRecord012B7ABC;
BFME_OBF_RECORD( 012B7E70 )
BFME_OBF_RECORD( 012B7E98 )
BFME_OBF_RECORD( 012B7EC0 )
BFME_OBF_RECORD( 012B7EE8 )
BFME_OBF_RECORD( 012B829C )
BFME_OBF_RECORD( 012B82C4 )
BFME_OBF_RECORD( 012B82EC )
BFME_OBF_RECORD( 012B90B8 )

BFME_OBF_CTOR_BODY( 00062D90, g_ObfRecord012A6FF4, BFME_OBF_SELECT_TIMESTAMP, 0x548C1284, 0x548C1280, 0x548C1284 )
BFME_OBF_CTOR_BODY( 00076550, g_ObfRecord012A72DC, BFME_OBF_SELECT_FRAME, 0x008C0A84, 0x008C0A80, 0x1C0C404F )
BFME_OBF_CTOR_BODY( 00076630, g_ObfRecord012A7304, BFME_OBF_SELECT_STACK, 0x008C0A84, 0x008C0A80, 0x008C0A84 )
BFME_OBF_CTOR_BODY( 00076710, g_ObfRecord012A732C, BFME_OBF_SELECT_FRAME, 0x008C0A84, 0x008C0A80, 0x0C844203 )
BFME_OBF_CTOR_BODY( 000767F0, g_ObfRecord012A7354, BFME_OBF_SELECT_STACK, 0x008C0A84, 0x008C0A80, 0x502808C8 )
BFME_OBF_CTOR_BODY( 0009A430, g_ObfRecord012A7D38, BFME_OBF_SELECT_TIMESTAMP, 0x548C1284, 0x548C1280, 0x40801A08 )
BFME_OBF_CTOR_BODY( 003881E0, g_ObfRecord012B446C, BFME_OBF_SELECT_TIMESTAMP, 0x408C1281, 0x408C1285, 0x408C1281 )
BFME_OBF_CTOR_BODY( 003882C0, g_ObfRecord012B4494, BFME_OBF_SELECT_TIMESTAMP, 0x408C1281, 0x408C1285, 0x5C84428D )
BFME_OBF_CTOR_BODY( 003C86C0, g_ObfRecord012B4864, BFME_OBF_SELECT_STACK, 0x140C4A01, 0x140C4A05, 0x140C4A01 )
BFME_OBF_CTOR_BODY( 003C87A0, g_ObfRecord012B488C, BFME_OBF_SELECT_STACK, 0x140C4A01, 0x140C4A05, 0x54A008CD )
BFME_OBF_CTOR_BODY( 00526C80, g_ObfRecord012B7710, BFME_OBF_SELECT_FRAME, 0x10AC50C0, 0x14804842, 0x04241A4F )
BFME_OBF_CTOR_BODY( 00526D60, g_ObfRecord012B7738, BFME_OBF_SELECT_STACK, 0x10AC50C0, 0x14804842, 0x10AC50C0 )
BFME_OBF_CTOR_BODY( 00526E40, g_ObfRecord012B7760, BFME_OBF_SELECT_FRAME, 0x10AC50C0, 0x14804842, 0x14804843 )
BFME_OBF_CTOR_BODY( 00526F20, g_ObfRecord012B7788, BFME_OBF_SELECT_STACK, 0x10AC50C0, 0x14804842, 0x00001ACC )
BFME_OBF_CTOR_BODY( 0054DBC0, g_ObfRecord012B79A4, BFME_OBF_SELECT_STACK, 0x0C841840, 0x14AC1A82, 0x04044AD0 )
BFME_OBF_CTOR_BODY( 0054DCA0, g_ObfRecord012B79CC, BFME_OBF_SELECT_STACK, 0x18245AC1, 0x18245AC5, 0x0C24180A )
BFME_OBF_CTOR_BODY( 0054DD80, g_ObfRecord012B79F4, BFME_OBF_SELECT_TIMESTAMP, 0x0C840885, 0x0C840881, 0x48845055 )
BFME_OBF_CTOR_BODY( 0054DE60, g_ObfRecord012B79F4, BFME_OBF_SELECT_TIMESTAMP, 0x0C840885, 0x100C1887, 0x48845055 )
BFME_OBF_CTOR_BODY( 0054DF40, g_ObfRecord012B7A1C, BFME_OBF_SELECT_STACK, 0x0C841840, 0x14AC1A82, 0x0C841840 )
BFME_OBF_CTOR_BODY( 0054E020, g_ObfRecord012B7A44, BFME_OBF_SELECT_STACK, 0x18245AC1, 0x18245AC5, 0x488C00C6 )
BFME_OBF_CTOR_BODY( 0054E100, g_ObfRecord012B7A6C, BFME_OBF_SELECT_TIMESTAMP, 0x18245AC1, 0x18245AC5, 0x18245AC1 )
BFME_OBF_CTOR_BODY( 0054E1E0, g_ObfRecord012B7A94, BFME_OBF_SELECT_TIMESTAMP, 0x0C840885, 0x0C840881, 0x0C840885 )
BFME_OBF_CTOR_BODY( 0054E2C0, g_ObfRecord012B7A94, BFME_OBF_SELECT_TIMESTAMP, 0x0C840885, 0x100C1887, 0x0C840885 )
BFME_OBF_CTOR_BODY( 0054E3A0, g_ObfRecord012B7ABC, BFME_OBF_SELECT_TIMESTAMP, 0x18245AC1, 0x18245AC5, 0x5C80520D )
BFME_OBF_CTOR_BODY( 0056D5E0, g_ObfRecord012B7E70, BFME_OBF_SELECT_STACK, 0x0C281240, 0x48000A06, 0x14A8024B )
BFME_OBF_CTOR_BODY( 0056D6C0, g_ObfRecord012B7E98, BFME_OBF_SELECT_TIMESTAMP, 0x0C281240, 0x48000A06, 0x0C281240 )
BFME_OBF_CTOR_BODY( 0056D7A0, g_ObfRecord012B7EC0, BFME_OBF_SELECT_STACK, 0x0C281240, 0x48000A06, 0x48000A07 )
BFME_OBF_CTOR_BODY( 0056D880, g_ObfRecord012B7EE8, BFME_OBF_SELECT_TIMESTAMP, 0x0C281240, 0x48000A06, 0x1800024C )
BFME_OBF_CTOR_BODY( 00590A70, g_ObfRecord012B829C, BFME_OBF_SELECT_STACK, 0x04A85801, 0x04A85805, 0x5C881090 )
BFME_OBF_CTOR_BODY( 00590B50, g_ObfRecord012B82C4, BFME_OBF_SELECT_FRAME, 0x04A85801, 0x04A85805, 0x04A85801 )
BFME_OBF_CTOR_BODY( 00590C30, g_ObfRecord012B82EC, BFME_OBF_SELECT_FRAME, 0x04A85801, 0x04A85805, 0x0080028D )
BFME_OBF_CTOR_BODY( 00619E50, g_ObfRecord012B90B8, BFME_OBF_SELECT_TIMESTAMP, 0x140C4A01, 0x140C4A05, 0x14204A50 )

BFME_OBF_FALLBACK_TO( 00061F00, __identifier("?d_00061f00@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0006EF90, __identifier("?d_0006ef90@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0006F0D0, __identifier("?d_0006f0d0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0006F200, __identifier("?d_0006f200@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0006F330, __identifier("?d_0006f330@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 00098C80, __identifier("?d_00098c80@@YAXXZ") )
BFME_OBF_FALLBACK( 003859B0 )
BFME_OBF_FALLBACK_TO( 00385AE0, __identifier("?d_00385ae0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 003C7780, __identifier("?d_003c7780@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 003C78B0, __identifier("?d_003c78b0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 00525450, __identifier("?d_00525450@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 00525590, __identifier("?d_00525590@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 005256D0, __identifier("?d_005256d0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 00525800, __identifier("?d_00525800@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054BCA0, __identifier("?d_0054bca0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054BDD0, __identifier("?d_0054bdd0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054BF00, __identifier("?d_0054bf00@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C030, __identifier("?d_0054c030@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C170, __identifier("?d_0054c170@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C2B0, __identifier("?d_0054c2b0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C3E0, __identifier("?d_0054c3e0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C510, __identifier("?d_0054c510@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C640, __identifier("?d_0054c640@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0054C780, __identifier("?d_0054c780@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0056C3F0, __identifier("?d_0056c3f0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0056C530, __identifier("?d_0056c530@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0056C670, __identifier("?d_0056c670@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0056C7A0, __identifier("?d_0056c7a0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0058C6C0, __identifier("?d_0058c6c0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0058C7F0, __identifier("?d_0058c7f0@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 0058C920, __identifier("?d_0058c920@@YAXXZ") )
BFME_OBF_FALLBACK_TO( 00619540, __identifier("?d_00619540@@YAXXZ") )

BFME_OBF_WRAPPER( Rva00062EF0, g_Slot012C233C, Obf00062D90, Gen00061F00 )
BFME_OBF_WRAPPER( Rva00077140, g_Slot012BC544, Obf00076550, Gen0006EF90 )
BFME_OBF_WRAPPER( Rva000771C0, g_Slot012BC544, Obf00076630, Gen0006F0D0 )
BFME_OBF_WRAPPER( Rva00077240, g_Slot012BC544, Obf00076710, Gen0006F200 )
BFME_OBF_WRAPPER( Rva000772C0, g_Slot012BC544, Obf000767F0, Gen0006F330 )
BFME_OBF_WRAPPER( Rva0009B4B0, g_Slot012C233C, Obf0009A430, Gen00098C80 )
BFME_OBF_WRAPPER( Rva003897C0, g_Slot012BC84C, Obf003881E0, Gen003859B0 )
BFME_OBF_WRAPPER( Rva00389840, g_Slot012BC84C, Obf003882C0, Gen00385AE0 )
BFME_OBF_WRAPPER( Rva003C9220, g_Slot012BE394, Obf003C86C0, Gen003C7780 )
BFME_OBF_WRAPPER( Rva003C92A0, g_Slot012BE394, Obf003C87A0, Gen003C78B0 )
BFME_OBF_WRAPPER( Rva00527730, g_Slot012BD774, Obf00526C80, Gen00525450 )
BFME_OBF_WRAPPER( Rva005277B0, g_Slot012BD774, Obf00526D60, Gen00525590 )
BFME_OBF_WRAPPER( Rva00527830, g_Slot012BD774, Obf00526E40, Gen005256D0 )
BFME_OBF_WRAPPER( Rva005278B0, g_Slot012BD774, Obf00526F20, Gen00525800 )
BFME_OBF_WRAPPER( Rva0054E560, g_Slot012BCB54, Obf0054DBC0, Gen0054BCA0 )
BFME_OBF_WRAPPER( Rva0054E5E0, g_Slot012BCFE0, Obf0054DCA0, Gen0054BDD0 )
BFME_OBF_WRAPPER( Rva0054E660, g_Slot012BEE30, Obf0054DD80, Gen0054BF00 )
BFME_OBF_WRAPPER( Rva0054E6E0, g_Slot012BEE30, Obf0054DE60, Gen0054C030 )
BFME_OBF_WRAPPER( Rva0054E760, g_Slot012BCB54, Obf0054DF40, Gen0054C170 )
BFME_OBF_WRAPPER( Rva0054E7E0, g_Slot012BCFE0, Obf0054E020, Gen0054C2B0 )
BFME_OBF_WRAPPER( Rva0054E860, g_Slot012BCFE0, Obf0054E100, Gen0054C3E0 )
BFME_OBF_WRAPPER( Rva0054E8E0, g_Slot012BEE30, Obf0054E1E0, Gen0054C510 )
BFME_OBF_WRAPPER( Rva0054E960, g_Slot012BEE30, Obf0054E2C0, Gen0054C640 )
BFME_OBF_WRAPPER( Rva0054E9E0, g_Slot012BCFE0, Obf0054E3A0, Gen0054C780 )
BFME_OBF_WRAPPER( Rva0056DE40, g_Slot012BF440, Obf0056D5E0, Gen0056C3F0 )
BFME_OBF_WRAPPER( Rva0056DEC0, g_Slot012BF440, Obf0056D6C0, Gen0056C530 )
BFME_OBF_WRAPPER( Rva0056DF40, g_Slot012BF440, Obf0056D7A0, Gen0056C670 )
BFME_OBF_WRAPPER( Rva0056DFC0, g_Slot012BF440, Obf0056D880, Gen0056C7A0 )
BFME_OBF_WRAPPER( Rva00592FE0, g_Slot012BC6C8, Obf00590A70, Gen0058C6C0 )
BFME_OBF_WRAPPER( Rva00593060, g_Slot012BC6C8, Obf00590B50, Gen0058C7F0 )
BFME_OBF_WRAPPER( Rva005930E0, g_Slot012BC6C8, Obf00590C30, Gen0058C920 )
BFME_OBF_WRAPPER( Rva0061A350, g_Slot012BE394, Obf00619E50, Gen00619540 )

BigObfSelectorRecord g_ObfRecord012B446C =
{
	{ 0x891B11CFu, 0x41CB8B8Fu, 0x4DB15E4Fu, 0xC8B7990Fu, 0x00000000u },
	{ 0x893F0B0Bu, 0x0167914Bu, 0x0119148Bu, 0xC49B83CBu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B4494 =
{
	{ 0x90ACF7CFu, 0x2A71EA8Fu, 0xA33FF6CFu, 0x4699B30Fu, 0x00000000u },
	{ 0xD8A8AD0Bu, 0x32FDE04Bu, 0xEB9FBC0Bu, 0x4699A9CBu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B4864 =
{
	{ 0xA304C8CFu, 0x4C0DB60Fu, 0xFB8D274Fu, 0x0E9E4C8Fu, 0x00000000u },
	{ 0xB30C900Bu, 0x048DEECBu, 0xA7A1278Bu, 0x4E9A144Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B488C =
{
	{ 0x05A1838Fu, 0xBF03D98Fu, 0xE819478Fu, 0xC961F98Fu, 0x00000000u },
	{ 0x0589C34Bu, 0xFB8B994Bu, 0xBCB5474Bu, 0xD9C9B94Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B7710 =
{
	{ 0xA0C4440Au, 0x03F9454Au, 0x1F66AF0Au, 0x2EC99B0Au, 0x00000000u },
	{ 0xA068164Bu, 0x4359050Bu, 0x5BC6AF4Bu, 0x6A41934Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B7738 =
{
	{ 0x8120238Au, 0x9703760Au, 0x802CAD4Au, 0x3259BA0Au, 0x00000000u },
	{ 0x99AC6BCBu, 0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu, 0x00000000u }
};
BigObfSelectorRecord g_ObfRecord012B7760 =
{
	{ 0x9703760Au, 0x802CAD4Au, 0x3259BA0Au, 0xF797AE4Au, 0x00000000u },
	{ 0xCB03644Bu, 0xD8A8AD0Bu, 0x32FDE04Bu, 0xEB9FBC0Bu, 0x00000000u }
};
BigObfSelectorRecord012B7788 g_ObfRecord012B7788 =
{
	{ 0xC975038Au, 0xA0C4440Au, 0x03F9454Au, 0x1F66AF0Au },
	0,
	{ 0x9DF10BCBu, 0xA068164Bu, 0x4359050Bu, 0x5BC6AF4Bu }
};
BigObfSelectorRecord g_ObfRecord012B79A4 =
{
	{ 0xBB2C980Au, 0x0CADBECAu, 0xEB2D6D8Au, 0x06B6044Au, 0x00000000u },
	{ 0xB30C900Bu, 0x048DEECBu, 0xA7A1278Bu, 0x4E9A144Bu, 0x00000000u }
};

BigObfSelectorRecord g_ObfRecord012B79CC =
{
	{ 4021061647u, 648911u, 3137693071u, 1119231055u, 0u },
	{ 3003944971u, 76410571u, 2812356491u, 1318720587u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B79F4 =
{
	{ 2732847439u, 3405994383u, 1777736143u, 530406479u, 0u },
	{ 2725224779u, 2536442251u, 1641433547u, 1202787403u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7A1C =
{
	{ 1429800074u, 3634086346u, 2853861002u, 2882419786u, 0u },
	{ 18420875u, 3298526155u, 2719360651u, 4091702347u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7A44 =
{
	{ 2425518415u, 3910232399u, 3071204623u, 494981455u, 0u },
	{ 3434492747u, 3843105611u, 2746146571u, 1560582987u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7A6C =
{
	{ 4016989263u, 2425518415u, 3910232399u, 3071204623u, 0u },
	{ 4091702347u, 3434492747u, 3843105611u, 2746146571u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7A94 =
{
	{ 398911311u, 1849803599u, 444904271u, 3191551823u, 0u },
	{ 1539747659u, 1782682443u, 1376052043u, 2864414539u, 0u }
};

BigObfSelectorRecord012B7ABC g_ObfRecord012B7ABC =
{
	{ 885782351u, 4021061647u, 648911u, 3137693071u },
	0,
	{ 608417099u, 3003944971u, 76410571u, 2812356491u }
};

BigObfSelectorRecord g_ObfRecord012B7E70 =
{
	{ 3752270798u, 637426574u, 397760014u, 440508174u, 0u },
	{ 2536442251u, 1641433547u, 1202787403u, 1455541579u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7E98 =
{
	{ 1738205966u, 1160368398u, 3146484494u, 2828866830u, 0u },
	{ 1662712139u, 92914507u, 4220229963u, 3165996875u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7EC0 =
{
	{ 1160368398u, 3146484494u, 2828866830u, 3586763534u, 0u },
	{ 92914507u, 4220229963u, 3165996875u, 3653876043u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B7EE8 =
{
	{ 2723132174u, 3752270798u, 637426574u, 397760014u, 0u },
	{ 2725224779u, 2536442251u, 1641433547u, 1202787403u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B829C =
{
	{ 3888114699u, 36809163u, 2955091211u, 2093983051u, 0u },
	{ 3953114123u, 1184475595u, 2963737867u, 608417099u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B82C4 =
{
	{ 854342347u, 2234993419u, 1232064843u, 498943115u, 0u },
	{ 845181643u, 2302610187u, 23564619u, 18420875u, 0u }
};

BigObfSelectorRecord g_ObfRecord012B82EC =
{
	{ 2678535243u, 2426453259u, 651798603u, 3888114699u, 0u },
	{ 3405997131u, 3634933003u, 855498827u, 3953114123u, 0u }
};

// Globals this unit owns, read from the retail image.
// retail 0x012C233C: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012C233C@@3UBigObfSlot@@A")[36] =
{
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x434B300,
	0x0
};
// retail 0x012BC544: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012BC544@@3UBigObfSlot@@A")[36] =
{
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x42D1F90,
	0x0
};
// retail 0x012BE394: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012BE394@@3UBigObfSlot@@A")[36] =
{
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x42F9130,
	0x0
};
// retail 0x012BC84C: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012BC84C@@3UBigObfSlot@@A")[36] =
{
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x0,
	0x42D5E20,
	0x0
};

// retail 0x012BD774: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012BD774@@3UBigObfSlot@@A")[36] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0x42E96F0, 0
};

// retail 0x012BF440: sizeof(BigObfSlot) as the matched wrappers index it: two null hooks, 0x80 state bytes, two words
extern "C" unsigned int __identifier("?g_Slot012BF440@@3UBigObfSlot@@A")[36] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0x430E948, 0
};
