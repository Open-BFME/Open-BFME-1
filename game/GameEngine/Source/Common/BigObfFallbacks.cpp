// cl: /O1 /DNDEBUG /MD
// The 32 two-operand fallbacks of the obfuscated hook wrappers in BigObfHookWrappers.cpp
// and the two transforms they call, 0x00061720 (unmask) and 0x00061900 (mask).
//
// Every name is derived from an address. The Open-BFME-2 twins of these bodies are matched
// in its BigObfFallbacks.cpp. The marker blocks open and close every body; their label
// reference makes VC7.1 keep the whole function unoptimized, which is why locals live in
// the frame and constant conditions are tested. The one-letter local names decide the
// frame layout.
//
// Retail's register-to-register instructions here have encodings VC7.1 does not emit.
// The compiled object goes through tools/marker_reencode.py, which lists these 34
// addresses and says why.

struct ObfFallbackCtx
{
	char m_pad[ 0x14 ];
	unsigned int m_mask, m_18, m_1c, m_20, m_24, m_28, m_2c, m_30, m_34;
};

void __cdecl j_000091e2( void );
void __cdecl j_0000b2b2( void );
void __cdecl j_0000bf41( void );
void __cdecl j_00010ca3( void );
void __cdecl j_000115e5( void );
void __cdecl j_00025716( void );
void __cdecl j_0002c7fa( void );
void __cdecl j_0002d9e3( void );
void __cdecl j_0003180e( void );
void __cdecl j_000428a2( void );
void __cdecl j_0004440e( void );
void __cdecl j_00045ed5( void );
void __cdecl j_00049224( void );
#define OBF_UNMASK ( (unsigned int (__cdecl *)( int, unsigned int ))j_0002c7fa )
#define OBF_MASK ( (unsigned int (__cdecl *)( int, unsigned int ))j_00025716 )
#define OBF_FIFTH ( (int (__cdecl *)( int, int, int, int, int ))j_00049224 )

// The two copies take up the two unused dwords in the caller's frame. Retail's functors are
// optimized for speed, unlike the bodies that call them.
#pragma optimize( "t", on )
struct Rva00061710Functor { int rva00061710( int a, int b ) { int x = a; int y = b; return y; } };
struct Rva0006CDD0Functor { int rva0006CDD0( int a, int b ) { int x = a; int y = b; return x < y; } };
struct Rva0006D5B0Functor { int rva0006D5B0( int a, int b ) { int x = a; int y = b; return x + y; } };
struct Rva0006D980Functor { int rva0006D980( int a, int b ) { int x = a; int y = b; return x; } };
struct Rva00523630Functor { short rva00523630( short a, short b ) { short x = a; short y = b; return x < y; } };
struct Rva0054AF20Functor { short rva0054AF20( short a, short b ) { short x = a; short y = b; return y; } };
struct Rva00523E10Functor { short rva00523E10( short a, short b ) { short x = a; short y = b; x += y; return x; } };
struct Rva00549BA0Functor { short rva00549BA0( short a, short b ) { short x = a; short y = b; return x >= y; } };
struct Rva005497C0Functor { int rva005497C0( int a, int b ) { int x = a; int y = b; return x >= y; } };
struct Rva0056B9E0Functor { short rva0056B9E0( short a, short b ) { short x = a; short y = b; return x; } };
struct Rva0058A060Functor { int rva0058A060( int a, int b ) { int x = a; int y = b; return x == y; } };
#pragma optimize( "", on )

#define OBF_MARK_BEGIN __asm { __asm push eax __asm mov eax, 0xCFCECDCC __asm L1: __asm mov eax, offset L1 __asm mov eax, 1 __asm mov eax, 0 __asm mov eax, 0xCFCECDCC __asm pop eax }
#define OBF_MARK_END __asm { __asm push eax __asm mov eax, 0xCFCECDCC __asm mov eax, offset L1 __asm mov eax, 0 __asm mov eax, 0 __asm mov eax, 0xCECDCCCB __asm pop eax }

#define OBF_LOAD_KEYS(ctx) \
	unsigned int g = ((ObfFallbackCtx *)(ctx))->m_mask; \
	unsigned int q = ((ObfFallbackCtx *)(ctx))->m_18; \
	unsigned int f = ((ObfFallbackCtx *)(ctx))->m_1c; \
	unsigned int u = ((ObfFallbackCtx *)(ctx))->m_20; \
	unsigned int y = ((ObfFallbackCtx *)(ctx))->m_24; \
	unsigned int w = ((ObfFallbackCtx *)(ctx))->m_28; \
	unsigned int l = ((ObfFallbackCtx *)(ctx))->m_2c; \
	unsigned int z = ((ObfFallbackCtx *)(ctx))->m_30; \
	unsigned int v = ((ObfFallbackCtx *)(ctx))->m_34;

#define OBF_ROUND1(t_) ((((t_) & g) ^ (((t_) & g) + w) * l ^ (((t_) & g) + z) * v) & ~g)
#define OBF_ROUND2(t_) ((((t_) & ~g) ^ (((t_) & ~g) + f) * q ^ (((t_) & ~g) + y) * u) & g)
#define OBF_IROUND2(t_) (((~g & (t_)) ^ ((~g & (t_)) + f) * q ^ ((~g & (t_)) + y) * u) & g)
#define OBF_MIX1(t_) (OBF_ROUND1(t_) ^ (t_))
#define OBF_IMIX2(t_) (OBF_IROUND2(t_) ^ (t_))

unsigned int __cdecl Gen00061720(int ctx, unsigned int obfuscatedValue)
{
	OBF_MARK_BEGIN
	OBF_LOAD_KEYS(ctx)
	unsigned int n = OBF_MIX1(obfuscatedValue) ^ OBF_ROUND2(OBF_MIX1(obfuscatedValue));
	OBF_MARK_END
	return n;
}

