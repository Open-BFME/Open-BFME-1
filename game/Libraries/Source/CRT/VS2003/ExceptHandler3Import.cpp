// cl: /O2 /MD
// MSVCR71.dll _except_handler3 import stub at 0x009F6C50: FF 25 [IAT].
// A CRT member (msvcrt.lib, MSVCR71.dll import object); it sat among the
// import stubs of WWLib/Rva009F6C40ImportStubs.cpp.
// _except_handler3 is the four-argument x86 SEH dispatcher registered by
// the original __SEH_prolog; excpt.h supplies its public disposition and
// exception/context types. The strong IAT cell is owned by msvcrt.lib.
#include <excpt.h>
extern "C" EXCEPTION_DISPOSITION (__cdecl *_imp___except_handler3)(
    _EXCEPTION_RECORD *, void *, _CONTEXT *, void *);
extern "C" EXCEPTION_DISPOSITION __cdecl _except_handler3(
    _EXCEPTION_RECORD *record, void *frame, _CONTEXT *context, void *dispatcher)
{
    return _imp___except_handler3(record, frame, context, dispatcher);
}
