# Lane D wave 10 — the engine-profile vein is capped by the extent rule, measured

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Sources owned:
`icoord.cpp`, `region.cpp`, `color.cpp`, `coord2d.cpp`, `coord3d.cpp`,
`Xfer.cpp`, `fx_particle_system.cpp`, plus `matrix4d.cpp` / `Matrix4D` because
the first seven were dry.

This note supersedes nothing in `20261210-laneH-wave9-engine-families.md`; it
confirms that note's assertion finding and adds a second, larger wall that the
wave-9 lane did not separate out.

## What landed

Seven rows. Three byte-compare straight from the game sources:
`?SetMinVect@Coord2D` (0x00017527, 14 B), `?SetMaxVect@Coord2D` (0x00017538,
14 B) and `?Inverse@Matrix4D` (0x0001D864, 942 B). `?Inverse` needed two
`.rdata` rows, `__real@38d1b717` (0x00CDC960, `fcomp` operand at 0x0001D973)
and `__real@00000000` (0x00CDC518, `fld` operand at 0x0001D983), both settled
from the image. Four more are editor-shaped bodies authored in
`worldbuilder/Libraries/Source/Math/MathMatrix4D.cpp`: `?SetIdentity@Matrix4D`
(0x00019884, 82 B), `?Set@Matrix4D@@QAEAAV1@ABVCoord3D@@@Z` (0x0001996C, 105 B),
`??0Matrix4D@@QAE@_N@Z` (0x0001D4BB, 91 B) and
`??0Matrix4D@@QAE@ABVCoord3D@@@Z` (0x0001D5B1, 105 B). The editor keeps the
float-literal shape there (`fld1`/`fldz` + `fstp`), the game target writes
integer aliases and keeps its own rows.

## Wall 1, and it is the big one: 217 byte-exact bodies have no INT3 after them

Method (three steps, ~1 minute per source once the TU is compiled):

1. join the 1321 non-forwarder exports (`name -> follow_ilt(entry)`) with the
   game ledger's `matched` rows for the owned sources, dropping names already
   in `targets/worldbuilder/reverse/functions.csv`;
2. compile each owned TU once under `engine-size` and take
   `target_verify._object_body(obj, name)` — bytes and relocations;
3. run `target_verify._relocate` and `target_verify._extent` on the result and
   group the failures by their message.

Measured result over the whole repository, not just this lane: **three** export
candidates pass both checks under `engine-size`. Of the failures, **217 in this
lane's families pass `_relocate` byte-exactly and fail only `_extent`'s
"extent lacks following INT3 boundary evidence"** — the body is correct and
the byte after it is not `0xCC`:

| source | byte-exact, unpadded |
| --- | --- |
| `fx_particle_system.cpp` | 206 |
| `Xfer.cpp` | 6 |
| `game_client_random_variable.cpp` | 3 |
| `region.cpp` | 1 |
| `matrix4d.cpp` | 1 |

The cause is the editor's linker packing engine text without inter-function
padding. For **179 of the 217** the byte immediately after the body is the
`follow_ilt` body start of *another export in the same image*, which is a
witnessed boundary — just not an `INT3`:

    0x0001541F  ??1Xfer@@UAE@XZ        `mov [ecx], 0x10DC460` + RET, 7 B
    0x00015426  ?IsLoading@Xfer@@UBE_NXZ   `xor al, al` + RET, 3 B
                (0x00015429 is ?IsStoring@Xfer@@UBE_NXZ, another export body)
    0x0001542C  ?IsCRC@Xfer@@UBE_NXZ
    0x000249D6  ?getMinimumValue@GameClientRandomVariable@@QBEMXZ
                `fld dword [ecx+4]` + RET, 4 B
    0x00035147  ??1EventModuleInfo@FXParticleSystem@@IAE@XZ, `ret` alone, 1 B

`target_verify._extent` accepts only `ret`/tail-`jmp` followed by `0xCC`. These
217 rows cannot be landed without either (a) a second accepted boundary mode
"the next byte is a witnessed start — another export-routed body, a ledger
row's `target_rva`, or a decoded `int3` run of length 0", or (b) a decision
that they stay open. That is a verifier-policy change, not a lane-level
decision, and none was made here: no tool, baseline or ledger was weakened.

The 38 remaining unpadded rows are followed by bytes with no identity at all
(mid-body or unexported), so they need boundary evidence that does not exist
yet.

## Wall 2: the editor keeps assertion paths (what wave 9 recorded)

`engine-size` compiles with assertions live and the editor's engine bodies carry
a `0x0000674E` / `0x0012E0E0` / `0x01046508` debug preamble
(`?length@ICoord3D` is 155 bytes there against 58 here, `?normalize@Coord2D` 144
against 73). This blocks 29 `coord2d.cpp`, 32 `coord3d.cpp`, 18 `region.cpp`,
4 `icoord.cpp`, 13 `Xfer.cpp` and 3 `matrix4d.cpp` open names. Independent
`_relocate` identities for those three addresses do not exist, so even a
byte-exact reconstruction would stop there. Do not respend this.

