# Lane D wave 10 round 4 — four engine rows, and a reusable extent fix

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Families owned: `icoord.cpp`,
`coord2d.cpp`, `coord3d.cpp`, `region.cpp`, `color.cpp` (the `Coord2D` /
`Coord3D` / `ICoord*` / `Region2D` / `Region3D` / `IRegion*` / `RealRange` /
`RGBColor` / `RGBAColor*` export families). Engine ledger 161 rows / 6,947 B
→ 165 rows / 7,169 B (+4 rows, +175 B).

## The four rows

| row | RVA | size | source |
| --- | --- | --- | --- |
| `??6@YAAAVDebug@@AAV0@ABURegion2D@@@Z` | 0x0001BE47 | 47 | `MathRegion2D.cpp` |
| `??6@YAAAVDebug@@AAV0@ABUIRegion2D@@@Z` | 0x0001BE81 | 47 | `MathRegion2D.cpp` |
| `?setFromInt@RGBColor@@QAEXH@Z` | 0x0001BC2D | 73 | `MathColor.cpp` |
| `?normalize@Coord3D@@QAEXXZ` | 0x00015481 | 55 | `MathCoord3D.cpp` |

`setFromInt` needed one new `data.csv` row, `__real@3b808081` at RVA
0x00CDC8B4 with the single HIGHLOW witness 0x0001BC35 - the value is the float
nearest 1/255 and the body keeps it on the x87 stack for all three channels.

## Lever 7, measured: the extent sweep must not stop at the first RET

`?normalize@Coord3D` at 0x00015481 was recorded in
`20261211-laneD-wave10-engine-extent-wall.md` as failing the extent check at
51 bytes. It is 55, and the row lands unchanged once the extent is measured
correctly. Retail has **two tails**: the main path ends at the RET at
0x000154B3, and the early-out branch `jnp 0x000154B4` targets a second
three-instruction tail (`fstp st(0); pop esi; ret`) whose last byte is
followed by INT3 at 0x000154B8. Any sweep that stops at the first RET sees
0xDD (not 0xCC) after its candidate extent and rejects a perfectly good row.

The rule that reproduces `target_verify._extent`: decode forward, record the
highest immediate branch target seen, and only accept a candidate end at a
`ret`/`jmp` when that end is **at or past** every recorded target; then
require 0xCC at the end. Round 3's warning about rejecting an extent that
contains an *earlier* ret/jmp is the same rule from the other side, and it is
why 133 open family exports measure 128 extent-ok under the corrected sweep
instead of 66 under the naive one. `target_verify._extent` itself never
rejects an inner RET - it only decodes the object's own bytes - so the naive
sweep, not the verifier, was the bottleneck.

## Wall: the shared zero prototype has no witnessable value (9 rows)

Nine family bodies load the compiler's shared zero dwords and cannot be rowed:

| row | RVA | size | datum (VA) | datum (RVA) |
| --- | --- | --- | --- | --- |
| `??0Coord2D@@QAE@XZ` | 0x15E3E | 20 | 0x10FE3B8 | 0x00CFE3B8 |
| `??0ICoord2D@@QAE@XZ` | 0x1AA54 | 20 | 0x10FE3B0 | 0x00CFE3B0 |
| `??0Coord3D@@QAE@XZ` | 0x14FC5 | 29 | 0x10FE3B8 | 0x00CFE3B8 |
| `??0ICoord3D@@QAE@XZ` | 0x1B050 | 29 | 0x10FE3B0 | 0x00CFE3B0 |
| `??0Region2D@@QAE@XZ` | 0x1A380 | 38 | 0x10FE3B8 | 0x00CFE3B8 |
| `?isInitialized@ICoord2DBase@@QBE_NXZ` | 0x1AA23 | 21 | 0x10FE3B0 | 0x00CFE3B0 |
| `?isInitialized@ICoord3D@@QBE_NXZ` | 0x1B074 | 26 | 0x10FE3B0 | 0x00CFE3B0 |
| `?isInitialized@Coord2DBase@@QBE_NXZ` | 0x15DF3 | 42 | 0x10FE3B8 | 0x00CFE3B8 |
| `?isInitialized@Coord3DBase@@QBE_NXZ` | 0x14ED5 | 60 | 0x10FE3B8 | 0x00CFE3B8 |

Correct two things in the round-3 note first. These addresses are **not**
"outside every section": the operands are VAs with the image's own 0x00400000
base (the PE optional header agrees), so the RVAs are 0x00CFE3B0 and
0x00CFE3B8, both inside `.rdata` (0x00CDC000-0x00F99D43). The other address
that note cites, the `Debug` singleton, is VA 0x01446508 = RVA 0x01046508 as
written, which is correct - it is only the two pool entries that were
mis-stated.

The wall is the datum's **value**, and it is a real anomaly:

- 14,116 HIGHLOW sites address 0x10FE3B8 and 473 address 0x10FE3B0, which is
  what a compiler-wide folded zero prototype looks like: every `??0X` copies
  it into its members, and every `isInitialized` compares members against it.
- The image's bytes at those RVAs are `43 a2 f4 c6` (0xC6F4A243 = -31313.13f)
  and `cf fe 55 ed` (0xED55FECF), not zero. Nothing in `.rdata` at that offset
  looks like a constant pool: 0x00CFE3A0 holds `"imal.\n\0\0*.ini\0\0\0..."`,
  0x00CFE3BC onwards is a source-path string (`...z:\lotr\code\librari...`).
