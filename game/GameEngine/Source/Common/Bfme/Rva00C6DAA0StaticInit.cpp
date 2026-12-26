// cl: /O2 /MD /DNDEBUG /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x00C6DAA0 is the dynamic initializer of the global wide string at
// 0x0130C0B0: it calls basic_string(L"false") through ILT 0x000203CE
// (0x00661750) and registers the atexit stub 0x00C70E10, which destroys the
// string through ILT 0x0003BE17 (0x004D5170). The ledger row names MSVC's
// compiler-local _$E1 via object-symbol=_$E1.
#include <string>

// 0x0130C0B0 is recorded (DIR32) as ?TheBfmeObject_00C70E10@@3VGen_00C70E10Target@@A,
// the name its consumers bind; define the storage under that symbol.
// Retire ?g_rva0130C0B0@@3VRva00C6DAA0Init@@A
extern "C" { std::basic_string<unsigned short> __identifier("?TheBfmeObject_00C70E10@@3VGen_00C70E10Target@@A")(L"false"); }
