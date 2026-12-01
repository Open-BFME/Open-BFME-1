# W3DTankDraw's destructor is public (both digits)

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`; measured
through `tools/ilt_oracle.py`, and read the way `ilt_guard` reads it -- the
`check` CLI mistrusts RVAs above 0x401000 and re-bases them, so the ledger's own
integer RVA is the authority).

| body | rva | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??1W3DTankDraw@@UAE@XZ` | 0x0077EDD0 | p=5.87e-04 (exact) | `@@MAE` |
| `??_GW3DTankDraw@@UAEPAXI@Z` | 0x0077F190 | p=3.26e-03 (exact) | `@@MAEPAXI` |

`W3DTankDrawDestructor.cpp` is a BFME-layout stand-in, so the `protected:`
digit was a guess of the reconstruction rather than a donor header's constraint.
It moves to `public:`, which re-spells both the destructor and the
scalar-deleting destructor the same unit emits (the destructor is the class's key
function). `./build.sh` reports `Functions: OK 2/2`: the 311-byte and 30-byte
bodies are byte-identical, only their names moved.

Both rows were renamed IN PLACE with `tools/ilt_repair.py` `rewrite_ledger` plus
its `tombstone`. The old spelling's `route=` pin (`0x00025EA5`, the ILT stub
retail's deleting-destructor callers encode) follows its target row: a `route=`
row is admissible only while the body it routes to carries a matched row *for
that same name*, so it was renamed in place too and `pin_consistency --check`
re-derives it from the image (356 route= rows, OK).
