# 0x00651840 is OverallStats::OverallStats, not an anonymous scalar-field constructor

Retail evidence, re-derived from `inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`
(image base 0x400000; RVA = VA - 0x400000). The old ledger name was
`??0Rva00651840@@QAE@XZ` (R3ScalarFieldConstructors2.cpp); the new name is
`??0OverallStats@@QAE@XZ`.

## The body

    +0000 8b c1          mov  eax, ecx
    +0002 33 c9          xor  ecx, ecx
    +0004 89 48 10       mov  [eax+0x10], ecx
    +0007 89 08          mov  [eax], ecx
    +0009 89 48 14       mov  [eax+0x14], ecx
    +000c 89 48 04       mov  [eax+4], ecx
    +000f 89 48 18       mov  [eax+0x18], ecx
    +0012 89 48 08       mov  [eax+8], ecx
    +0015 89 48 1c       mov  [eax+0x1c], ecx
    +0018 89 48 0c       mov  [eax+0xc], ecx
    +001b c3             ret

28 bytes: four pairs that zero `+0x10+4i` and then `+4i`. That is Generals'
`OverallStats::OverallStats()` (`Generals/Code/GameEngine/Source/GameClient/GUI/
GUICallbacks/Menus/WOLWelcomeMenu.cpp`), `for (i < STATS_MAX) wins[i] = losses[i] = 0;`
with `STATS_MAX` 4, `wins` at +0x00 and `losses` at +0x10 (struct in Generals'
`GameNetwork/GameSpy/MainMenuUtils.h`).

## Who constructs with it

ILT 0x00034E00 is the only thunk that jumps to 0x00651840. Seven retail dynamic
initializers are `mov ecx, block; jmp 0x00034E00` (rows in
`StaticInit/Rva00C6BC70BlockInitializers.cpp`):

- 0x00C6BBA0, 0x00C6BBB0, 0x00C6BBC0 construct VA 0x012F48CC, 0x012F48EC, 0x012F490C;
- 0x00C6BC70, 0x00C6BC80, 0x00C6BC90, 0x00C6BCA0 construct VA 0x012F4A10, 0x012F4A30,
  0x012F4A50, 0x012F4A70.

The first three blocks are the three 32-byte statics the matched
`?calcPercent@@YA?AVUnicodeString@@ABUOverallStats@@HV1@@Z` (0x0050B200, the Generals
WOLWelcomeMenu twin in WOLWelcomeOverallStats.cpp) indexes as `wins[n]` and
`losses[n]`: `mov ecx,[eax*4+0x012F48CC]` / `mov edx,[eax*4+0x012F48DC]` at +0x2A/+0x31,
and the same pairs at 0x012F48EC/FC and 0x012F490C/1C. Those are Generals'
`static OverallStats s_statsUSA, s_statsChina, s_statsGLA;`. Retail had no
identical-code folding, so one constructor body means one class for all seven blocks.

## Name check

`tools/ilt_oracle.py check '??0OverallStats@@QAE@XZ' 0x00651840` is CONFIRMED (exact)
at ILT slot 42495 (window 25574-25588), and the same check CONTRADICTS
`??0Rva00651840@@QAE@XZ`.

## Consumers

`WOLWelcomeOverallStats.cpp` declares the Generals `OverallStats` and references
`??0OverallStats@@QAE@XZ`, which nothing defined (link queue #12 at census e646f34103,
1,440 B, `unresolved`). The seven initializers now construct `OverallStats` by that name.
The body's TU stays R3ScalarFieldConstructors2.cpp; retail places it between
PersistentStorageThread.cpp's 0x00651810 callback and its STLport COMDATs, so a later
home is a placement question, not an identity one.
