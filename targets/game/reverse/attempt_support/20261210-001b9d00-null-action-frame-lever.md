# 0x001B9D00 (972 B, gen-dump row `?d_001b9d00@@YAXXZ`): NULL-action EH frame reproduced

2026-12-10, wave 54 decoupe round 4, model claude-opus-5-5, about 20 minutes.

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

## Measurements (tools/probe.py, size 972, scratch compiles only)

| source | ours | diffs | shape |
| --- | --- | --- | --- |
| 891 B draft (attempt_history 70c9ad33, `/EHsc-`) | 891 | 754 | 0.765 |
| + frame lever | 936 | 683 | 0.789 |
| + downhill test `obj->m_z < goalPos->z` | 936 | 681 | 0.793 |
| + `distance < eps` | 936 | 681 | 0.793 |
| + atan2 operands as locals, y then x (banked) | 934 | 653 | 0.799 |
| `sqrt(dy*dy + dx*dx)` (on the 681 row) | 936 | 681 | inert |

Evidence for the two semantic corrections:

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
   keeps goalPos in EBX, while ours uses BL for modelTransition.
2. Distance at +0x95: retail loads obj.y, then dx = obj.x - goal.x, spills dx to
   +0x20, then dy = obj.y - goal.y, sums dy*dy + dx*dx. A spill means dx (or a
   struct member holding it) is live in memory. Try a 2D temporary
   (`Coord2D`-like struct or the delta Coord3D itself) before more operand orders.
3. Later blocks (modelTransition flags, mirrored goal, circling radius, appearance
   7/4) are unchanged from the 891 B draft. The draft still casts `this` to several
   address-qualified views; those names are not identities.

Bank: `targets/game/reverse/attempts/0x001b9d00.cpp` (934 B, 653 diffs). Earlier banks
stay in `attempt_history/0x001b9d00/`.
