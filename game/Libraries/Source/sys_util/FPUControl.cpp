// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /O2
#include "FPUControl.h"
#include <float.h>

// Retail RVA 0x008FC4C0 and WorldBuilder RVA 0x001407D0.
// Both select round-to-nearest and 24-bit precision.
void setFPMode()
{
    _fpreset();
    unsigned int mode = _statusfp();
    mode = (mode & ~_MCW_RC) | (_RC_NEAR & _MCW_RC);
    mode = (mode & ~_MCW_PC) | (_PC_24 & _MCW_PC);
    _controlfp(mode, _MCW_PC | _MCW_RC);
}
