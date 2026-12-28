// cl: /O2 /GS /MD /GR- /EHsc- -Iinputs/vendor/nbench
// nbench's misc.h prototypes randnum as long(long) but nbench1.h as
// int32(int32); the body rowed at 0x008790B0 is ?d_008790b0@@YAHH@Z (int32
// is the same 32-bit step), so bind the long spelling this unit emits to it.
#pragma comment(linker, "/alternatename:?d_008790b0@@YAJJ@Z=?d_008790b0@@YAHH@Z")
#define randnum d_008790b0
extern "C" unsigned long __cdecl __identifier("?bfmeRandomPositive@@YAHH@Z")(unsigned long num) throw(...);
#define abs_randwc __identifier("?bfmeRandomPositive@@YAHH@Z")
extern "C" void __cdecl __identifier("?m@Gen_00879380@@QAEXXZ")(char *context, int errorcode) throw(...);
#define ReportError __identifier("?m@Gen_00879380@@QAEXXZ")
#include "nbench1.c"
