// MSVC 7.1 secchk.obj. BFME 1 RVA 0x009F74C3 ends at the start of
// __security_check_cookie. Keep external C linkage for that separate unit.
// BFME 2 reference: e2e99959, CRT/VS2003/security_cookie_report.cpp.
// Based on the ATL atlmincrt/atlsecchk.c entry contract.
// Copyright (C) Microsoft Corporation. All rights reserved.
// cl: /O1 /G6 /MD /GX- /Iinputs/toolchains/vs2003/native/Vc7/PlatformSDK/Include
#include <windows.h>

extern "C" void __cdecl __security_error_handler(int, void *);

extern "C" void __cdecl report_failure()
{
    // Terminate even if the application's error callback raises an exception.
    __try {
        __security_error_handler(1, NULL);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
    }
    ExitProcess(3);
}
