// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: three more bodies of the INI definition-parsing family that
// S4ParseThenRegisterWithFields.cpp describes (allocate a derived record whose
// constructor is inlined after the shared base constructor 0x00489210, fill it
// through INI::initFromINI, copy +0x14 into +4 again, hand it to the sink at
// 0x00489270).  These three allocate 0x28..0x38 bytes and write more fields;
// each constructor repeats retail's store order .  Identity of the derived
// classes, their +0 pointers and their tables is not recovered: every name is
// address-derived and the data objects are extern declarations.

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
	int *m_00;
	int m_04;
	char m_08, m_09, m_0A;
	int m_0C;
};

#define S5_PARSE( NAME, INIT, BODY, FIELDS )                                         \
	extern int g_s5Head##NAME;                                                 \
	extern const FieldParse s5Table##NAME;                                     \
	struct S5Built##NAME : public Rva00489210                                  \
	{                                                                          \
		FIELDS                                                                 \
		S5Built##NAME() INIT { BODY }                                          \
	};                                                                         \
	void s5parse##NAME( INI *ini, Gen_00489270 *sink )                         \
	{                                                                          \
		S5Built##NAME *t = new S5Built##NAME;                                  \
		ini->initFromINI( t, &s5Table##NAME );                                 \
		t->m_04 = t->m_14;                                                     \
		sink->m( (int)t );                                                     \
	}

#define S5_PARSE_TWO( NAME, MIDBODY, BODY, FIELDS )                            	extern int g_s5Head##NAME;                                                 	extern const FieldParse s5Table##NAME;                                     	struct S5Mid##NAME : public Rva00489210                                    	{                                                                          		FIELDS                                                                 		S5Mid##NAME() { MIDBODY }                                              	};                                                                         	struct S5Built##NAME : public S5Mid##NAME                                  	{                                                                          		S5Built##NAME() { BODY }                                               	};                                                                         	void s5parse##NAME( INI *ini, Gen_00489270 *sink )                         	{                                                                          		S5Built##NAME *t = new S5Built##NAME;                                  		ini->initFromINI( t, &s5Table##NAME );                                 		t->m_04 = t->m_14;                                                     		sink->m( (int)t );                                                     	}

// 0x0059D9E0 160 B, 0x38 bytes
S5_PARSE( 0059D9E0, ,
	m_00 = &g_s5Head0059D9E0; m_10 = 0; m_14 = 30; m_04 = m_14; m_0C = 0; m_28 = 0; m_2C = -1; m_09 = 1; m_30 = 0; m_34 = 0;,
	int m_10; int m_14; int m_18; int m_1C; int m_20; int m_24; int m_28; int m_2C; int m_30; int m_34; )

// 0x0059DE10 157 B, 0x34 bytes
S5_PARSE( 0059DE10, ,
	m_00 = &g_s5Head0059DE10; m_10 = 0; m_14 = 30; m_04 = m_14; m_0C = 0; m_28 = 0; m_2C = -1; m_09 = 1; m_30 = 0;,
	int m_10; int m_14; int m_18; int m_1C; int m_20; int m_24; int m_28; int m_2C; int m_30; )

// Same family, but 0x0059FB50 stores Rva0059FB40TailDtor's own vftable
// (retail VA 0x0110CBEC; the derived destructor at 0x0059FB40 re-seats [ecx] to
// it).  That table is a COMDAT emitted by VptrTailJumpDestructors.cpp and C++
// has no expression for a vftable address, so it is spelled by its decorated
// symbol with __identifier, the convention BfmeConv2067.cpp uses for this
// family, instead of by a stand-in name.
#define S5_PARSE_VFT( NAME, BODY, FIELDS )                                       \
	extern "C" int __identifier("??_7Rva0059FB40TailDtor@@6B@");               \
	extern const FieldParse s5Table##NAME;                                     \
	struct S5Built##NAME : public Rva00489210                                  \
	{                                                                          \
		FIELDS                                                                 \
		S5Built##NAME() { BODY }                                               \
	};                                                                         \
	void s5parse##NAME( INI *ini, Gen_00489270 *sink )                         \
	{                                                                          \
		S5Built##NAME *t = new S5Built##NAME;                                  \
		ini->initFromINI( t, &s5Table##NAME );                                 \
		t->m_04 = t->m_14;                                                     \
		sink->m( (int)t );                                                     \
	}

// 0x0059FB50 157 B, 0x28 bytes
S5_PARSE_VFT( 0059FB50,
	m_00 = &__identifier("??_7Rva0059FB40TailDtor@@6B@"); m_10 = 0; m_14 = 30; m_18 = 7; m_1C = 0; m_20 = 1.0f; m_24 = 0; m_04 = m_14;,
	int m_10; int m_14; int m_18; char m_1C; float m_20; char m_24; )

// Other files register or call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?s5parse0059D9E0@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createImageCrossFadeTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createImageCrossFadeTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s5parse0059D9E0@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}
extern "C" void __cdecl __identifier( "?s5parse0059DE10@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createImageFadeTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createImageFadeTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s5parse0059DE10@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}
extern "C" void __cdecl __identifier( "?s5parse0059FB50@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createSoundFadeTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createSoundFadeTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s5parse0059FB50@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0110C878, read from the retail image.
extern "C" void __identifier("??_GCrossFadeImage@@MAEPAXI@Z")();
extern "C" void __identifier("?init@Rva0059D870Fade@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?set@Rva0059D900@@QAEXH@Z")();
extern "C" void __identifier("?m@Gen_0059d940@@QAEXXZ")();
extern "C" void __identifier("?draw@Rva0059D870Fade@@UAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?invokeMemberAlternate@VirtualSlot2MemberCallThunk@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s5Head0059D9E0@@3HA")[8] =
{
	(void *)&__identifier("??_GCrossFadeImage@@MAEPAXI@Z"),
	(void *)&__identifier("?init@Rva0059D870Fade@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?set@Rva0059D900@@QAEXH@Z"),
	(void *)&__identifier("?m@Gen_0059d940@@QAEXXZ"),
	(void *)&__identifier("?draw@Rva0059D870Fade@@UAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?invokeMemberAlternate@VirtualSlot2MemberCallThunk@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110C920, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_0059dde0@@UAEPAXI@Z")();
extern "C" void __identifier("?init@CrossFadeImage@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?set@Rva0059DD30@@QAEXH@Z")();
extern "C" void __identifier("?reverse@Rva0059DD70Transition@@QAEXXZ")();
extern "C" void __identifier("?draw@FadeImage@@UAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?invokeMemberThird@VirtualSlot2MemberCallThunk@@QAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const __identifier("?g_s5Head0059DE10@@3HA")[8] =
{
	(void *)&__identifier("??_GGen_dtor_0059dde0@@UAEPAXI@Z"),
	(void *)&__identifier("?init@CrossFadeImage@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?set@Rva0059DD30@@QAEXH@Z"),
	(void *)&__identifier("?reverse@Rva0059DD70Transition@@QAEXXZ"),
	(void *)&__identifier("?draw@FadeImage@@UAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?invokeMemberThird@VirtualSlot2MemberCallThunk@@QAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

// retail 0x0110C8C0, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseMappedImage@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s5Table0059D9E0@@3UFieldParse@@B")[20] =
{
	(void *)"FadeImage", (void *)&__identifier("?parseMappedImage@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x30,
	(void *)"CrossFadeImage", (void *)&__identifier("?parseMappedImage@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x34,
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x0110C948, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseMappedImage@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s5Table0059DE10@@3UFieldParse@@B")[16] =
{
	(void *)"FadeImage", (void *)&__identifier("?parseMappedImage@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x30,
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};

// retail 0x0110CC38, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")();
// retail 0x012A833C
const char *g_Rva012A833CNames[4] = { "Tactical", "World", "Shell", 0 };
extern "C" void * const __identifier("?s5Table0059FB50@@3UFieldParse@@B")[20] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)"ViewsToFade", (void *)&__identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z"), (void *)g_Rva012A833CNames, (void *)0x18,
	(void *)"LeaveSilent", (void *)&__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x1C,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
