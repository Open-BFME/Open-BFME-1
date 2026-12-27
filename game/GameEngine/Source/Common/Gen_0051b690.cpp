// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: the 18-byte constructor tail at 0x0051B690, address-derived name.
// Converted out of game/gen_asm/d_00512e40.asm.
//
// IDENTITY IS NOT ASSERTED. The class name is the address of the body and
// nothing more: the vtable it installs (0x01105FCC, .rdata RVA 0x00D05FCC)
// has no targets/game/reverse/vtables.tsv entry, and the base body it chains to at
// 0x00490420 is itself an unnamed gen_asm dump.
//
// What the bytes say: a constructor that runs a base constructor, overwrites
// the vfptr at this+0 with 0x01105FCC, and returns this -- the standard MSVC
// most-derived constructor tail. The base call is a `call rel32` through
// incremental-link thunk 0x0001F2DA; the resolver reaches it from the
// already-pinned `?b_00490420@@YAXXZ` candidate, so no new pin was needed.
// It is spelled as a plain __cdecl call because the base body needs `this`
// in ecx and ecx already holds it there -- writing a member call instead
// would make the compiler reload ecx that retail does not reload.

extern "C" void __identifier("??0Gen_00490420@@QAE@XZ")(void) throw(...);
#define b_00490420 __identifier("??0Gen_00490420@@QAE@XZ")
extern "C" void __cdecl __identifier("??_GGen_dtor_0051bcb0@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?Rva0051B6E0Ret4@@YGXPAX@Z")();
extern "C" void __cdecl __identifier("?Rva0051BCE0@@YGXPAX@Z")();
extern "C" void __cdecl __identifier("?bfmeGo1019A@@YAXXZ")();
extern "C" void __cdecl __identifier("?Rva0051B6F0Ret8@@YGXPAX0@Z")();
extern "C" void __cdecl __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")();
const void *g_01105FCC[6] =
{
	(const void *)&__identifier("??_GGen_dtor_0051bcb0@@UAEPAXI@Z"),
	(const void *)&__identifier("?Rva0051B6E0Ret4@@YGXPAX@Z"),
	(const void *)&__identifier("?Rva0051BCE0@@YGXPAX@Z"),
	(const void *)&__identifier("?bfmeGo1019A@@YAXXZ"),
	(const void *)&__identifier("?Rva0051B6F0Ret8@@YGXPAX0@Z"),
	(const void *)&__identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")
};

struct Gen_0051b690
{
	void *ctorTail(void);
};

void *Gen_0051b690::ctorTail(void)
{
	b_00490420();
	*(unsigned *)this = (unsigned)g_01105FCC;
	return this;
}
