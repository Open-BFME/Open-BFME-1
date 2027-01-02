// MSVC 7.1 secchk.obj, BFME 1 RVA 0x009F74F4, between report_failure
// and the next CRT entry at 0x009F7502. The /GS epilogue passes the
// cookie in ECX and may still have a return value in EDX:EAX.
// cl: /O2 /Oy /MD

extern "C" void __cdecl __security_init_cookie(void);

// The member's third piece is the pointer that makes startup run
// __security_init_cookie. In msvcrt.lib's secchk.obj it is a static named
// init_cookie, alone in .CRT$XCAA. The linker sorts that directly after
// __xc_a, so _initterm calls it before any other C++ initializer. Retail has
// the slot at VA 0x012A5104, and nothing else in the image refers to the
// initializer. Evidence: identity_evidence/012a5104-secchk-init-cookie.md.
#pragma data_seg(".CRT$XCAA")
extern "C" { static void (__cdecl *init_cookie)(void) = __security_init_cookie; }
#pragma data_seg()

extern "C" unsigned long __security_cookie;
extern "C" void __cdecl report_failure();

extern "C" __declspec(noinline) void __fastcall __security_check_cookie(unsigned long cookie)
{
    // A C++ return makes VC7.1 put the failure jump before the return.
    // Keep the fast path frameless and let the compiler tail-call the reporter.
    if (cookie == __security_cookie) {
        __asm ret
    }
    report_failure();
}
