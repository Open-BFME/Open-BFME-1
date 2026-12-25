// Four constructors -- three of 95 bytes and one of 98 -- that make two
// no-argument calls and then publish a freshly allocated object into a global:
//
//     X::X()
//     {
//         first();
//         second();
//         g = new Y;
//     }
//
// WHAT THE BYTES SHOW.  `mov esi,ecx` at the top and `mov eax,esi` at the
// bottom: `this` is saved and RETURNED, which is what makes these constructors
// rather than ordinary __thiscall members.  Nothing is pushed before either of
// the two leading calls and neither pops, so both take no arguments.  Then the
// plain MSVC `new`: size to the __cdecl allocator, null test, EH state to 0, a
// __thiscall constructor with no arguments, `xor eax,eax` on the null arm -- and
// the result, whichever arm produced it, stored straight to a fixed address.
// The store is `a3 <addr>`, an eax-to-absolute move, so the global is a plain
// pointer variable and not a member of anything.
//
// THE EH STATE NEVER LEAVES -1 FOR THE TWO LEADING CALLS.  It is driven to 0
// only across the allocation and constructor of Y.  Whatever the two calls do,
// nothing they leave behind needs unwinding -- that is the reading the state
// order gives, and it is the reason the two calls sit in the flat part of the
// body.
//
// WHAT THE BYTES CANNOT DECIDE -- AND THIS ONE WAS MEASURED.  The FIRST call
// has `this` still live in ecx, so it is equally consistent with a __cdecl free
// function and with a no-argument __thiscall BASE constructor: compiled both
// ways, MSVC 7.1 emits the same 95 bytes, because it reuses the incoming ecx
// rather than reloading it from esi.  The free-function spelling is used below
// because it asserts less -- one callee instead of one callee plus an
// inheritance relationship.  The four first-callees do cluster (0x005DEEE0,
// 0x005DEF70, 0x005DF120, 0x005DF2D0), which is suggestive of a family of base
// constructors, but suggestive is not decided.  The SECOND call is not
// ambiguous in the same way and is the SAME address in all four bodies,
// 0x005F40C0, so it is declared once.
//
// THE AXES ARE THE FIRST CALLEE, THE GLOBAL, AND THE ALLOCATED CLASS.  Retail's
// four allocation sizes are 44, 92, 44 and 416 bytes; the one that overflows an
// imm8 is the 98-byte body.  Two rows allocate 44 bytes AND call the same
// constructor 0x0090F650, so they allocate ONE class -- shared here rather than
// duplicated -- but they publish into DIFFERENT globals, so the globals stay
// four separate declarations.
//
// Publisher identities remain address-derived. Retail constructor evidence
// identifies PointGroupClass and StreakLineClass; local allocation views retain their pins.

void s4Second( void );

#define S4_MADE_CLASS( CTOR, DWORDS )                                          \
	struct S4Made##CTOR                                                        \
	{                                                                          \
		int m_storage[ DWORDS ];                                               \
		S4Made##CTOR();                                                        \
	};

S4_MADE_CLASS( 0090F650, 11 )
S4_MADE_CLASS( 00912580, 23 )
S4_MADE_CLASS( 0091A730, 104 )

#define S4_CTOR_THEN_PUBLISH( NAME, MADE, TYPE, GLOBAL )                                     \
	void s4First##NAME( void );                                                \
	extern TYPE *GLOBAL;                                       \
	struct S4Publisher##NAME                                                   \
	{                                                                          \
		S4Publisher##NAME();                                                   \
	};                                                                         \
	S4Publisher##NAME::S4Publisher##NAME()                                     \
	{                                                                          \
		s4First##NAME();                                                       \
		s4Second();                                                            \
		GLOBAL = reinterpret_cast<TYPE *>(new S4Made##MADE);                                     \
	}

class Gen0090F680;
class PointGroupClass;
class StreakLineClass;

Gen0090F680 *TheGen012F6D88 = 0;
PointGroupClass *TheBfmeSecondManager = 0;
Gen0090F680 *TheGen012F6DFC = 0;
StreakLineClass *g_rva005F7FA0Resource = 0;

S4_CTOR_THEN_PUBLISH( 005F2D80, 0090F650, Gen0090F680, TheGen012F6D88 )
S4_CTOR_THEN_PUBLISH( 005F36D0, 00912580, PointGroupClass, TheBfmeSecondManager )
S4_CTOR_THEN_PUBLISH( 005F6590, 0090F650, Gen0090F680, TheGen012F6DFC )
S4_CTOR_THEN_PUBLISH( 005F8540, 0091A730, StreakLineClass, g_rva005F7FA0Resource )

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0S4Made00912580@@QAE@XZ=??0PointGroupClass@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0S4Made0091A730@@QAE@XZ=??0StreakLineClass@@QAE@XZ")
#pragma comment(linker, "/alternatename:?s4First005F2D80@@YAXXZ=?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")
#pragma comment(linker, "/alternatename:?s4First005F36D0@@YAXXZ=?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")
#pragma comment(linker, "/alternatename:?s4First005F6590@@YAXXZ=?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")
#pragma comment(linker, "/alternatename:?s4First005F8540@@YAXXZ=?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")
