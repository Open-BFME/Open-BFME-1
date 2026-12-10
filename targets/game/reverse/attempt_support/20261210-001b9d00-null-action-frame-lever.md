# 0x001B9D00 (972 B, gen-dump row `?d_001b9d00@@YAXXZ`): NULL-action EH frame reproduced

2026-12-10, wave 54 decoupe round 4, model claude-opus-5-5, about 35 minutes.

## What changed

The earlier verdicts stopped on `blocker=eh/degenerate-null-action-frame`: retail
FuncInfo 0x00DF73D8 has maxState 1, no try block and one unwind entry
{-1, NULL action}; the prologue is fs-first (`mov eax,fs:[0]; push -1; push
handler; push eax; mov fs:[0],esp; sub esp,0x20`) and no state store exists.

The frame-only lever from `docs/shape_levers.md` (landed at 0x003C7D20,
0x004C6A70, 0x004C6AA0, 0x002C4910, 0x0072EAA0 and 0x004DAFA0) reproduces that
frame in this body too:

- a local whose class has an EMPTY user-declared destructor at the top of the
  body (state 0, NULL action);
- two destructible locals in a dead loop `for (int i = 0; i < 0; ++i)` at the end;
- `/EHsc` instead of the draft's `/EHsc-`.

Our object (read with a private FuncInfo reader): maxState 1, nTry 0, unwind
{-1 NULL}, fs-first prologue, no state store. Bytes +0x00..+0x14 now match.

Refinement (same session, second bank): the extra empty-destructor local is not
needed. Without it the FuncInfo and the 934 bytes are unchanged; without the dead
loop the frame disappears (891 bytes, no FuncInfo). The only live object with a
destructor is the draft's `Coord3D delta`, whose user-declared destructor is
defined empty in the TU, so it is presumably state 0. The dead-loop-only source
is recorded as attempt_history `d97c604b`; re_log kept the first bank as the stash
because both measure the same.

## Measurements (tools/probe.py, size 972, scratch compiles only)

| source | ours | diffs | shape |
| --- | --- | --- | --- |
| 891 B draft (attempt_history 70c9ad33, `/EHsc-`) | 891 | 754 | 0.765 |
| + frame lever | 936 | 683 | 0.789 |
| + downhill test `obj->m_z < goalPos->z` | 936 | 681 | 0.793 |
| + `distance < eps` | 936 | 681 | 0.793 |
| + atan2 operands as locals, y then x (banked) | 934 | 653 | 0.799 |
| `sqrt(dy*dy + dx*dx)` (on the 681 row) | 936 | 681 | inert |
| banked row without the extra empty-destructor local (`d97c604b`) | 934 | 653 | 0.799 |
| `Bool modelTransition;` declared first, assigned in place | 934 | 653 | inert |
| `Bool modelTransition = 0;` at the top | 948 | 762 | worse: `push 0` in a hybrid prologue |
| globals `g_bfmeDefaultBR` (+0x15A) and `g_bfmeK1253` (+0x182) for 0.0f/0.5f | 934 | 652 | 0.793 |
| distance through `delta.x/.y` before `delta = *goalPos` | 948 | 665 | 0.806 |

The last row stores both delta members (retail stores only dx) but evaluates dy*dy
before dx*dx like retail.

Evidence for the three source corrections:

- Retail +0x42: `fld [esi+0x40]; fcomp [ebx+8]; test ah,5; jnp epilogue`, so it
  returns when obj.z < goal.z. Zero Hour `Locomotor::moveTowardsPositionLegs`
  opens with the same `getIsDownhillOnly() && obj->getPosition()->z < goalPos.z`
  return (a donor lead, not a BFME identity). The draft had `>=`.
- Retail +0xBC: `test ah,5; jp` around `desiredAngle = currentAngle`, a strict `<`.
- Retail +0x76 computes `goal.y - obj.y` first and has no `fxch` before `fpatan`;
  precomputing the two operands as locals reproduces +0x76..+0x91.

## Remaining mismatch (next hypotheses, untested)

1. Frame 0x1c against retail 0x20, so every stack offset shifts by 4. Retail slots:
   +0xc movementSpeed, +0x14 desiredAngle, +0x18 currentAngle, +0x1c old
   field3c, +0x20..+0x2b `Coord3D delta` (+0x20 first holds dx before the
   distance). Ours keeps movementSpeed in the dead `obj` parameter slot; retail
   keeps the modelTransition byte there (`mov byte [esp+0x3c],0` at +0xF8) and
   keeps goalPos in EBX, while ours uses BL for modelTransition. Both push EBP
   late (retail +0x160); retail keeps the 0x40000 model-condition mask in EBP
   (`test ebp,eax`), ours keeps 0xFFFFFF7F.
2. Distance at +0x95: retail loads obj.y, then dx = obj.x - goal.x, spills dx to
   +0x20, then dy = obj.y - goal.y, sums dy*dy + dx*dx. A spill means dx (or a
   struct member holding it) is live in memory. Going through `delta` itself
   stores both members (table above); a 2D temporary or a helper taking the
   difference by value is still untested.
3. Later blocks (modelTransition flags, mirrored goal, circling radius, appearance
   7/4) are unchanged from the 891 B draft. The draft still casts `this` to several
   address-qualified views; those names are not identities.

Bank: `targets/game/reverse/attempts/0x001b9d00.cpp` (934 B, 653 diffs, with the
extra local). The same bytes without it are in `attempt_history/0x001b9d00/d97c604b…`;
start from that cleaner source. Older banks stay in the same directory.
