# Lane D wave 10 round 2 — the engine vein reopens through target-owned TUs

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Sources: `StringBase.cpp`,
`unicode_string.cpp`, `coord3d.cpp`, `region.cpp` (plus everything round 1
closed: `icoord`, `region` setters, `color`, `coord2d`, `coord3d` setters,
`Xfer`, `fx_particle_system`, `matrix4d`).

Round 1's note (`20261211-laneD-wave10-engine-extent-wall.md`) is right that the
eight owned TUs are capped: under `engine-size` only three of their exports pass
both `_relocate` and `_extent`. It is not right that the vein is closed. The
blocker it named second — `target_verify._compile` refusing a game TU whose
`// cl:` line carries non-include flags — is a per-TU wall, not a family wall.

## Twenty rows landed, all from target-owned TUs

The unlock is the TU-scoped shim AGENTS.md already prefers, applied to the
engine profile: a `.cpp` under `worldbuilder/` that includes the game header and
defines the body with a `// cl:` line holding **only `-I` flags**. It compiles
under `engine-size`, which keeps assertions live — and that is what the editor
image is: `?getLength@?$StringBase@D` is 14 bytes in the editor against the
game's 14, but `?length@ICoord3D` is 155 against the game's 58, so the editor
was built with asserts on, and an assert-live compile of the *same source* is
what reproduces its bytes.

| family | rows | sizes | retail bytes |
| --- | --- | --- | --- |
| `?debugIgnoreLeaks`, `?clear`, `?concat(T)`, `?set(T)`, `?isNotNone`, `?swap` on `StringBase<char/wchar_t>` | 11 | 1–17 B | 0x12B8A0, 0x12BB50, 0x12CF80, 0x1C7C5, 0x1C7E9, 0x1C7B3, 0x1C7D7, 0x12D9A0, 0x12D4A0, 0x1E656, 0x12C070 |
| `UnicodeString` four constructors, `operator=(wchar_t)`, `operator+=(wchar_t)` | 6 | 16–30 B | 0x1EAED, 0x1EABC, 0x1EAD2, 0x1EB03, 0x1CCDA, 0x1CCFF |
| `??0Coord3D@@QAE@ABV0@@Z`, `??0Coord3D@@QAE@MMM@Z` | 2 | 25 B | 0x15008, 0x15027 |
| `??0Region3D@@QAE@ABU0@@Z` | 1 | 43 B | 0x1B870 |

Sources: `worldbuilder/Libraries/Source/string/StringBase.cpp` (new),
`worldbuilder/Libraries/Source/WWVegas/WWLib/unicode_string.cpp` (new),
`worldbuilder/Libraries/Source/Math/MathCoord3D.cpp` (grown),
`worldbuilder/Libraries/Source/Math/MathRegion3D.cpp` (new). Engine ledger
121 rows / 6,119 B → 141 / 6,491 B.

**The rule that shapes the method.** `_check_definitions` requires the compile's
authored PROC set to equal the claimed set for that source *exactly*, so each TU
may hold only the bodies that already have rows. Two consequences:

* a wholesale copy of a game TU is unusable (it authors 12–40 PROCs);
* a row is added by adding one body (or one `template ...;` explicit
  instantiation for a template member) in the same commit as the row.

That is why the twenty rows are twenty commits: it is the only order in which
every intermediate commit verifies. Continue by appending the next body to the
matching TU, or by starting a new one.

**A one-body TU for an `inline` header member needs an explicit instantiation.**
`StringBase<T>::swap` and `<wchar_t>::clear` are defined in `string_base.h`; the
minimal TU emits them with `template void StringBase<wchar_t>::clear();` and no
caller, and the PROC's listing origin is the header, which still counts as
authored because it is not the toolchain directory.

## The round-1 `-EP` "hang" is an include-path bug, not a shadow-TU limit

