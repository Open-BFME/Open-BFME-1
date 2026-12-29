// cl: /EHs-c-
//
// Three more single-vptr forwarding constructors of the shape this slice is
// full of -- one of them the FIFTH level of the chain
// game/GameEngine/Source/Common/T4ForwardingCtorChainL1.cpp..L3.cpp and
// U4ForwardingCtorChainL4.cpp walk up.  Each level is its own translation unit
// because MSVC 7.1 inlines a callee defined alongside its caller and retail
// keeps a `call`.
//
// Retail, the one-argument arity (0x006054C0 and 0x0060D640, 25 bytes):
//
//     mov eax,[esp+4] / push esi / push eax / mov esi,ecx
//     call <BASE CTOR>
//     mov [esi],<VFT>
//     mov eax,esi / pop esi / ret 4
//
// Retail, the two-argument arity (0x00602E80, 32 bytes):
//
//     mov eax,[esp+8] / push esi / mov esi,ecx / mov ecx,[esp+8]
//     push eax / push ecx / mov ecx,esi
//     call <BASE CTOR>
//     mov [esi],<VFT>
//     mov eax,esi / pop esi / ret 8
//
// WHAT THE BYTES SHOW.  `mov esi,ecx` ... `mov eax,esi` before a `ret` that
// pops the arguments is a __thiscall returning its receiver: a constructor.
// Every argument is re-pushed UNCHANGED and never read, so the body forwards
// its whole parameter list to one base and does nothing else.  Exactly ONE
// constant store survives, at offset 0.  Following T1BaseForwardingCtors.cpp's
// reading -- MSVC 7.1 elides only the PRIMARY base's own vptr store, so a
// secondary base's store would survive -- one store at 0 and none elsewhere
// means ONE base, at offset 0, and the class owns exactly one vptr.  No
// derived-to-base adjustment (`test/je/lea/jmp/xor`) is emitted for the
// forwarded pointer either, which is the same fact read a second way.
//
// 0x006054C0's BASE IS ANOTHER ROW OF THE CHAIN.  Its REL32 resolves to
// 0x00605100, the copy constructor U4ForwardingCtorChainL4.cpp landed, whose
// own base is 0x00604E90 from T4PlainFieldCtors.cpp.  That makes five levels
// stacked here, each an out-of-line `call` into the next: 0x00604E90 ->
// 0x00605100 -> 0x006054C0.  Its argument is therefore spelled as a reference
// to its own class, as the callee's is.
//
// THE OTHER TWO BASES ARE OUTSIDE THIS SLICE and are declared under their
// matched ledger names: 0x0061BF00 is LivingWorldSound( const AsciiString & )
// (INILivingWorldSound.cpp) and 0x00113DA0 is DrawableModule( Thing *,
// const ModuleData * ) (DrawableModuleConstructor.cpp).
//
// THE IDENTITY OF THE DERIVED CLASSES IS NOT RECOVERED.  Their names are
// derived from an address, and each
// vftable dword is a DIR32 operand copied from retail: three distinct
// addresses, so three distinct classes, and nothing more.

// ------------------------------------------------------- bases, declared only

// 0x00604E90 -- game/GameEngine/Source/Common/T4PlainFieldCtors.cpp
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_0060f5e0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGo938H@@YIXPAVBfmeThing938H@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0061BA30Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSaveBI@BfmeHostBI@@QAEXPAVBfmeAgentBI@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_001249e0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva00113990Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00113E50Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00602f30@@UAEPAXI@Z")() throw(...);

class T4Ctor00604E90
{
public:
	T4Ctor00604E90( const T4Ctor00604E90 &other );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	virtual void t4() = 0;
	virtual void t5() = 0;
	virtual void t6() = 0;
	virtual void t7() = 0;
	void *m_field04;
};

// 0x00605100 -- game/GameEngine/Source/Common/U4ForwardingCtorChainL4.cpp
class U4Ctor00605100 : public T4Ctor00604E90
{
public:
	U4Ctor00605100( const U4Ctor00605100 &other );
	void *m_field08;
};

// 0x0061BF00, matched in INILivingWorldSound.cpp
class AsciiString;
class LivingWorldSound
{
public:
	LivingWorldSound( const AsciiString &name );
	BFME_TABLE_BASE
	virtual void u0() = 0;
	virtual void u1() = 0;
	virtual void u2() = 0;
	virtual void u3() = 0;
};

// 0x00113DA0, matched in DrawableModuleConstructor.cpp
class Thing;
class ModuleData;
class DrawableModule
{
public:
	DrawableModule( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_BASE
	virtual void t0() = 0;
	virtual void t1() = 0;
	virtual void t2() = 0;
	virtual void t3() = 0;
	virtual void t4() = 0;
	virtual void t5() = 0;
	virtual void t6() = 0;
	virtual void t7() = 0;
};

// ------------------------------------------------------------------ the rows

class U4Ctor006054C0 : public U4Ctor00605100
{
public:
	BFME_TABLE_SLOT( t0, T4Ctor00604E90, "??_GGen_dtor_001249e0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( t1, T4Ctor00604E90, "?Rva00113990Noop@@YAXXZ" )
	BFME_TABLE_SLOT( t2, T4Ctor00604E90, "?name@Rva00113E50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( t3, T4Ctor00604E90, "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )
	virtual void t4() = 0;
	BFME_TABLE_SLOT( t5, T4Ctor00604E90, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( t6, T4Ctor00604E90, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( t7, T4Ctor00604E90, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	U4Ctor006054C0( const U4Ctor006054C0 &other );
};

U4Ctor006054C0::U4Ctor006054C0( const U4Ctor006054C0 &other )
	: U4Ctor00605100( other )
{
}

class U4Ctor0060D640 : public LivingWorldSound
{
public:
	BFME_TABLE_SLOT( u0, LivingWorldSound, "??_GGen_dtor_0060f5e0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( u1, LivingWorldSound, "?bfmeGo938H@@YIXPAVBfmeThing938H@@@Z" )
	BFME_TABLE_SLOT( u2, LivingWorldSound, "?name@Rva0061BA30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( u3, LivingWorldSound, "?bfmeSaveBI@BfmeHostBI@@QAEXPAVBfmeAgentBI@@@Z" )
	U4Ctor0060D640( unsigned int a );
};

U4Ctor0060D640::U4Ctor0060D640( unsigned int a )
	: LivingWorldSound( *(const AsciiString *)a )
{
}

class U4Ctor00602E80 : public DrawableModule
{
public:
	BFME_TABLE_SLOT( t0, DrawableModule, "??_GGen_dtor_00602f30@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( t1, DrawableModule, "?Rva00113990Noop@@YAXXZ" )
	BFME_TABLE_SLOT( t2, DrawableModule, "?name@Rva00113E50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( t3, DrawableModule, "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )
	virtual void t4() = 0;
	BFME_TABLE_SLOT( t5, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( t6, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( t7, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	U4Ctor00602E80( void *a, const void *b );
};

U4Ctor00602E80::U4Ctor00602E80( void *a, const void *b )
	: DrawableModule( (Thing *)a, (const ModuleData *)b )
{
}
