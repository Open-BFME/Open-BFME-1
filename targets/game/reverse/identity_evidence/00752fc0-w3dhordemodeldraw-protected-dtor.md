# W3DHordeModelDraw's destructor is protected (both digits)

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`, measured
6.2e-4; `tools/ilt_oracle.py check NAME RVA`).

| body | rva | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??_GW3DHordeModelDraw@@MAEPAXI@Z` | 0x00752FC0 | p=1.83e-03 | `@@UAEPAXI` (slots 14626, 44271) |
| `??1W3DHordeModelDraw@@MAE@XZ` | ILT 0x000305F3 | p=7.83e-04 | `@@UAE` (slot 38806) |
| `??_GW3DHordeModelDraw@@MAEPAXI@Z` | ILT 0x000370B0 | p=5.22e-04 (G/E alias twin) | `@@UAEPAXI` (slot 44271) |

So this class, unlike most of the family, keeps its destructor `protected:`.
The wrapper TU emits `??_G` by instantiating the class from a free function, so
the access move alone dies with C2248; per `docs/shape_levers.md` ("A `friend`
line lets a protected destructor stay protected while the wrapper still emits")
the forcing function becomes a friend, which emits nothing:

```cpp
class W3DHordeModelDraw
{
protected:
    virtual ~W3DHordeModelDraw();
    friend void forceW3DHordeModelDrawDeletingDestructor();
};
```

`tools/ilt_repair.py apply --kind tu-access` refuses this group (C2248) because
it cannot add the friend, so the rows were renamed in place with the tool's own
`rewrite_ledger` (`FUNCTIONS`/`target_rva` and `SYMBOLS`/`address`) plus its
`tombstone`, as the tool's other paths refuse. `./build.sh` reports
`Functions: OK 1/1` for the file: the 30-byte wrapper is byte-identical, only
its decorated name moved. `pin_consistency --check` is OK, and the class's three
BASELINE keys are pruned. No TU outside this one names the destructor, so no
caller needed a pin.
