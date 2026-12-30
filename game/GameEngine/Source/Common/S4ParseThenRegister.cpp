// Four 111-byte bodies of SAGE's INI definition-parsing shape:
//
//     void parse( INI *ini, Sink *sink )
//     {
//         T *t = new T;
//         ini->initFromINI( t, &table );
//         t->m_storage[ 1 ] = t->m_storage[ 5 ];
//         sink->m( (int)t );
//     }
//
// WHAT THE BYTES SHOW, AND WHICH NAMES ARE RECOVERED.  The third call is
// 0x008520A0 in all four, already a matched row:
// `?initFromINI@INI@@QAEXPAXPBUFieldParse@@@Z`.  It is __thiscall on the
// function's FIRST argument and takes the freshly allocated object plus a fixed
// data address -- so the second pushed dword is a parse table, one per row
// (0x0110C6CC, 0x0110C9BC, 0x0110CA40, 0x0110CBA0 as virtual addresses).  The
// fourth call is 0x00489270 in all four, also already a matched row:
// `?m@Gen_00489270@@QAEXH@Z`, __thiscall with one dword.  Its `this` is read
// from [esp+0x1C] with five dwords pushed -- the SECOND argument slot, not the
// first -- so this function takes TWO parameters and the two member calls are
// made on DIFFERENT objects.  That is the one fact about the signature that a
// caller could not have told us and the callee bytes do.
//
// BETWEEN THE TWO CALLS, ONE DWORD IS COPIED WITHIN THE NEW OBJECT: `mov
// eax,[esi+0x14] / mov [esi+4],eax`.  Both offsets are inside the allocation in
// every row, and nothing else touches the object, so the stand-in below is a
// plain dword array and the copy is spelled by index.  What those two fields
// are is not observable.
//
// THE `new` IS THE ORDINARY MSVC SEQUENCE with a default constructor and an EH
// state driven to 0 across it and back to -1 before `initFromINI` -- the
// allocation is the only thing under the unwind.  The null-allocation arm sets
// esi to zero and REJOINS the main path, so a failed allocation still runs both
// calls; the source has no null check.
//
// THE AXES ARE THE ALLOCATION SIZE, THE CONSTRUCTOR AND THE TABLE.  Retail's
// sizes are 64, 72, 80 and 64 bytes -- all imm8, which is why all four bodies
// are the same length.  Two rows allocate 64 bytes but have different
// constructors and different tables, so they stay separate types.
//
// IDENTITY IS NOT RECOVERED for the parsed classes or the tables: each is named
// after the body that uses it, the constructors are DECLARED and pinned to the
// addresses their REL32s resolve to, and the tables are extern objects of an
// INCOMPLETE type -- only their addresses are ever used, and the bytes show
// nothing about their contents.

struct FieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINI( void *what, const FieldParse *table );
};

struct Gen_00489270
{
	void m( int a );
};

class Rva00489210
{
public:
	Rva00489210();
	int *volatile m_00;
	int m_04;
	char m_08, m_09, m_0A;
	volatile int m_0C;
};

