// cl: /DNDEBUG /MD /EHsc

// The popup's animation switch at VA 0x012F3690 (Zero Hour's useAnimation in
// GUICallbacks/ControlBarPopupDescription.cpp). The popup bodies that read it,
// including ControlBar::hideBuildTooltipLayout, live in
// ControlBarPopupDescription.cpp; this unit keeps the data row's definition.

typedef bool Bool;

Bool g_bfmeReadyPT;                                          // 0x012F3690

// The three unowned cells that bracket it, all zero in retail .data and each
// bounded by the next recorded datum: 0x012F368C by g_bfmeReadyPT,
// 0x012F3694 by 0x012F3698, and 0x012F3698 by g_Va012F36AC at 0x012F36AC
// (measured 20 zero bytes, but an unsigned int per its own mangling).
class Glo012F368CType;
Glo012F368CType *Glo012F368C;                                // 0x012F368C
int bfmeIdCWD;                                               // 0x012F3694
unsigned int bfmeFlagCWD;                                    // 0x012F3698
