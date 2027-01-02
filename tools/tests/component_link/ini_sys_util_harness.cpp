#include <float.h>
#include <stdio.h>
#include <string.h>
#include "Common/INIException.h"
#include "sys_util/FPUControl.h"

// Public static entry points of the parser in ini/INI.cpp.
class INI
{
public:
    static bool scanBool(const char *);
    static int scanInt(const char *);
    static unsigned int scanUnsignedInt(const char *);
    static float scanReal(const char *);
    static float scanPercentToReal(const char *);
};

int main()
{
    const unsigned int mask = _MCW_PC | _MCW_RC;
    _controlfp(_PC_53 | _RC_DOWN, mask);
    if ((_controlfp(0, 0) & mask) != (_PC_53 | _RC_DOWN)) return 1;
    setFPMode();
    if ((_controlfp(0, 0) & mask) != (_PC_24 | _RC_NEAR)) return 2;

    if (INI::scanInt("-123") != -123 || INI::scanUnsignedInt("65535") != 65535u) return 3;
    if (!INI::scanBool("yEs") || INI::scanBool("NO")) return 4;
    if (INI::scanReal("-1.25") != -1.25f || INI::scanPercentToReal("25") != 0.25f) return 5;
    try {
        INI::scanInt("invalid");
        return 6;
    } catch (const INIException &error) {
        if (error.m_argCount != 3 || !error.mFailureMessage ||
            !strstr(error.mFailureMessage, "invalid")) return 7;
    }
    puts("PASS: 0 failure(s)");
    return 0;
}
