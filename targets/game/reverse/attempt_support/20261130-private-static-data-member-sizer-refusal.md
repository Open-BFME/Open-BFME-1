# Private static data members: the sizer's access grammar refuses them

Measured 2026-11-30 in the owned-table-rows lane (squad 21) on the census image
(2026-11-29, bae96e9c26).

## What was found

`PeerThreadClass`'s three broadcast-stat tables are real, byte-perfect and
**cannot be rowed by `add_data_match.py` today**:

| dir32 name | VA | retail bytes | extent proven by |
|---|---|---|---|
| `?s_keys@PeerThreadClass@@0PAPBDA` | 0x012B9670 | 8 string pointers: b_locale, b_wins, b_losses, b_points, b_side, b_pre, **b_rank1v1, b_rank2v2** | 0x012B9690 is `s_values` |
| `?s_values@PeerThreadClass@@0PAPBDA` | 0x012B9690 | 8 pointers, stride 0x14 into `s_valueBuffers` | 0x012B96B0 is the first zero word after it |
| `?s_valueBuffers@PeerThreadClass@@0PAY0BE@DA` | 0x012F7468 | 160 zero bytes (8 x 20) | `?localIP@@3IA` starts at 0x012F7508 |

dir32 spells the first two addresses twice: `?DualIndexedDispatchSixFirst@@3HA`
is 0x012B9670 and `?DualIndexedDispatchSixSecond@@3HA` is 0x012B9690, the same
bytes under a second name.  One owner per address, so a row (if one could land)
would leave those two as reader-side aliases.

Every one of the 8 key literals is byte-equal to the string retail points at,
and the eight `s_values` slots hold 0x012F7468 + i*20 for i = 0..7, which is
exactly `char [8][20]`.  `0BE` in the mangling decodes as 0x14 = 20, so the
mangled element size agrees with the stride.

## The refusal

    add_data_match: no size is proven for ?s_keys@PeerThreadClass@@0PAPBDA:
    ?s_keys@PeerThreadClass@@0PAPBDA cannot be named from its TU

`data_rows._cpp_data_access` decodes MSVC access digits **1/2/3 only**
(protected/public/global) and says in its own docstring that private `0` is not
admitted, so `compiled_size` never builds a `sizeof` probe and `symbol_size`
returns no proven size.  All three names carry `@@0...`.  Consistent with the
policy: `targets/game/reverse/data_rows.csv` has **zero** `@@0` rows.

This is not a boundary or identity problem and not a stale-pin problem: the
bytes, the extents and the type are all established.  It is one missing case in
the sizer's access grammar -- a private static data member needs either
`friend`-style probing or a `#define private public` probe (which changes every
method's mangling in the same TU and would not reproduce the real object).

## Consequence for the lane

Ten further candidates in the survey below carry `@@0` (any `?s_...@Class@@0...`
table) and are refused for the same reason.  Do not re-derive them one at a
time; either extend the sizer's access grammar in `data_rows.py` (a tool change
with its own gate) or leave them unrowed.  `s_keys`/`s_values`/`s_valueBuffers`
are the smallest complete example to test an extension against, because their
extents are fixed at both ends by named neighbours.

## The source repair that did land

Retail has **8** broadcast keys, not the 6 Zero Hour's `USE_BROADCAST_KEYS`
block spells: `b_rank1v1` and `b_rank2v2` are BFME 1 additions, and the buffer
width (20) and the order (keys, buffers, values) already agreed.  With
`NumKeys = 8` and the two keys plus their buffers added to
`PeerThread.cpp`, all 55 matched bodies in the TU still byte-match and the two
extra array slots are byte-equal to retail, so the constant is now retail's.
That repair is independent of the refusal and is safe to keep.