Round 1 wrote that a shadow TU under `build/` or `worldbuilder/` with the game
TU's include list hung `cl.exe -EP` for over four minutes and concluded that
authoring a shadow TU was the wrong fix. Measured here: `cl.exe` spins at 100%
CPU when a **quoted include does not resolve** from the shadow file's own
directory (`#include "../game/Libraries/Source/WWVegas/WWLib/string_base.h"`
from `build/wbscan/sub/` reproduced it, and the same file with `../../../game/…`
compiled in seconds). The same trap hits `#include "xfer.h"` from a
`worldbuilder/GameEngine/...` path.

Use absolute-from-root `-I` flags in the `// cl:` line instead of relative
quoted paths, exactly as the game TUs do:

    // cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common \
    //     -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib

`build.source_extra_flags` accepts those (all start with `-I`), `_compile` keeps
them, and seven overloads of `Xfer::operator==` compiled without a stall that way.

## Walls measured this round, with numbers

**1. The editor's `StringBase::Header` has `length` at +8, the game's at +4.**
Retail `?getLength@?$StringBase@D` is `8b0185c074050fb7 4008 c3` —
`movzx eax, word [eax+8]`; the game body has `+4`. Same for `?isEmpty@…` (14/22 B
with `[eax+8]`, ours `[eax+4]`), and it is why `?str@…` differs from offset 0.
This is a *layout* difference in a header both targets share,
so it blocks 23 open `StringBase` names — `getLength`, `isEmpty`, `isNotEmpty`,
`str`, `find`, `reverseFind`, `getCharAt`, `compare*`, `endsWith*`,
`startsWith*` — and no TU-scoped shim may redeclare the type. Do not respend
this; it needs a class-contract decision (`tools/class_contract.py`), not a body.

**2. `Xfer::operator==`: 8 rows at 45 against our 44, 4 rows at 65 differing in
two bytes — seven spellings, one shape.** Retail's second `XferEnum` call loads
the data argument into `eax` *before* pushing `0xc` and keeps the vtable in
`edx`; our source pushes the size and then reloads the slot (`push [esp+0xc]`)
with the vtable in `eax`. Tried and measured identical (44 B each, no variation):
`void *p = &v;` · `char *p = (char *)&v;` · `Coord2D *p = &v;` · a two-step
`void *p; p = &v;` · a pointer local through a second `void *q` · `void *const p`
· the plain `&v`. Compiling the same TU under `editor-size` (`-MD -D_AFXDLL`)
also gives 44. The 65-byte siblings (`Region3D`, `IRegion3D`, `Region2D`,
`IRegion2D`) differ only at the vtable register of the second call (`edx` vs
`eax`), offsets 26 and 35. The remaining lever is a compiler flag the profile
owns, so this is a profile decision, not a lane one.

**3. `Trig.cpp`: the editor statically linked the CRT cast-intrinsic helpers.**
Retail `?Cos`/`?Sin` are 7 B, `?Tan` 9 B, `?ACos`/`?ASin` 10 B — `fld dword
[esp+4]; call __CIcos; ret` — while our bodies are 17 B through the double CRT
entry (`sub esp,12; fld; fstp; call _cos; ...`). `#define _DLL` before
`<math.h>` does not change it. Even a byte-exact body would stop at
`_relocate`: `__CIcos` is a static-CRT body inside the editor image with no
export, no ILT thunk and no row. Same class of gap as the extent wall in round
1's note. `?deg2rad`/`?rad2deg` additionally need `__real@3c8efa35` and
`__real@42652ee0`, which are absent from the HIGHLOW table and so unwitnessable.

**4. Two byte-exact `FXParticleSystem` thunks stop on identity, not shape.**
`??0?$CategoryModuleTemplate@$07@@QAE@ABV01@@Z` (0x00036D8D) is exactly 52 B at
`engine-size` and fails only on the unexported `construct_from` shim (RVA
0x8260); `??0?$CategoryModuleTemplate@$07@@QAE@XZ` (0x00036D49) is exactly 31 B
and fails only on `??_7CategoryModuleTemplate8Sub` having no export and no
witnessed data row. That second one is one `.rdata` data row away from landing
if someone settles its HIGHLOW witnesses.

