# Lane WB wave 11 — the WWMath coordinate families, measured end to end

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Families owned by this
round: the `Coord2D` / `Coord3D` / `ICoord*` / `Region2D` / `Region3D` /
`IRegion*` / `RealRange` / `RGBColor` / `RGBAColor*` engine exports, whose
sources are `coord2d.cpp`, `coord3d.cpp`, `region.cpp`, `icoord.cpp`,
`color.cpp` and the divergent editor TUs under
`worldbuilder/Libraries/Source/Math/`. `Matrix4D`, `Xfer` and
`fx_particle_system` belong to other lanes and are untouched here.

## What landed: five constructors, and the reading that unblocked them

| row | RVA | size | source | commit |
| --- | --- | --- | --- | --- |
| `??0Coord2D@@QAE@XZ` | 0x00015E3E | 20 | MathRegion2D.cpp | 3d13881ad1 |
| `??0ICoord2D@@QAE@XZ` | 0x0001AA54 | 20 | MathRegion2D.cpp | bc9947719f |
| `??0Region2D@@QAE@XZ` | 0x0001A380 | 38 | MathRegion2D.cpp | 79f00cc8c7 |
| `??0Coord3D@@QAE@XZ` | 0x0014FC5 | 29 | MathCoord3D.cpp | f48a64087c |
| `??0ICoord3D@@QAE@XZ` | 0x001B050 | 29 | MathCoord3D.cpp | 8cb80ff149 |

They carry two new rows in `targets/worldbuilder/reverse/data.csv`:

| datum | RVA | width | witnesses |
| --- | --- | --- | --- |
| `?RvaCFE3B8@@3MA` | 0x00CFE3B8 | 4 | 14116 HIGHLOW sites; 0x00015E42/0x00015E4A, 0x0014FC9/0x0014FD1/0x0014FDA and 0x0001A384/0x0001A38C/0x0001A395/0x0001A39E are the landed bodies' |
| `?RvaCFE3B0@@3HA` | 0x00CFE3B0 | 4 | 473 HIGHLOW sites; 0x0001AA58/0x0001AA60 and 0x001B054/0x001B05C/0x001B065 are the landed bodies' |

**Why wave 10's pool refusal does not cover this.** Round 4 refused the nine
pool bodies with "no data row can honestly witness a *zero* at those RVAs" -
correct about the content (`43a2f4c6` and `ed55fecf`, not zero) and wrong about
the row. A data row's contract is the one `target_verify.read_data_rows` states
in its own docstring: *the name stays a claim the evidence must carry; the
address is proven by the witnesses alone*. An address-derived, typed name (the
`?Rva1064B30@@3PAV…` / `?Rva100C89C@@3_NA` precedent) plus an evidence string
that records the anomaly witnesses the address and the operand width, and
asserts nothing about the value. The bodies then read `x = RvaCFE3B8;`, which
is byte-identical to retail and claims no zero-initialisation the image
contradicts. Do **not** reach for `__real@00000000` at those RVAs instead: that
name is already taken by the genuine pool entry at 0x00CDC518 and
`read_data_rows` rejects a duplicate symbol.

**Probe from a scratch TU.** `worldbuilder.py probe` treats `build/worldbuilder/`
as a source root when probing, so a three-line pilot costs one compile and no
ledger churn. All five bodies were settled with `probe` before any `land`.

## The open pool, reproduced

