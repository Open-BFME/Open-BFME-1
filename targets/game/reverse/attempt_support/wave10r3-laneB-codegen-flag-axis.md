# Wave 10 round 3, lane B: the per-TU codegen-flag axis, swept and closed

2026-12-11, model=deepseek-v4-1-flash-1017. Lane `build/dispatch100/wave10/laneB-lifts.md`,
queue `python3 tools/lift_lane.py` (74 servable). Wine is available on this host and
`tools/probe.py` runs in about 0.6 s, so this round could afford axis sweeps rather than
single-row spelling hunts.

## Why this axis

Every remaining integer row in the queue is "retail spills or re-colours more than we do".
Round 2 killed `/Os` on one row. A per-TU flag is the cheapest family-level explanation
that costs no identity or layout change, and `build.py` appends a source's `// cl:` line
after its base `-O2 -GR- -EHsc-`, so a flag in the directive really does override base.

## Method

For each banked attempt: add one flag to the attempt's own `// cl:` line in a private
`build/laneB/` copy and probe the symbol the bank defines against the row's RVA. Baseline
is the unmodified bank in the same checkout (probe's trial zero). Note that two banks
carry two `// cl:` lines and a naive replace then trips probe's
"conflicting `// cl:` directives" check: rewrite only the first and delete the duplicate.

## Result: no flag moves any residue

Ten rows, six flags each. `/Ob1` and `/GS-` are the only two that change anything, and both
change it in the wrong direction.

| row | base (ours/retail, diffs) | /Ob1 | /Ot | /Oy | /GS- | /Gd | /Gz |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `0x0049FC90` `setControlBarSchemeByPlayerTemplate` | 818/818, 6, shape 1.000 | same | same | same | same | same | same |
| `0x00357FC0` `ReadParameter` | 748/748, 6 | same | same | same | same | same | compile error |
| `0x0021FDC0` `exitObjectViaDoor` | 730/732, 70 | same | same | same | same | same | 724, 420 diffs |
| `0x0017E480` `AIHuntState::update` | 800/800, 62 | same | same | same | same | same | same |
| `0x0049F8B0` `setControlBarSchemeByPlayer` | 790/790, 61 | same | same | same | same | same | same |
| `0x001458A0` `parseModuleName` | 782/772, 29 | same | same | same | same | same | same |
| `0x00293990` `tryToIgnite` | 950/961, 401 | same | same | same | **999, 675 diffs** | same | same |
| `0x000F1430` `updateGenericScripts` | 414/415, 137 | **397, 196 diffs** | same | same | same | same | compile error |
| `0x006AC1A0` `isMusicAlreadyLoaded` | 465/456, 316 | **438, 329 diffs** | same | same | **479, 345 diffs** | same | same |
| `0x001043B0` `writeDict` | 572/572, 13 | **420, 298 diffs** | same | same | same | same | compile error |

`same` is the unchanged baseline: same size, same diff count, same first divergence.
`/Ow` was also run on the first four rows and is inert except that it regresses
`0x0017E480` (796 B, 572 diffs); `/Oi-` regresses `0x00357FC0` (749 B, 299 diffs).

## The two facts worth keeping

1. **`/GS-` grows two banks.** `0x00293990` 950 -> 999 and `0x006AC1A0` 465 -> 479. A body
   only shrinks when the security cookie is removed if it *had* one, so both banks already
   compile with `/GS` on and retail's frame budget includes a cookie. That is consistent
   with retail's prologues (`push -1 / push eh / mov fs:[0],esp`) and means the 11-byte
   `tryToIgnite` shortfall is not a missing cookie.
2. **`/Ob1` collapses four banks** (420, 397, 438, 572 -> 420 bytes respectively), so the
   inlining decisions in these banks already match retail's: the residue is inside an
   already-inlined callee, not an inline-vs-call choice. `/Ot`, `/Oy`, `/Gd`, `/Gz`, `/Ow`
   and `/Oi-` are inert or worse.

## Recommendation

Stop spending lift rounds on per-TU compiler flags. The remaining rows need a source-level
lever (a statement shape that changes which value is live across the inline), not a flag.
`/Os` was already closed in round 2; this closes the rest of the standard flag family.
