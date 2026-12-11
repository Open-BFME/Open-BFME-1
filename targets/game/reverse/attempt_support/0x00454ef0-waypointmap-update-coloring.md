# 0x00454EF0 ?update@WaypointMap@@QAEXXZ — 366/366 B, register coloring only

Bank: `targets/game/reverse/attempts/0x00454ef0.cpp`, probe shape 0.992,
50 non-relocation bytes, 22 relocations, size exact. The TU compiles as banked
(it needs the `// cl:` include set in the stash, which resolves here).

## What is left

Two structural differences, both one permutation of the same four values:

| value | retail | bank |
|---|---|---|
| `this` | EBX (`mov ebx,ecx` @+0x25) | ESI |
| constant 0 | EDI (`xor edi,edi` @+0x21) | EBX |
| `m_waypoints` cache | EBP (@+0x82) | EDI |
| `it` | ESI (`mov esi,eax` @+0x98) | EBP |

Retail also issues `push edi` with the other three saves at +0x20, while the
bank pushes it at +0x24 because its EDI is not live yet. Every instruction,
displacement, branch and relocation after +0x43 is otherwise identical, so this
is MSVC's coloring, not a source-order property of the loop.

## Tried and measured in this round (all 366 B / 50 diffs / shape 0.992)

- `WaypointMap::const_iterator it = firstWaypoints->find(...)` on one line
  instead of a separate declaration plus assignment;
- the same with `const WaypointMap *firstWaypoints`.

Earlier rounds already ruled out a self alias, an earlier iterator declaration,
a mutable iterator, pointer-select `max`, an earlier map-cache definition, and
the complete owning TU with a static `m_waypoints` (376 B).

## Next lever, if anyone wants it

Nothing in `docs/shape_levers.md` addresses a cyclic permutation of four
callee-saved values. The remaining candidates are a fifth live value that would
push the 0 constant out of EBX (for example a `Bool` result or an
`Int *spots = &m_numStartSpots` held across the loop), or giving the
`_Rb_tree::clear`/`operator[]` calls a `throw()` declaration so the zero's live
range changes. Do not re-run the two spellings above.

## Wave 10 lane B: both named levers measured inert

2026-12-11, model=deepseek-v4-1-flash-1017, t=22min. Bank and probe unchanged at
366/366 B, 50 non-relocation bytes, shape 0.992: the residue is still the same
four-value rotation (retail `this`=EBX `0`=EDI `m_waypoints`=EBP `it`=ESI with
`push edi` at +0x20; bank `0`=EBX `this`=ESI `m_waypoints`=EDI `it`=EBP with
`push edi` at +0x24).

The two candidates "Next lever" named above were run, six spellings, all inert
at 366 B / 50 diffs / shape 0.992 unless noted:

| spelling | result |
| --- | --- |
| `Int *spots = &m_numStartSpots` live across the loop (`*spots` for the store, the increments and the `max`) | 366 / 50 / 0.992 |
| `Bool anySpot` set in the loop and read after the `max` | 366 / 50 / 0.992 |
| `WaypointMap *self = this` alias for both `operator[]` stores | 366 / 50 / 0.992 |
| `Int numSpots` local accumulator, single store after the loop | **362 / 177 / 0.918** |
| `m_numStartSpots = 0` hoisted above the first `find`/insert block | **365 / 200 / 0.975** |
| `<=`-free `while ( it != m_waypoints->end() )` spelling of the first find |

So the "fifth live value" idea does not move the coloring: the allocator gives
the zero EBX regardless of how many other values are live, and the two
rewordings that do change the size change it in the wrong direction (the
accumulator drops the in-loop store retail keeps, the hoisted zero moves it
before the first `find`).

The `throw()` half of that lever is unreachable from this TU: `_Rb_tree::clear`
and `operator[]` are declared in the vendored STLport headers, and this lane may
not edit a header or shim (the commit hook runs the full gate for it).

Conclusion unchanged: MSVC 7.1 colors a cyclic permutation of four callee-saved
values here and no source-order property reaches it. Do not re-run these six.
