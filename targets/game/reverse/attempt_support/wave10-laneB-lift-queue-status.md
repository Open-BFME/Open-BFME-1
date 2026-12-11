# Wave 10 lane B: the lift queue after this wave, and the one lever it wants

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`,
72 minutes of body work plus the suspect-extent triage. Read this as the *delta*
on wave 9's two notes (`wave9-laneG-lift-queue-saturation.md`,
`20261210-laneG-wave9-r3-residue.md`) — the composition has not changed, so this
page is only what wave 10 measured, closed, and could not move.

## Composition, recounted independently (capstone, this checkout)

| class | rows | bytes |
| --- | --- | --- |
| bodies using `mmN`/`xmmN` | 35 | 7,774 |
| integer bodies | 39 | 43,982 |

Same split as wave 9. No row is misclassified: every one of the 35 has at least
one MMX/SSE operand and none of the 39 has any. The 34-row "intrinsics" wall
therefore still stands, and the servable queue is 39 integer bodies at
register-coloring / frame-layout walls.

## Closed this wave (do not re-run)

| rva | what was measured | result |
| --- | --- | --- |
| `0x00454EF0` `WaypointMap::update` | the two levers its handoff named: a fifth live value, and `throw()` on the STL callees | six spellings inert at 366 / 50 / shape 0.992; the two that change size change it wrong (362/177, 365/200). `throw()` is unreachable without a header edit. |
| `0x00204B50` `ReplenishUnitsBehavior::update` | the frame-packing lever | four spellings inert; hoisting the filter chain out of its full-expression drops shape to 0.957 |
| `0x0024EB00` `SlaughterHordeContain::onDie` | the "one missing frame slot" premise | it is a callee-saved mirror: retail runs four live values and spills the iterator, the bank runs three. Five spellings to restore the fourth are all inert |
| `0x0024C530` `?rva0024C530` | the `/FAsc` slot map wave 9 asked for | it refutes "one more 4-byte temp": `_nested`/`_this` already sit at retail's offsets, `_objects` is 0x18 away, and no declaration order moves the frame off 0x6d4 |
| `0x001458A0` `ThingTemplate::parseModuleName` | named-local spellings for the varargs fold | four spellings folded straight back (782 / 29 / 0.967); naming all three arguments gives 778 / 240 |
| `0x0021FDC0` `GarrisonContain::exitObjectViaDoor` | decoded the whole 2-byte residue | retail's `mov edx,eax` exists only because its byte count lands in EAX; ours folds into `imul ecx`. Root cause is liveness (see below), not statement order |
| the 14 suspect-extent rows | first triage ever done | 3 interior fragments, 1 short extent, 9 with a fine extent and a wrong **name** — see `wave10-laneB-suspect-extent-triage.md` |

## The one lever this queue now wants

Three independent rows reduce to the same statement: **our body keeps fewer
values live than retail's**, and MSVC's allocator answers that by reusing a
register retail could not use.

- `0x0024EB00`: retail has this/sentinel/obj/zero live, so the outer iterator
  spills to `[esp+0x18]`; ours has three live and keeps the iterator in EBP.
- `0x0021FDC0`: ESI is dead after `updateGoal` in our body and live in retail's,
  so ours takes ESI for the vector base and misses retail's 2-byte `mov edx,eax`.
- `0x0024C530`: retail's copied list sits at `[esp+0x40]` while ours sits at
  `[esp+0x28]`, with the frame 8 bytes larger.

A lever that lengthens a specific value's live range without changing the
instruction stream -- that is, something other than a named alias, which is
measured inert on all three -- would plausibly close `0x0021FDC0` (2 bytes) and
move the other two. `docs/shape_levers.md` has no entry for it.

## Recommended next step

The servable list should not be served to another lift lane without that lever:
39 bodies, 3 to 18 verdicts each, every one at the walls above. The two closest
rows in the whole queue are `0x0021FDC0` (2 bytes) and `0x003F2F60` (9 structural
differences, 1017/1016 B, bank is a standalone TU whose `#include
"../../Common/BfmeOneHundredSixtyEight.cpp"` resolves only from
`game/GameEngine/Source/GameLogic/Pathfinder/`).
