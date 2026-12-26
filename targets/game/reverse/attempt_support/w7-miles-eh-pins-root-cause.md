# MilesAudioManagerConstructor EH funclet pin regression — root cause analysis

## Summary

All 12 EH funclet pins in MilesAudioManagerConstructor.cpp are stale (off by one
$L label) after commit d47d2ffd34 changed the shared `ascii_string.h`. The code
at each correct label byte-matches retail; only the label numbers shifted.
Fix: `eh_state_pins.py --fix` repins all 12. No C++ source change needed.

## Root cause

d47d2ffd34 ("Make AsciiString::compare COMDAT copies retail-true", 2026-12-23)
changed `game/Libraries/Source/WWVegas/WWLib/ascii_string.h`:

    - if (c != 0) return c; return thisLen - thatLen;
    + return c != 0 ? c : thisLen - thatLen;

This altered the AsciiString::compare COMDAT shape, renumbering $L labels in
every TU that includes the header. The commit repinned funclets only in
RvaHashIndexAsciiString.cpp, not in MilesAudioManagerConstructor.cpp (which
also includes ascii_string.h). All 12 funclet pins in this TU became stale.

## Evidence: code at each label matches retail

Parsed the compiled object
(`build/match/game_^game^engine^device_^source_^miles^audio^device_^miles^audio^manager^constructor.obj`)
and compared each $L label's bytes against retail targets.

### Destructor-side funclets (section 873, [ebp-0x20] = this)

| Funclet | State | Current pin | Correct label | Code at correct label |
|---|---|---|---|---|
| ?dup_00C483C2 | 6 | $L26249 | $L26248 | push cb, push 3, push 0x0c, add 0x94 (m_vectors094) — matches "Three12B elements savedthis+94" |
| ?dup_00C483DA | 7 | $L26250 | $L26249 | push cb, push 3, push 0x1c4, add 0xb8 (m_slots) — matches "array3 stride1C4 receiver+B8" |
| ?dup_00C483F5 | 8 | $L26251 | $L26250 | push cb, push 0x40, push 0x0c, add 0x654 (m_654[0x40]) — matches "64x12 array at654" |
| ?dup_00C48437 | 12 | $L26255 | $L26254 | push cb, push 3, push 0x0c, add 0x998 (m_998[3]) |
| ?Rva00C484A3Cleanup | 19 | $L26262 | $L26261 | push cb, push 6, push 0x28, add 0x9d4 (queues) |
| ?Rva00C484BBCleanup | 20 | $L26263 | $L26262 | push cb, push 3, push 4, add 0xad0 (m_ad0[3]) |

### Constructor-side funclets (section 932, [ebp-0x14] = this)

| Funclet | State | Current pin | Correct label | Code at correct label |
|---|---|---|---|---|
| ?dup_00C48AB8 | 8 | $L27832 | $L27831 | push cb, push 3, push 0x0c, add 0x94 (m_vectors094) |
| ?dup_00C48AD0 | 9 | $L27833 | $L27832 | push cb, push 3, push 0x1c4, add 0xb8 (m_slots) |
| ?dup_00C48AEB | 10 | $L27834 | $L27833 | push cb, push 0x40, push 0x0c, add 0x654 (m_654[0x40]) — matches "64x12 array at654" |
| ?dup_00C48B38 | 15 | $L27838 | $L27837 | push cb, push 3, push 0x0c, add 0x998 (m_998[3]) |
| ?Rva00C48BA4Cleanup | 22 | $L27845 | $L27844 | push cb, push 6, push 0x28, add 0x9d4 (queues) |
| ?dup_00C48BBC | 23 | $L27846 | $L27845 | push cb, push 3, push 4, add 0xad0 (m_ad0[3]) |

### Key byte-level proof for ?dup_00C483F5

Retail target (24B):
    68 f0 e6 41 00  6a 40  6a 0c  8b 45 e0  05 54 06 00 00  50  e8 6a e9 da ff  c3

$L26250 in compiled object:
    68 00 00 00 00  6a 40  6a 0c  8b 45 e0  05 54 06 00 00  50  e8 00 00 00 00  c3

Identical modulo relocation slots (00 00 00 00 vs resolved addresses).

$L26251 (current wrong pin) instead contains:
    8b 4d e0  81 c1 6c 09 00 00  e9 ...  8b 4d e0  81 c1 80 09 00 00  e9 ...
which cleans m_hash96c (+0x96c) and m_vector980 (+0x980) — a different member's
cleanup that shifted into this label slot during renumbering.

### Key byte-level proof for ?dup_00C48AEB

Retail target (24B):
    68 f0 e6 41 00  6a 40  6a 0c  8b 45 ec  05 54 06 00 00  50  e8 74 e2 da ff  c3

$L27833 in compiled object:
    68 00 00 00 00  6a 40  6a 0c  8b 45 ec  05 54 06 00 00  50  e8 00 00 00 00  c3

Identical modulo relocations. Current pin $L27834 has the m_hash96c/m_vector980
cleanup instead.

## Parent bodies verified

The scoped build passes 19/21 functions. The parent constructor (0x006B0E00)
and destructor (0x006ACF50) byte-match. Only the two funclets with stale pins
fail byte comparison because the build checks code at the wrong label.

## Fix

Run `python3 tools/eh_state_pins.py --source game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerConstructor.cpp --fix --model <model>`
to repin all 12 funclets. The tool reports each as "wrong" with "unique" proof
(no twins, unambiguous). No C++ source change is needed — the codegen is
correct, only the label numbers shifted.

## Claims conflict

At analysis time, RVAs 0x00C483F5 and 0x00C48AEB were claimed by
`0xff8/agent-3` (note: "Repair clean b4da0a1c81 InGameUI and MilesAudioManager
cleanup pins after d47d2ffd34 using retail unwind evidence") and parent RVAs
0x006ACF50/0x006B0E00 by `0xff8/agent-7`. This analysis was performed without
editing any gated files.
