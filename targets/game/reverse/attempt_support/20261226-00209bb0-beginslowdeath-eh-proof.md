# beginSlowDeath ZH-duplicate removal: EH proof and remaining prerequisite

Date: 2026-12-26
Worker: w2 (mistral-5-0-flash)
Target: ?beginSlowDeath@SlowDeathBehavior@@UAEXPBVDamageInfo@@@Z at 0x00209BB0, 1151B

## EH proof for uw_00c0c1a0 (0x00C0C1A0, 14B) — PROVEN

`tools/eh_info.py 0x00209BB0` reads the retail FuncInfo at 0x00DFABCC directly
from the image. The unwind map has three states:

- state 0 -> -1: no cleanup
- state 1 -> 0: no cleanup
- state 2 -> -1: cleanup RVA **0x00C0C1A0**

The cleanup body at 0x00C0C1A0 is:
```
mov eax, dword ptr [0x12EF8FC]
and eax, 0xFFFFFFFE
mov dword ptr [0x12EF8FC], eax
ret
```

This is the guard-variable cleanup for the function-local static
`key_SlavedUpdate` in the retail beginSlowDeath body. The FuncInfo→unwind-map
chain is raw retail EH metadata, not adjacency inference. The prior session's
hypothesis that 0x00C0C1A0 might belong to the nearby SlowDeathBehaviorModuleData
dtor funclets (0x00C0C0EE/0x00C0C106) is **refuted**: the EH tables bind it to
parent 0x00209BB0 exclusively.

## Retail TU emits byte-identical funclet

`SlowDeathBehavior_beginSlowDeath.cpp` compiles to an object whose `$L5297`
label is byte-identical to retail's 0x00C0C1A0 (14 bytes, same opcodes; only
the guard-variable DIR32 relocation differs, as expected). The retail TU's
guard symbol is `?$S4@?CH@??beginSlowDeath@SlowDeathBehavior@@UAEXPBVDamageInfo@@@Z@4IA`.

The funclet row can be rehomed from SlowDeathBehavior.cpp to
SlowDeathBehavior_beginSlowDeath.cpp (object-symbol $L71644 → $L5297) via
add_match/eh_state_pins.

## Gen-alias ?dup_007b7d60 (setExtraFriction, 0x007B7D60, 10B) — rehomable

Retail bytes at 0x007B7D60: `8b 44 24 04 89 41 7c c2 04 00`
(`mov eax,[esp+4]; mov [ecx+0x7C],eax; ret 4`).

Both SlowDeathBehavior.cpp and Locomotor.cpp emit byte-identical COMDATs for
`?setExtraFriction@PhysicsBehavior@@QAEXM@Z`. The gen-alias can be rehomed to
Locomotor.cpp.

## Gen-alias ?dup_007b7d80 (setExtraBounciness, 0x007B7D80, 10B) — NO HOME

Retail bytes at 0x007B7D80: `8b 44 24 04 89 41 78 c2 04 00`
(`mov eax,[esp+4]; mov [ecx+0x78],eax; ret 4`).

Only SlowDeathBehavior.cpp emits this COMDAT (from the beginSlowDeath body at
lines 433-434). ObjectCreationList.cpp calls `setExtraBounciness` at line 1174
but its object does NOT emit the COMDAT — the call is inlined or resolved
differently via that TU's headers. Locomotor.cpp does not call the method at
all. No alternative emitter exists in the current build.

The names `setExtraFriction`/`setExtraBounciness` for PhysicsBehavior were
previously retired as unproven identities (see deleted_rows.csv entries for
0x000AF9D0 and 0x0018F307, and name_corrections.json). The gen-alias rows
still carry these as object-symbols.

## Remaining prerequisite

A verified home for `?dup_007b7d80` (0x007B7D80, 10B,
object-symbol=?setExtraBounciness@PhysicsBehavior@@QAEXM@Z). Options:

1. Find or create a TU that emits a byte-identical COMDAT for this symbol
   (e.g. fix ObjectCreationList.cpp's header so the call emits the COMDAT
   instead of inlining).
2. Prove the retail body at 0x007B7D80 belongs to a different identity and
   re-row it under that identity via the normal evidence process.
3. Establish the correct PhysicsBehavior member name for the +0x78 float
   setter via naming evidence, then land a clean-C++ definition in the
   PhysicsBehavior TU.

Until one of these lands, the ZH beginSlowDeath body at
SlowDeathBehavior.cpp:343 must NOT be removed.