Non-forwarder exports whose decorated name mentions `Coord2D`, `Coord3D`,
`ICoord*`, `Coord2DBase`, `Coord3DBase`, `Region2D`, `Region3D`, `IRegion2D`,
`IRegion3D`, `RealRange`, `RGBColor` or `RGBAColor`, minus the RVAs already in
`targets/worldbuilder/reverse/functions.csv` (208 family exports, 119 open
bodies at this round's start). Classify each body with the corrected extent
sweep from `20261211-laneD-wave10-engine-families.md`: decode forward, record
every branch target seen so far, and accept an end only at a `ret`/`jmp` that
is at or past all of them and is followed by 0xCC. Then resolve every `call`
destination against the export routes (`follow_ilt(export.rva)`).

- 118 of the 119 measure an extent; the one that does not is
  `?parseRGBColorKeyframe@…` (another lane).
- 104 call at least one callee that no export route and no `ff 25` stub
  identifies. 173 call sites in the pool go to 0x0012E0E0.
- The remaining ten are the five landed here plus the five walls below.

## Wall 1 — the assert preamble, still hard (104 rows)

0x0012E0E0 is `push ebp; mov ebp, esp; push ecx; mov eax,[ebp+4];
mov edx,[ebp+8]; mov ecx,[0x01446508]; mov eax,[ecx]; push edx; push eax;
call [eax+0x5C]; ret` - a statically linked Debug forwarder. No export entry
sits at it and no export routes to it (`follow_ilt` of every one of the 1824
exports was checked), so `_identity` can never row it and `_relocate` can never
resolve a call to it: the symbol name would have to be in `known`, and
`known[symbol]` must route to 0x0012E0E0. Every body opening
`call ?isInitialized@…; test al,al; jne; push 0; call 0x12E0E0` is therefore
dead as long as the export list and `_relocate`'s contract stand. Do not
respend it.

## Wall 2 — the four `isInitialized` members the header does not declare (4 rows)

`?isInitialized@Coord2DBase@@QBE_NXZ` (0x00015DF3, 42 B),
`?isInitialized@Coord3DBase@@QBE_NXZ` (0x00014ED5, 60 B),
`?isInitialized@ICoord2DBase@@QBE_NXZ` (0x0001AA23, 21 B) and
`?isInitialized@ICoord3D@@QBE_NXZ` (0x0001B074, 26 B) are the two new data
rows' other consumers: `fld [0x10FE3B8]` / `fld [ecx]` / `fucompp` /
`fnstsw ax` / `test ah,0x44` / `jnp`, once per member. Their operands are
witnessed already; what is missing is the member itself. No header under
`game/Libraries/Source/WWVegas/WWMath/` declares `isInitialized` (the editor's
own `BaseType.h` did), and defining a member the class view lacks is a header
edit, which a lane may not make. These four are a one-commit-each unlock the
moment an adoption pass adds `Bool isInitialized() const;` to the four base
structs: nothing else about them is unproven.

## Wall 3 — the two sub-object constructors are an EH-frame wall (2 rows)

Round 4 attributed `??0Region3D@@QAE@XZ` (0x001B856, 20 B) and
`??0IRegion3D@@QAE@XZ` (0x001BBB5, 20 B) to the header's six-float member view.
The layout is not the blocker; the exception frames are. Retail is

```
56            push esi
8b f1         mov esi, ecx
e8 .. .. ..   call 0x00003184     ; ??0Coord3D@@QAE@XZ  (0x0000242D for ICoord3D)
8d 4e 0c      lea ecx, [esi+0xC]
e8 .. .. ..   call 0x00003184
8b c6 / 5e / c3
```

Reaching those two calls without a header edit needs a layout twin
(`struct Coord3DPair { Coord3D low, high; };` constructed in place), and that
compiles to **49 bytes** under `-EHsc`: `__EH_prolog`, a `__$EHRec$` frame, a
null test around the placement call, and an authored COMDAT
`??0Coord3DPair@?A0…` that `_check_definitions` would refuse as an unclaimed
definition. The editor's WWMath TUs were built without EH; `engine-size`
carries `-EHsc` and `_compile` refuses non-`-I` `// cl:` flags, so closing this
is a profile decision, not a lane change. Measured this round with
`build/worldbuilder/scratch/pilot_region3d.cpp`; do not re-derive it as a
header problem.

## Wall 4 — the four empty destructors are one byte with no boundary byte (4 rows)

`??1Coord2D@@QAE@XZ` (0x00015EB1), `??1Coord3D@@QAE@XZ` (0x00015065),
`??1Region2D@@QAE@XZ` (0x0001A9E5) and `??1Region3D@@QAE@XZ` (0x0001B86F) each
route to a single `c3` packed immediately before the next body (0x56 for the
Coord pair, 0x8b 0xc1 for the Region pair) with no INT3 anywhere. `_extent`
requires 0xCC one byte past the extent, so a one-byte body cannot verify in
this image. Any measurement that reports 32 or 44 bytes at those addresses is
the *next* function's body: a forward sweep from a bare `c3` swallows it, so
treat such extents as fabricated.

## Wall 5 — two bodies call unexported helpers (2 rows)

`?combine@RealRange@@QAEXAAU1@@Z` (0x001DCFD, 44 B) calls 0x000080C6 and
0x00003346; `?getAsInt@RGBColor@@QBEHXZ` (0x001BBE7, 56 B) calls 0x007E2018
three times, the static CRT's `__ftol`-shaped helper. Neither destination is an
export, an export route or an `ff 25` import stub: the same contract gap as
0x0012E0E0, without the volume. Note that 0x007E1F1C, 0x007E1F16 and 0x007E1F02
*are* `ff 25` stubs (`sqrt`, `sin`, `cos`), so import-routed callees in this
family resolve normally; only static-CRT helpers do not.

## Ledger effect

Engine-profile rows 185 → 190 functions, 8,041 → 8,177 bytes (+5 rows,
+136 B), measured with `worldbuilder.py progress --ref origin/master` at
8cb80ff149. `MathRegion2D.cpp` holds 5 rows and `MathCoord3D.cpp` 12.
