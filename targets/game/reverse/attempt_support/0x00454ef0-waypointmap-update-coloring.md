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
