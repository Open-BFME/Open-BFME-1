# 0x00454EF0 ?update@WaypointMap@@QAEXXZ: size closed, allocator tie left

Update: matched. `game/GameEngine/Source/GameClient/WaypointMapUpdate.cpp` holds the
byte-exact body and the `__emit` lift is gone. The notes below are history.

The row is `matched` today only because it carries a `__declspec(naked)` `__emit`
lift in `game/GameEngine/Source/GameClient/MapUtil_update_Thunk.cpp`
(`object-symbol=_bfme_WaypointMapUpdate_454EF0`). This note records the measured
state of the *real* body so the next attempt starts from the bank rather than
from the emit thunk. AGENTS.md: a `__emit` lift is not a conversion, and the
hooks refuse it as one.

## The size axis is closed

`python3 tools/probe.py targets/game/reverse/attempts/0x00454ef0.cpp
'?update@WaypointMap@@QAEXXZ' 0x00454EF0` (re-measured 2026-11-30):

    size   ours=366 retail=366  relocs=22
    diffs  50 non-reloc byte(s); first at +0x20
    layout 1 relocation site does not align with retail operands

The 33-byte gap the earlier note (commit 7f14bf809c) costed out is the
`this->clear()` reset, and the bank already spells it the way retail inlined it:
`cmp [this+4],0` / load `_M_end` / one out-of-line `_M_erase` call (retail
+0x50 -> ILT 0x000433A6) / the four sentinel stores (`end->left = end`,
`end->parent = 0`, `end->right = end`, `_M_node_count = 0`). Nothing about the
frame, the SEH record, the two `AsciiString` temporaries or the `format` loop is
outstanding: every remaining instruction exists at the right offset.

## What is actually left: one allocator tie

    retail  +1D push ebx / push ebp / push esi / push edi, then xor edi,edi,
            cmp eax,edi, mov ebx,ecx              -> this=EBX, zero=EDI,
                                                   nameKey=EBP, iterator=ESI
    ours    push ebx / push ebp / push esi, xor ebx,ebx, cmp eax,ebx,
            push edi, mov esi,ecx                 -> this=ESI, zero=EBX,
                                                   and EDI is pushed late

So the whole 50-byte divergence is the same two-register tie seen on
`?update@BroadcastStealthUpdate@@UAE?AW4UpdateSleepTime@@XZ` (0x00289E50,
re_attempts.log 74365): retail hands the long-lived zero EDI and `this` EBX,
ours hands the zero EBX and `this` ESI, and `push edi` follows instead of
joining the entry push group.

## Hypotheses already ruled out

From the bank's own header (do not re-run):

* `_STL::max` by reference instead of by value: inert.
* caching only the first source map (`firstWaypoints`): inert.
* self alias, earlier iterator declaration, mutable iterator, pointer-select
  `max`, earlier map-cache definition: inert.
* the complete owning TU with `static m_waypoints`: worse (376 B, 195 diffs).

Re-measured this session and ruled out again:

* `build/v25/WaypointMapUpdate.cpp` and `_c.cpp`: 333 B, 227 diffs, 20
  misaligned reloc sites - these are the pre-`clear()` spellings.
* `_d.cpp`: 330 B, 230 diffs.
* `_b.cpp`: does not compile, `C2712` (`__try` in a function with object
  unwinding) - the `__try` route stays dead.
* `_e.cpp`: does not compile, `_M_begin` is not a member of this STLport
  `_Rb_tree` (no `_M_begin`/`_M_end` accessors; `_M_node_count` is protected).

## Next levers, in order

1. Make `this` live earlier than the zero in the front end's first pass - e.g.
   touch `m_numStartSpots` before the `m_waypoints` guard is compared, so the
   `mov ebx,ecx` is the first callee-saved assignment. Cannot be checked
   without changing the guard's instruction order, which is itself a byte.
2. Give the zero a named identity used only at the resets (`_STL::max(...)`
   tail and the `format` loop's `0`), which is what moved EBX->EBP in the
   one-bit bit-field case (docs/shape_levers.md, 2026-11-04). It was refuted on
   0x00289E50 for the ESI/EDI pair, so treat it as a cheap probe, not a plan.
3. Any change to `MapUtil.h` itself: NOT a lever. The header is vendor reference
   (`inputs/reference/CnC_Generals_Zero_Hour/...`) and the bank compiles against
   it unchanged; a repo header edit here buys a shared-header full gate for
   nothing.

Bank: `targets/game/reverse/attempts/0x00454ef0.cpp` (366 B, 50 diffs, score
0.992). Land condition: 0 non-reloc diffs and the emit thunk deleted in the same
commit, per the CARVED/BODY rules.
