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

## Round 5 (2026-12-10, wave 54 decoupe, claude-opus-5-5, about 15 minutes)

Started from the cleaner source `attempt_history/0x001b9d00/d97c604b…` (934 B,
653 diffs). Each row changes only the block named; tools/probe.py, size 972,
scratch compiles only. No variant reproduces the dx spill. The best, B, gains
3 bytes (650 diffs, shape 0.803 with 22 structural differences, against 0.799
and 21): too little, and the helper has no evidence, so the bank is unchanged.

| variant | ours | diffs | distance or mirrored block |
| --- | --- | --- | --- |
| A: 2D struct temporary `d2.x/.y`, `sqrt(x*x + y*y)` | 934 | 653 | same code as scalars, both on the x87 stack |
| D: same struct with an inline `length()` member | 934 | 653 | same as A |
| B: inline helper by value `len(obj.x-goal.x, obj.y-goal.y)`, `sqrt(x*x+y*y)` | 934 | 650 | obj.y loaded first (retail +0x95 matches), but dy finishes before dx; no spill |
| C: B with `sqrt(y*y + x*x)` | 934 | 650 | same bytes as B |
| G/H: helper with parameters swapped (y, x), both sum orders | 934 | 651 | dx first, no spill |
| E/F: `dy` declared before `dx`, both sum orders | 934 | 652 | obj.y first, no spill |
| L: mirrored goal as copy, `*= 2`, `-= goal` per member | 954 | 672 | only z goes through an integer copy; goalPos lands in EBP |
| M: copy, then `delta.c = delta.c*2 - goal.c` | 948 | 665 | worse |
| N: `delta = *obj->getPosition()` through the WWMath `Coord3D` with an inline member-wise `operator=`, then `*= 2`, `-= goal` | 954 | 672 | same bytes as L |
| Q1: plain `struct Coord3D` (`Lib/Coord3D.h`, implicit copy), same statements as N, plus a local whose class has an empty destructor at the top | 968 | 685 | mirrored block reproduces retail's sequence (below); shape 0.793, 23 structural differences, against 0.799 and 21 for the bank |
| Q2: Q1 without the empty-destructor local | 925 | 788 | no EH frame at all: with the plain struct, `Coord3D delta` no longer gives the state |

Retail's mirrored-goal block at +0x245 copies obj.x/.y/.z into `delta` with three
integer moves, reloads x and y with `fld` from the delta slots, doubles each
with `fadd st0,st0`, stores and reloads only the doubled z, then subtracts goal
x, y, z. Q1 emits that same instruction sequence (+0x28B..+0x2D8 in ours:
`mov edx,[esi+0x38]` … `mov [esp+0x24],edx; fld [esp+0x24]; fadd st0,st0` …
`fld [esp+0x28]; fsub [ebp+8]; fstp [esp+0x28]`). Only the registers and stack
offsets differ: goalPos is reloaded into EBP (`mov ebp,[esp+0x44]`) because BL
still holds modelTransition, and every offset is 4 lower (frame 0x1c). This is
the measured lead from this round: a whole-struct copy with an implicit
(bitwise) copy assignment, as in the plain canonical `Coord3D`, and not
member-wise float assignments (L, N), which the compiler forwards into direct
`fld [esi+…]` loads. The Q1 changes against `d97c604b`:

```
-// cl: /Igame/Libraries/Source/WWVegas/WWMath /O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc
+// cl: /Igame/Libraries/Include /O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc
-#include "coord3d.h"
-inline Coord3D::Coord3D(const Coord3D &p) {x=p.x;y=p.y;z=p.z;}
-inline Coord3D::~Coord3D() {}
+#include "Lib/Coord3D.h"
 (Object view)  +const Coord3D *getPosition() const { return (const Coord3D *)&m_x; }
 (new class)    class Rva001B9D00EmptyDtor { public: ~Rva001B9D00EmptyDtor() {} char *m_unused; };
 (top of move)  +Rva001B9D00EmptyDtor frameOwner;
 (mirrored goal)
-    delta.x=obj->m_x*2.0f-goalPos->x;  (and y, z)
+    delta = *obj->getPosition();
+    delta.x*=2.0f; delta.y*=2.0f; delta.z*=2.0f;
+    delta.x-=goalPos->x; delta.y-=goalPos->y; delta.z-=goalPos->z;
```

The symbol then mangles with `PBUCoord3D` (struct key). The `getPosition` cast
is a scratch accessor only; a real body needs the Object view's position as a
`Coord3D` member (offset 0x38), which is not established yet. The distance
block has the same signature in reverse (dx stored to the delta.x slot and read
back twice, dy kept on the stack); none of the scalar, 2D-struct or helper
forms above reproduces it. Remaining blocker for both blocks: modelTransition
in BL instead of the dead `obj` parameter slot keeps EBX away from goalPos.