## Two rows the wave-9 list left as "needs a data row": both landed

`?SetMinVect@Coord2D` and `?SetMaxVect@Coord2D` do not need a new datum — they
load the same `__real@ff7fffff` / `__real@7f7fffff` pool entries the Coord3D
siblings already witnessed at 0x00019844 / 0x00019859, and both land with no
ledger change beyond their own row.

## Dead ends measured here, do not repeat

- `??0Matrix4D@@QAE@XZ` (0x00019881) is `mov eax, ecx` + RET, 3 B, followed by
  `?SetIdentity@Matrix4D` at 0x00019884. Unpadded, so wall 1.
- `?Set@Matrix4D@@QAEAAV1@ABVCoord3D@@M@Z` (0x0001D6B6) and
  `??0Matrix4D@@QAE@ABVCoord3D@@M@Z` (0x0001EB79) are 344 bytes with the
  assertion preamble (0x00012E0E0 and 0x01046508), so wall 2.
- `?combine@RealRange@@QAEXAAU1@@Z` (0x0001DCFD) is 44 bytes in the editor and
  calls two unexported helpers (0x000080C6, 0x00003346), so `_relocate` cannot
  name its callees; the game body at 49 bytes has no calls.
- `??8Xfer@@UAEAAV0@AAURegion3D@@@Z` and its three siblings are 65 bytes with
  `_relocate` diffs at offsets [26, 35] (the editor reuses one pointer local);
  the same source reproduces the game row, so this stays blocked by the
  shared-source rule.
- Compiling the `game/GameEngine/Source/Common/FXParticleSystem_*.cpp` split
  TUs is refused by `_compile` ("target profiles own compiler settings") and
  their `/DNDEBUG` cannot move into a profile without dropping the flag from
  the game build, which would break those game rows.

## Reproduce

The scratch drivers were untracked under `build/wbscan/` and are gone with
`build/`. The three steps above plus `git show` on the six `WorldBuilder:
match` commits of this session reproduce every number.

## Addendum: the twelve `Xfer::operator==` rows and a measured compile trap

The best remaining vein is twelve rows, all with a valid padded extent, no
assertion preamble and no unexported callee:

    ??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z   0x0007B9CB0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAUICoord3D@@@Z      0x0007B9CE0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAVCoord2D@@@Z       0x0007B9DB0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAUICoord2D@@@Z      0x0007B9DE0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAURealRange@@@Z     0x0007B9EB0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAURGBColor@@@Z      0x0007B9EE0  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z 0x0007B9F10  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z  0x0007B9F40  retail 45, ours 44
    ??8Xfer@@UAEAAV0@AAURegion3D@@@Z      0x0007B9D10  retail 65, ours 65
    ??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z     0x0007B9D60  retail 65, ours 65
    ??8Xfer@@UAEAAV0@AAURegion2D@@@Z      0x0007B9E10  retail 65, ours 65
    ??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z     0x0007B9E60  retail 65, ours 65

The 44/45 difference is one instruction choice. Retail materialises the
address for the second `XferEnum` into eax before the pushes
(`mov eax, [esp+8]`, `mov edx, [esi]`, `push 0xc`, `push eax`, `push 0`,
`mov ecx, esi`, `call [edx+0x94]`); the game source reloads the stack slot
(`push 0xc`, `push [esp+0xc]`, `mov ecx, esi`, `push 0`, `call [eax+0x94]`), so
the same source reproduces the game row only. Authoring a shadow editor TU is
the right shape of fix, and the two obvious spellings were tried:

- `void *p = &v; XferEnum(0, p, 12);` after the string call;
- the same with the game TU's full include list (`xfer.h`, `ascii_string.h`,
  `unicode_string.h`, `snapshot.h`, `coord3d.h`, `coord2d.h`, `icoord.h`,
  `region.h`, `color.h`).

**Both hang cl.exe's `-EP` preprocessing for over four minutes at 100% CPU**,
from a shadow TU under `build/worldbuilder/scratch/` and from
`worldbuilder/GameEngine/Source/Common/System/Xfer.cpp`, while the real
`game/GameEngine/Source/Common/System/Xfer.cpp` with the identical `// cl:`
include list preprocesses in seconds. Four attempts, same result; the scratch
file was removed, no non-matching source was left in the tree. Start from the
question "why does `-EP` diverge between the two paths" before re-authoring:
compare `-EP` output sizes for the game TU and the shadow TU, or copy the game
TU wholesale and delete bodies from it, rather than writing a minimal shadow TU.