- The genuinely landed `.rdata` rows are all in the front of the section
  (0x00CDC518, 0x00CDC604, 0x00CDC608, 0x00CDC8B4, 0x00CDC960), the area that
  also holds the assert message and file literals the code does address
  correctly. The CodeView record is elsewhere again (RVA 0x00ED6234,
  `Z:\LOTR\Run\WorldBuilderI.pdb`).

So this is not the assert-preamble problem and it is not a section-table
problem: either the image's `.rdata` tail belongs to a different build than its
`.text`, or these operands were patched. Either way no data row can honestly
witness a *zero* at those RVAs, so the nine bodies stay unrowed. A future agent
who resolves where the tail comes from gets nine rows in one pass; do not add
`?RvaCFE3B0`-style rows to go green, because the reconstruction would then
assert a zero-initialisation the image contradicts.

## Wall: two constructors whose members are not sub-objects (2 rows)

`??0IRegion3D@@QAE@XZ` (0x1BBB5, 20 B) calls 0x0000242D twice with `ecx` and
`ecx+0xC`, and `??0Region3D@@QAE@XZ` (0x1B856, 20 B) does the same through
0x00003184. Those two entries are the exports of `??0ICoord3D@@QAE@XZ` and
`??0Coord3D@@QAE@XZ`, so the editor's `IRegion3D`/`Region3D` hold two
twelve-byte coordinate sub-objects. `game/.../region.h` declares six loose
members instead (and the landed `?zero@Region3D` 30-byte body agrees with that
view), so making the calls appear would mean editing the header - a full gate
and a class-contract decision, not a lane change. Keep them banked until such a
pass establishes which view the editor used.

## Wall: two callees with no export (2 rows)

- `?combine@RealRange@@QAEXAAU1@@Z` (0x1DCFD, 44 B) calls 0x000080C6 and
  0x00003346, both real bodies with no export entry and no ledger row, so
  `_relocate` has no identity for them. The game's own `combine` (54 B) has no
  calls at all.
- `?getAsInt@RGBColor@@QBEHXZ` (0x1BBE7, 56 B) calls 0x007E2018 three times,
  which is the static CRT's `__ftol`-style helper (`push ebp; mov ebp,esp;
  sub esp,0x20; and esp,~0xF; fld st(0)`), again unexported. By contrast
  0x007E1F1C, 0x007E1F16 and 0x007E1F02 *are* `ff 25` stubs for `sqrt`, `sin`
  and `cos` from MSVCR71.dll, so import-routed callees in this image resolve
  normally; it is only the static-CRT helpers that do not.

## Wall: assertions, with the exact reason (99 of the 124)

The remaining open family bodies (99) all open with the same three-step check
preamble. Wave 9 and wave 10 both recorded it; the root cause is now pinned
down and it is one address:

    17033  call 0x674E          ; ?isInitialized@<Class> - exported, fine
    1703E  push 0; call 0x12E0E0
    17048  mov ecx,[0x1446508]  ; the Debug singleton (RVA 0x01046508)
    1704E  call [eax+0x60]      ; virtual
    1706E  call [eax+0x64]      ; virtual, then (file, line, message) pushes

0x0012E0E0 is a real two-argument body that forwards to Debug slot 0x5C, and it
has **no export entry and no ledger row**: it is a statically linked library
function that the editor's export list does not carry. `_relocate` requires an
unresolved callee to be an `ff 25` import stub, so no reconstruction of the
assert-carrying variant can be verified however exactly it is spelled. This is
the same gap Lane A's `20261208-laneA-view-family-blockers.md` records from the
editor side. Do not respend it.

## Reproducing the current open set

`build/` is untracked, so rebuild the two scripts:

1. family select: non-forwarder exports whose decorated name contains
   `<Class>@@` for `Coord2D Coord3D ICoord2D ICoord3D Coord2DBase Coord3DBase
   ICoord2DBase ICoord3DBase Region2D Region3D IRegion2D IRegion3D RealRange
   RGBColor RGBAColorReal RGBAColorInt RGBColorKeyframe`, minus the names
   already in `targets/worldbuilder/reverse/functions.csv`. That is 133 open
   exports over 208 family exports at the round's start (129 open, 124
   extent-ok, now that four have landed); a `@Class@`-style regex misses every
   constructor and assignment operator (`??0Class@@`, `??4Class@@`), which
   alone hides 5 of the 9 pool rows.
2. extent: the corrected sweep above. 128 of the 133 pass.
3. triage by callee. The 124 extent-ok bodies divide exactly, with nothing
   left over: 99 open with the assert preamble (0x0012E0E0), 21 make no call
   at all - the 9 shared-zero-pool bodies above and the twelve
   `??8Xfer@@UAEAAV0@AAU<T>@@@Z` rows that belong to another lane - 2 call an
   unexported helper (0x000080C6/0x00003346 for `combine`, 0x007E2018 for
   `getAsInt`), and 2 call an exported sub-object constructor
   (0x0000242D/0x00003184) that the header's member view cannot express.

What is left after those five are removed is nothing landable in these
families this round: the vein is exhausted until the `.rdata` tail or the
`0x0012E0E0` identity is settled.
