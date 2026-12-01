# W3DView's deleting destructor is public, and so is its destructor

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`).

| name | address | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??_GW3DView@@UAEPAXI@Z` | 0x007463F0 (body) | p=1.57e-03 (exact) | `@@MAEPAXI` |
| `??1W3DView@@UAE@XZ` | 0x00044684 (ILT stub) | p=1.89e-03 (exact) | `@@MAE` |
| `??_GW3DView@@UAEPAXI@Z` | 0x00041191 (ILT stub) | p=9.13e-04 (G/E alias twin) | `@@MAEPAXI` |

`W3DViewDeletingDestructor.cpp` is a stand-in that only exists to emit the
30-byte scalar deleting destructor, so its `protected: virtual ~W3DView();` plus
`friend void forceW3DViewDeletingDestructor();` were reconstruction scaffolding.
With the digit measured public the class needs neither: the destructor becomes
`public:` and the friend line goes. `./build.sh` reports `Functions: OK 3/3`
across this unit and `W3DViewAdjustorThunks.cpp` (whose `??_EW3DView` / `?reset`
thunks are unaffected), so the 30-byte body is byte-identical.

The row was renamed IN PLACE with `tools/ilt_repair.py rewrite_ledger` and
tombstoned. Two `symbols.csv` pins followed their subject and are no longer
contradicted: the protected complete destructor `0x00044684` and the vtable-slot
zero stub `0x00041191` now carry the `@@UAE`/`@@UAEPAXI` spellings, matching the
`??_EW3DView@@UAEPAXI@Z` pin already at that stub. `pin_consistency --check` is
OK, so the G/E pair on one stub stays a folded alias, not a second body.

## The vector spelling on the same stub

`W3DViewAdjustorThunks.cpp` emits the WPM adjustor thunk `??_EW3DView@@WPM@AEPAXI@Z`
(0x00746170), whose `jmp` names the *vector* deleting destructor
`??_EW3DView@@UAEPAXI@Z`; retail encodes ILT stub 0x00041191 at that site, so
that pin has to stay. With the body now correctly rowed as
`??_GW3DView@@UAEPAXI@Z`, the stub's second name reads as a conflicting identity,
which the image cannot resolve: G and E are the same deleting destructor and only
one of them can be the body's name. The stub keeps both, under an override whose
caller is verified from the adjustor thunk's own object:

    pin-identity-override: ??_EW3DView@@UAEPAXI@Z 0x00041191 caller=0x00746170 the WPM adjustor thunk at 0x00746170 jumps to the vector deleting destructor's ILT entry 0x00041191, whose body 0x007463F0 the ledger names ??_GW3DView@@UAEPAXI@Z; G and E are one deleting destructor
