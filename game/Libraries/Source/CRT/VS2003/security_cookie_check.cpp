// MSVC 7.1 secchk.obj, BFME 1 RVA 0x009F74F4, between report_failure
// and the next CRT entry at 0x009F7502. The /GS epilogue passes the
// cookie in ECX and may still have a return value in EDX:EAX.
// cl: /O2 /Oy /MD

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
