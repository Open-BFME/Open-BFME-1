// cl: /O2 /MD
// Empty bodies no row claimed: a lone `ret` after int3 padding, each
// referenced from data or a code immediate (callback tables, a one-slot
// vtable at 0x0113D074, and teardowns registered with atexit by static
// initializers). Retail links without identical-COMDAT folding, so every one
// is its own body; all keep address-derived names.

void Rva004C5480Empty() {}
void Rva004E25E0Empty() {}
void Rva00642E10Empty() {}
void Rva00642E20Empty() {}
void Rva00642FB0Empty() {}
void Rva00783250Empty() {}
void Rva00783260Empty() {}
void Rva00863280Empty() {}
void Rva008717A0Empty() {}
void Rva008F9330Empty() {}
void Rva009471D0Empty() {}
void Rva009A7030Empty() {}
void Rva009A91C0Empty() {}
void Rva00C6FFB0Empty() {}
void Rva00C708B0Empty() {}
void Rva00C708C0Empty() {}
void Rva00C70AE0Empty() {}
void Rva00C70AF0Empty() {}
void Rva00C70B80Empty() {}
void Rva00C70B90Empty() {}

// Empty atexit teardowns registered by the matched initializers 0x00C6B710,
// 0x00C6C7F0 and 0x00C6DBA0 (Rva00883CF0AtexitInitializers.cpp), which
// already call them by these pinned address-derived names.
void b_00c6ffe0() {}
void b_00c70bf0() {}
void b_00c70e70() {}

// Other files register or call these bodies under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?Rva004E25E0Empty@@YAXXZ" )();
// ?g_008E25E0@@YAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?g_008E25E0@@YAXXZ" )()
{
	__identifier( "?Rva004E25E0Empty@@YAXXZ" )();
}
extern "C" void __cdecl __identifier( "?Rva008717A0Empty@@YAXXZ" )();
// _ciUserFree absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl ciUserFree()
{
	__identifier( "?Rva008717A0Empty@@YAXXZ" )();
}