unsigned int __cdecl Gen00061900(int ctx, unsigned int clearValue)
{
	OBF_MARK_BEGIN
	OBF_LOAD_KEYS(ctx)
	unsigned int n = OBF_IMIX2(clearValue) ^ OBF_ROUND1(OBF_IMIX2(clearValue));
	OBF_MARK_END
	return n;
}


// T: the operand type; ARG: the type the called functor takes (0x00525800 calls the int one).
// KIND: 3 short, 5 int. OP: 0xe less than, 1 second operand, 2 sum, 0xd first operand,
// 0x10 equal, 0x11 greater or equal. SECOND and FIRST are the constant tests
// for "second operand" and "first operand". Retail's 0x00525590 passes 0xe with the second-operand
// functor and its test; the bytes are kept as they are.
#define OBF_FALLBACK( NAME, CONTEXT, T, ARG, KIND, OP, FUNCTOR, CALL, SECOND, FIRST ) \
int __cdecl NAME( int pA, int pB ) \
{ \
	OBF_MARK_BEGIN \
	unsigned int y = 0; \
	int w = ( (int (__cdecl *)( void ))CONTEXT )(); \
	unsigned int v = OBF_UNMASK( w, pA ); \
	unsigned int u = OBF_UNMASK( w, pB ); \
	FUNCTOR f = {}; \
	int n = (T)f.CALL( (ARG)v, (ARG)u ); \
	n = OBF_FIFTH( KIND, OP, v, u, n ); \
	if( 0 ) \
		if( v == 1 ) \
			((ObfFallbackCtx *)w)->m_18 = 0; \
	if( SECOND ) \
		n = (T)pB; \
	if( FIRST ) \
		y = v; \
	else \
		y = OBF_MASK( w, n ); \
	OBF_MARK_END \
	return y; \
}

OBF_FALLBACK( Gen00061F00, j_00045ed5, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen0006EF90, j_0002d9e3, int, int, 5, 0xe, Rva0006CDD0Functor, rva0006CDD0, 0, 0 )
OBF_FALLBACK( Gen0006F0D0, j_0002d9e3, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen0006F200, j_0002d9e3, int, int, 5, 0x2, Rva0006D5B0Functor, rva0006D5B0, 0, 0 )
OBF_FALLBACK( Gen0006F330, j_0002d9e3, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen00098C80, j_00045ed5, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen003859B0, j_00010ca3, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen00385AE0, j_00010ca3, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen003C7780, j_000428a2, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen003C78B0, j_000428a2, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen00525450, j_0004440e, short, short, 3, 0xe, Rva00523630Functor, rva00523630, 0, 0 )
OBF_FALLBACK( Gen00525590, j_0004440e, short, short, 3, 0xe, Rva0054AF20Functor, rva0054AF20, 1, 0 )
OBF_FALLBACK( Gen005256D0, j_0004440e, short, short, 3, 0x2, Rva00523E10Functor, rva00523E10, 0, 0 )
OBF_FALLBACK( Gen00525800, j_0004440e, short, int, 3, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen0054BCA0, j_0000b2b2, short, short, 3, 0x11, Rva00549BA0Functor, rva00549BA0, 0, 0 )
OBF_FALLBACK( Gen0054BDD0, j_0003180e, int, int, 5, 0xe, Rva0006CDD0Functor, rva0006CDD0, 0, 0 )
OBF_FALLBACK( Gen0054BF00, j_000091e2, int, int, 5, 0x11, Rva005497C0Functor, rva005497C0, 0, 0 )
OBF_FALLBACK( Gen0054C030, j_000091e2, short, short, 3, 0x11, Rva00549BA0Functor, rva00549BA0, 0, 0 )
OBF_FALLBACK( Gen0054C170, j_0000b2b2, short, short, 3, 0x1, Rva0054AF20Functor, rva0054AF20, 1, 0 )
OBF_FALLBACK( Gen0054C2B0, j_0003180e, int, int, 5, 0x2, Rva0006D5B0Functor, rva0006D5B0, 0, 0 )
OBF_FALLBACK( Gen0054C3E0, j_0003180e, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen0054C510, j_000091e2, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen0054C640, j_000091e2, short, short, 3, 0x1, Rva0054AF20Functor, rva0054AF20, 1, 0 )
OBF_FALLBACK( Gen0054C780, j_0003180e, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen0056C3F0, j_0000bf41, short, short, 3, 0xe, Rva00523630Functor, rva00523630, 0, 0 )
OBF_FALLBACK( Gen0056C530, j_0000bf41, short, short, 3, 0x1, Rva0054AF20Functor, rva0054AF20, 1, 0 )
OBF_FALLBACK( Gen0056C670, j_0000bf41, short, short, 3, 0x2, Rva00523E10Functor, rva00523E10, 0, 0 )
OBF_FALLBACK( Gen0056C7A0, j_0000bf41, short, short, 3, 0xd, Rva0056B9E0Functor, rva0056B9E0, 0, 1 )
OBF_FALLBACK( Gen0058C6C0, j_000115e5, int, int, 5, 0x10, Rva0058A060Functor, rva0058A060, 0, 0 )
OBF_FALLBACK( Gen0058C7F0, j_000115e5, int, int, 5, 0x1, Rva00061710Functor, rva00061710, 1, 0 )
OBF_FALLBACK( Gen0058C920, j_000115e5, int, int, 5, 0xd, Rva0006D980Functor, rva0006D980, 0, 1 )
OBF_FALLBACK( Gen00619540, j_000428a2, int, int, 5, 0x10, Rva0058A060Functor, rva0058A060, 0, 0 )