**5. The four `StringBase` constructor files are 3–8 bytes short, not padded.**
`??0?$StringBase@D@@AAE@D@Z` keeps 35 B in the editor against our 32, and
`??0Region3D`-style delegation does not close it; the substring pair (37 vs 29)
fails with `?set@?$StringBase@D@@QAEXABV1@HH@Z: call target RVA 0x19A1A5
contradicts target identity`, i.e. the editor calls a *different* `set` overload
than our header declares. `?ensureUniqueBufferOfSize` is likewise unexported.

**6. Rows that verify but cannot be rowed, because the TU authors a second PROC.**
`??0Snapshot@@QAE@ABV0@@Z` (0x00014E29, 11 B) passes the whole land path from a
`#define SNAPSHOT_CPP` TU, but that TU also emits `??_GSnapshot@@UAEPAXI@Z`
(scalar deleting destructor, emitted with the vtable) and it is not an export,
so no row can claim it and `_check_definitions` refuses the first row.
`AsciiString(const char *, int)` (26 B) and `(const AsciiString &, int, int)`
(31 B) hit the same thing through `?validate@?$StringBase@D@@ABEXXZ` and
`??1?$StringBase@D@@AAE@XZ`. A per-TU allowance for a compiler-emitted
deleting destructor would release `Snapshot`'s copy constructor.

**7. Still dead, do not retry.** `?_IsValidBlock@MemoryPool` (39 B): the operand
`?g_rva0130E9F9@@3EA` is absent from the HIGHLOW table, so it cannot be
witnessed. `?combine@RealRange@@QAEXAAU1@@Z`: 49 B here, 44 in the editor, and
the editor's calls two unexported helpers. `?isEmpty`/`?getLength`/`?str`: wall 1.
`??4?$StringBase@D@@QAEAAV0@ABV0@@Z`: calls `?set@…@@QAEXABV1@@Z` at a target
address that contradicts the export of that name.

## What to do next in this lane

1. `worldbuilder/Libraries/Source/WWVegas/WWLib/unicode_string.cpp` still has
   room: `??4UnicodeString@@QAEAAV0@PBG@Z`, `??YUnicodeString@@QAEAAV0@PBG@Z`,
   `??YUnicodeString@@QAEAAV0@ABV0@@Z`, `??1UnicodeString@@QAE@XZ`,
   `?format@UnicodeString@@QAAXV1@ZZ` and `?translate@UnicodeString@@QAEXABVAsciiString@@@Z`
   are open in that family; append one body per commit and check each with
   `worldbuilder.py probe` before `land`. The two `wcslen` bodies need
   `_DLL` + the MSVCR71 `wcslen` IAT cell to be resolvable; `?translate` calls
   `?format@…@@QAAXV1@ZZ`, so it lands only after that row.
2. `AsciiString`'s three ctors are one `??_G`-style allowance away: their game
   rows live in `StringBaseCharConstructor.cpp` and `WindowManager_update.cpp`.
3. The 23 `StringBase` names behind wall 1 are the largest single block left in
   this target; they need `class_contract.py`, not a lane.

## Reproduce

Scratch drivers were untracked under `build/wbscan/` (`prefilter.tsv`,
`scan4.py`, `one.py`) and are gone with `build/`. The method is four steps:
join the 1,824 non-forwarder exports with the game ledger's `matched` rows
(1,297 names, 1,176 open over this image), keep those whose
`follow_ilt(entry) + game_size` is `0xCC` (81), compile the source with
`target_verify._compile` at `engine-size`, and compare with `_object_body`'s own
length — the game ledger's `target_size` includes INT3 padding for several rows,
so use the object length or a passing body looks like a size miss.
