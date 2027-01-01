// cl: /DNDEBUG /MD /EHsc
// The AptBoolean members that retail has out of line.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "../AptValue.h"

// RVA 0x008D2A90, slot 2: back onto the free list.
void AptBoolean::slotAt08()
{
	m_next = (AptBoolean *)g_rva008D2A80;
	g_rva008D2A80 = (Rva008D2A80 *)this;
}

// RVA 0x00899650, slot 3.
int AptBoolean::slotAt0C()
{
	return 0;
}

// RVA 0x00899660, slot 4.
AptValue *AptBoolean::slotAt10(int)
{
	return 0;
}

// RVA 0x008D2A80, slot 12: back onto the free list.
void AptBoolean::slotAt30()
{
	m_next = (AptBoolean *)g_rva008D2A80;
	g_rva008D2A80 = (Rva008D2A80 *)this;
}

// RVA 0x008996B0, the factory. The same statements as createInline in the
// header; calling it from here changes the prologue.
//
// RETAINED alias -- deleting it is not possible from this file.
//
// A = ?d_008996b0@@YAXXZ is referenced by five TUs outside this file, each of
// which declares `void __cdecl d_008996b0(void);` and calls it through a
// __cdecl pointer cast, so each object emits A and none emits B:
//   Rva008C72D0LessThanZero.cpp:53,79      BfmeRva008C7490SwapTop.cpp:21,38
//   AptActionInterpreterEquals.cpp:46,68    AptActionInterpreterLessThan.cpp:44,63
//   AptActionInterpreterLogicalOr.cpp:50,76
// This TU DEFINES B and references no A, so no edit confined to this file can
// change what those objects reference; only this directive binds them here.
//
// Measured with a real link.exe (Vc7 /NODEFAULTLIB /DLL /NOENTRY) of
// AptBooleanCreate.obj + Rva008C72D0LessThanZero.obj, all other externs
// stubbed-out by omission:
//   with this pragma:    ?d_008996b0@@YAXXZ resolves (no LNK2019 for it)
//   with it deleted:     error LNK2019: unresolved external symbol
//                        "void __cdecl d_008996b0(void)" (?d_008996b0@@YAXXZ)
// Adding game/gen_asm/d_00894a90.obj (whose PROC at line 1313 still defines A,
// a dump whose ledger row was retired -- deleted_rows.csv:25241) makes the
// deleted-pragma link succeed again, but only by binding the five callers to
// that identity-less duplicate of the same 184 bytes.  Both bodies must not
// coexist: retail links without COMDAT folding and defines 0x008996B0 once.
//
// Proven caller-side fix (compiled with cl 7.1: the object then references B and
// not A; no union and no new member needed, because Create is a __cdecl static):
//   class AptBoolean : public AptValue
//   { public: static AptBoolean *Create(bool value); /* ... */ };
//   result = ((AptValue *(__cdecl *)(unsigned char))AptBoolean::Create)(v);
// Retire this alias in the same commit that edits those five call sites, drops
// symbols.csv:80379, and deletes the orphan PROC in
// game/gen_asm/d_00894a90.asm.
#pragma comment(linker, "/alternatename:?d_008996b0@@YAXXZ=?Create@AptBoolean@@SAPAV1@_N@Z")

AptBoolean *AptBoolean::Create(bool value)
{
	AptBoolean *object = (AptBoolean *)g_rva008D2A80;
	if (object != 0)
	{
		g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptBoolean(value);
}

// RVA 0x008995E0 is an out-of-line copy of the constructor, which the header
// defines inline: retail had at least one caller that did not inline it.
// That caller is not known. The function below stands in for it so that the
// compiler emits the copy; inline expansion is off for its body only, and
// the constructor's own body, defined in the header, still has the base
// constructor and the registry insert inline.
inline void *__cdecl operator new(unsigned int, void *storage) { return storage; }
#pragma inline_depth(0)
// ?emitAptBooleanConstructor@@YAXPAX_N@Z absent-from-retail
void emitAptBooleanConstructor(void *storage, bool value)
{
	::new (storage) AptBoolean(value);
}
#pragma inline_depth()