#define S4_PARSE_THEN_REGISTER( NAME, DWORDS )                                 \
	extern int g_s4Head##NAME;                                                 \
	struct S4Parsed##NAME : public Rva00489210                                 \
	{                                                                          \
		volatile int m_storage[ DWORDS - 4 ];                                  \
		S4Parsed##NAME();                                                      \
	};                                                                         \
	extern const FieldParse s4Table##NAME;                                     \
	void s4parse##NAME( INI *ini, Gen_00489270 *sink )                         \
	{                                                                          \
		S4Parsed##NAME *t = new S4Parsed##NAME;                                \
		ini->initFromINI( t, &s4Table##NAME );                                 \
		t->m_04 = t->m_storage[ 1 ];                                           \
		sink->m( (int)t );                                                     \
	}

S4_PARSE_THEN_REGISTER( 0059BDE0, 16 )
S4_PARSE_THEN_REGISTER( 0059E290, 18 )
S4_PARSE_THEN_REGISTER( 0059E860, 20 )

extern int g_s4Head0059F980;
struct S4Parsed0059F980 : public Rva00489210
{
	S4Parsed0059F980();
	int m_10;
	int m_14;
	int m_18, m_1C, m_20, m_24, m_28, m_2C, m_30, m_34, m_38;
	unsigned char m_3C, m_3D, m_3E;
};

extern const FieldParse s4Table0059F980;
void s4parse0059F980( INI *ini, Gen_00489270 *sink )
{
	S4Parsed0059F980 *t = new S4Parsed0059F980;
	ini->initFromINI( t, &s4Table0059F980 );
	t->m_04 = t->m_14;
	sink->m( (int)t );
}

S4Parsed0059BDE0::S4Parsed0059BDE0()
{
	m_storage[ 0 ] = 0;
	m_storage[ 1 ] = 30;
	m_00 = &g_s4Head0059BDE0;
	m_storage[ 2 ] = 0;
	m_storage[ 3 ] = 0;
	m_storage[ 4 ] = 0;
	m_storage[ 5 ] = 0;
	m_storage[ 6 ] = -1;
	m_storage[ 7 ] = 0;
	m_storage[ 8 ] = 0;
	m_04 = m_storage[ 1 ];
	m_storage[ 9 ] = 0;
	m_storage[ 10 ] = 0;
	m_storage[ 11 ] = 0;
	m_0C = 0;
	m_09 = 1;
}

S4Parsed0059E290::S4Parsed0059E290()
{
	m_storage[ 0 ] = 0;
	m_storage[ 1 ] = 3;
	m_00 = &g_s4Head0059E290;
	m_storage[ 2 ] = 0;
	m_storage[ 3 ] = 0;
	m_storage[ 4 ] = 0;
	m_storage[ 5 ] = 0;
	m_storage[ 6 ] = -1;
	m_storage[ 7 ] = 0;
	m_storage[ 8 ] = 0;
	m_storage[ 9 ] = 0;
	m_storage[ 10 ] = 0;
	m_storage[ 11 ] = 0;
	m_storage[ 12 ] = 0;
	m_04 = m_storage[ 1 ];
	m_storage[ 13 ] = 0;
	m_0C = 0;
	m_09 = 1;
}

S4Parsed0059E860::S4Parsed0059E860()
{
	m_storage[ 0 ] = 0;
	m_storage[ 1 ] = 5;
	m_00 = &g_s4Head0059E860;
	m_storage[ 2 ] = 0;
	m_storage[ 3 ] = 0;
	m_storage[ 4 ] = 0;
	m_storage[ 5 ] = 0;
	m_storage[ 6 ] = -1;
	m_storage[ 7 ] = 0;
	m_storage[ 8 ] = 0;
	m_storage[ 9 ] = 0;
	m_storage[ 10 ] = 0;
	m_storage[ 11 ] = 0;
	m_storage[ 12 ] = 0;
	m_storage[ 13 ] = 0;
	m_storage[ 14 ] = 0;
	m_04 = m_storage[ 1 ];
	m_storage[ 15 ] = 0;
	m_0C = 0;
	m_09 = 1;
}

S4Parsed0059F980::S4Parsed0059F980() : m_14( (m_00 = &g_s4Head0059F980, 30) )
{
	m_10 = 0;
	*reinterpret_cast<int *>( reinterpret_cast<unsigned char *>( this ) + 0x0c ) = 0;
	m_28 = 0;
	m_30 = 0;
	m_34 = 0;
	m_38 = 0;
	m_3C = 0;
	m_3D = 0;
	m_3E = 0;
	m_04 = m_14;
	m_2C = -1;
	m_09 = 1;
}

// Other files register or call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?s4parse0059F980@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createScreenFadeTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createScreenFadeTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s4parse0059F980@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}
extern "C" void __cdecl __identifier( "?s4parse0059E860@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createMainMenuScaleUpTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createMainMenuScaleUpTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s4parse0059E860@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}
extern "C" void __cdecl __identifier( "?s4parse0059BDE0@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createCountUpTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createCountUpTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s4parse0059BDE0@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}
extern "C" void __cdecl __identifier( "?s4parse0059E290@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createMainMenuMediumScaleUpTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createMainMenuMediumScaleUpTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s4parse0059E290@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0110C688, read from the retail image.
extern "C" void __identifier("??_GCountUpTransition@@UAEPAXI@Z")();
extern "C" void __identifier("?init@CountUpTransition@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?update@CountUpTransition@@UAEXH@Z")();
extern "C" void __identifier("?reverse@CountUpTransition@@UAEXXZ")();
extern "C" void __identifier("?b_0059bcd0@@YAXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?bfmeSkip@Gen_0059bce0@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s4Head0059BDE0@@3HA")[8] =
{
	(void *)&__identifier("??_GCountUpTransition@@UAEPAXI@Z"),
	(void *)&__identifier("?init@CountUpTransition@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?update@CountUpTransition@@UAEXH@Z"),
	(void *)&__identifier("?reverse@CountUpTransition@@UAEXXZ"),
	(void *)&__identifier("?b_0059bcd0@@YAXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?bfmeSkip@Gen_0059bce0@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110C994, read from the retail image.
extern "C" void __identifier("??_GMainMenuMediumScaleUpTransition@@MAEPAXI@Z")();
extern "C" void __identifier("?init@Rva0059E320MainMenuMediumInit@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?update@MainMenuMediumScaleUpTransition@@UAEXH@Z")();
extern "C" void __identifier("?reverse@MainMenuMediumScaleUpTransition@@UAEXXZ")();
extern "C" void __identifier("?draw@MainMenuMediumScaleUpTransition@@UAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?invokeMemberFourth@VirtualSlot2MemberCallThunk@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s4Head0059E290@@3HA")[8] =
{
	(void *)&__identifier("??_GMainMenuMediumScaleUpTransition@@MAEPAXI@Z"),
	(void *)&__identifier("?init@Rva0059E320MainMenuMediumInit@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?update@MainMenuMediumScaleUpTransition@@UAEXH@Z"),
	(void *)&__identifier("?reverse@MainMenuMediumScaleUpTransition@@UAEXXZ"),
	(void *)&__identifier("?draw@MainMenuMediumScaleUpTransition@@UAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?invokeMemberFourth@VirtualSlot2MemberCallThunk@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110C9F8, read from the retail image.
extern "C" void __identifier("??_GMainMenuScaleUpTransition@@MAEPAXI@Z")();
extern "C" void __identifier("?init@MainMenuScaleUpTransition@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?update@MainMenuScaleUpTransition@@UAEXH@Z")();
extern "C" void __identifier("?m@Gen_0059e6d0@@QAEXXZ")();
extern "C" void __identifier("?draw@Rva0059E6E0MainMenuScaleUp@@QAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?invokeMemberFifth@VirtualSlot2MemberCallThunk@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s4Head0059E860@@3HA")[8] =
{
	(void *)&__identifier("??_GMainMenuScaleUpTransition@@MAEPAXI@Z"),
	(void *)&__identifier("?init@MainMenuScaleUpTransition@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?update@MainMenuScaleUpTransition@@UAEXH@Z"),
	(void *)&__identifier("?m@Gen_0059e6d0@@QAEXXZ"),
	(void *)&__identifier("?draw@Rva0059E6E0MainMenuScaleUp@@QAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?invokeMemberFifth@VirtualSlot2MemberCallThunk@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110CB6C, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_0059f950@@UAEPAXI@Z")();
extern "C" void __identifier("?init@Rva0059F720FadeColor@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?set@Rva0059F890@@QAEXH@Z")();
extern "C" void __identifier("?reverse@Rva0059F8D0Transition@@QAEXXZ")();
extern "C" void __identifier("?bfmeDraw1293@BfmeOverlay1293@@QAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?invokeMemberSixth@VirtualSlot2MemberCallThunk@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s4Head0059F980@@3HA")[8] =
{
	(void *)&__identifier("??_GGen_dtor_0059f950@@UAEPAXI@Z"),
	(void *)&__identifier("?init@Rva0059F720FadeColor@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?set@Rva0059F890@@QAEXH@Z"),
	(void *)&__identifier("?reverse@Rva0059F8D0Transition@@QAEXXZ"),
	(void *)&__identifier("?bfmeDraw1293@BfmeOverlay1293@@QAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?invokeMemberSixth@VirtualSlot2MemberCallThunk@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110C6CC, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s4Table0059BDE0@@3UFieldParse@@B")[12] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x0110C9BC, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s4Table0059E290@@3UFieldParse@@B")[12] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x0110CA40, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s4Table0059E860@@3UFieldParse@@B")[12] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x0110CBA0, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s4Table0059F980@@3UFieldParse@@B")[16] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)"FadeColor", (void *)&__identifier("?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x30,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
