# Wave 10 lane B: the lift queue re-measured, one row landed

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`.
Queue: `python3 tools/lift_lane.py` — 94 bodies, 74 servable, worked from the top
(largest first) down to about 1 KB; a lane-mate worked the same queue from the
bottom.

## Landed

`0x005CCAB0` `?writeINI@ParticleSystemTemplate@FXParticleSystem` — 1568 B, the
largest servable row in the queue. Details, including the pin-route that
unblocked it and the false `name_regression` pair it produces, are in
`20261211-005ccab0-stream-text-pin.md`. **The generalisable lead: a body whose
only defect is an unresolved STLport/stream member is often landable through a
`symbols.csv` pin that already carries `route=` to the same retail body — check
`symbols.csv` before recording `callee/external-stlport-ownership`.**

## The rest of the top of the queue, re-probed against this master

Every row below was re-probed this session; the numbers are from the *current*
tree, not from the verdict that banked them. `probe` reports `ours/retail`,
non-relocation byte differences and normalised shape.

| rva | size | bank | re-measured now | what the bank is missing |
| --- | --- | --- | --- | --- |
| 0x0098ED30 `LineGroupClass::Render` | 4100 | `0x0098ed30.cpp` | 4100/4100, 35 diff, shape 0.995 | one x87 four-term dot product: retail merges two partial sums with `faddp st(2)` then adds the `[ebp-0xdc]` term to the *combined* result, ours adds that term to one partial and merges with `fadd st(1)`. 16 verdicts; 8 commutations, all flat term orders, named partials, `mulVector3` and the ZH source are all measured dead |
| 0x000C6930 `ActionManager::canDoSpecialPowerAtLocation` | 3094 (**true 3447**) | `0x000c6930.cpp` | 3447/3447, 2012 diff, shape 0.809 | 110 structural differences from +0x24; the whole body is a reconstruction, not a shape residue. Identity is also blocked: `ilt_oracle` CONFIRMS the `PBVCoord3D` spelling and CONTRADICTS the ledger's `PBU`, so the row needs `--correct-identity` with the oracle evidence |
| 0x003F3460 `Pathfinder::findClosestPath` | 2701 | `0x003f3460.cpp` | 2747/2701, 1901 diff, shape 0.895 | 46 B too long and 63 structural diffs; the bank is not the same body |
| 0x004445C0 `InGameUI::createMouseoverHint` | 2194 | `0x004445c0.cpp` | 2194/2194, 181 diff, shape — | correct size, 181 diffs from +0x1343 (one tail region); worth a look for anyone with a fresh idea |
| 0x004A2500 `ControlBar::evaluateContextUI` | 1571 | `0x004a2500.cpp` | **does not compile standalone** | the bank is a *fragment* to be spliced into `ControlBar.cpp` after `switchToContext` (its own header says so); `Bool` and `The*` are undeclared outside that TU, so re-measuring it means porting it into `game/.../ControlBar/ControlBar.cpp` first. Last recorded 1561/1571 |
| 0x00440B40 `InGameUI::init` | 1091 | `0x00440b40.cpp` | **does not compile standalone** | same fragment shape (`The`/`b` undeclared at line 75); the lift name is even different (`?createReplayControl`) |
| 0x00853610 `INI::prepFile` | 1037 | `0x00853610.cpp` | 1038/1037, 196 diff, shape 0.950 | 19 structural diffs from +0xcb |
| 0x0023E5F0 `parseHordeContainComboHorde` (lift name is `postProcessLoad@WeaponStore`) | 1017 | `0x0023e5f0.cpp` | 1018/1017, **53 diff**, shape 0.990 | the closest row in the queue and a single defect: the message must be destructible (for retail's state store), its scope must close (for the dead arg3 slot) and no destructor call may be emitted. 13 spellings and the two 0x18 routes are measured in the bank's own header; the row also needs `--correct-identity` |
| 0x003F2F60 `Pathfinder::findPath` | 1016 | `0x003f2f60.cpp` | **does not compile** | line 140 includes `../../Common/BfmeOneHundredSixtyEight.cpp`, which is not in the tree |
| 0x001D29A0 `Object::Object` | 4246 | `0x001d29a0.cpp` | bank defines another symbol | compiles, but not under the ledger name |
| 0x0065CA50 `PSThreadClass::Thread_Function` (lift name is `dispatchEvents@BFMENetworkBackend`) | 3235 | `0x0065ca50.cpp` | 3308/3235, 2055 diff | the bank is a different body under a different name; identity unresolved |
| 0x002A9850 `SpecialAbilityUpdate::triggerAbilityEffect` (lift name is `~WeaponSetSpecialAbilityUpdate`) | 2403 (**true 2531**) | `0x002a9850.cpp` | 2519/2531, 1900 diff, shape 0.931 | needs both `--correct-identity` and a real reconstruction; 26 structural diffs from +0x2d |

## What is still not worth serving to a lift lane

Unchanged from wave 9 and re-confirmed by the queue print this session: the 35
MMX/SSE rows cannot be written in C++ with this toolchain (`and esp,-8` from any
`__m64`/`__m128i`), `0x00010F1E` and `0x00024ADC` are boundary errors over ILT
thunk runs, and `0x009F6C60` is CRT machinery.

## Traps

- Three preferred stashes in this queue are fragments or malformed rather than
  standalone bodies (`0x004a2500`, `0x00440b40`, `0x003f2f60`, plus the 0x5CCAB0
  bank this wave replaced). `python3 tools/probe.py` on the preferred stash is
  the cheapest first move on any row here: a "no new hypothesis" reading can
  just mean the stash never compiled under the class TU.
- `lift_lane.py` prints the *ledger* size for the three rows with a proven
  extent correction. Probe those with `--size` or the diff is meaningless
  (0x000C6930 -> 3447, 0x000F1430 -> 415, 0x002A9850 -> 2531).
