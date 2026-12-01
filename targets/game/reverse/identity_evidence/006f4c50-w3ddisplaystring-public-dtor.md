# W3DDisplayString's destructor is public; its old spelling pins to the ILT thunk

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`, measured
9.78e-04; `tools/ilt_oracle.py check NAME RVA`).

| body | rva | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??1W3DDisplayString@@UAE@XZ` | 0x006F4C50 | p=9.78e-04 (exact) | `@@MAE` (slot 55466) |
| `??_GW3DDisplayString@@UAEPAXI@Z` | 0x006F4F20 | p=4.31e-03 | `@@MAEPAXI` |

So the destructor (and the deleting destructor) are `public:` in retail, while
the shim's class body takes its `protected:` destructor from the donor
`MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE` macro in `GameMemory.h:623-625`. The
destructor lives in a one-symbol TU (`W3DDisplayStringDestructor.cpp`), so the
access is bridged there only:

```cpp
#define protected public
#include "W3DDevice/GameClient/W3DDisplayString.h"
#undef protected
```

which emits `??1W3DDisplayString@@UAE@XZ` and moves no other name -- the file
defines nothing but the destructor. `./build.sh` reports `Functions: OK 4/4`.

Ledger: row 0x006F4C50 renamed IN PLACE with `tools/ilt_repair.py`
`rewrite_ledger` (never delete+add), `tombstone` records the old name, three
`parent=` fields follow, and `tools/eh_state_pins.py --fix` repointed the three
unwind funclets (`$L45192`/`$L45193`/`$L45194` -> `$L46185`/`$L46186`/`$L46187`)
with the EH map byte-verified.

## Why the sibling TU keeps the `MAE` spelling (and why that is still honest)

`W3DDisplayString.cpp` emits `??_GW3DDisplayString@@MAEPAXI@Z`, whose body calls
the destructor through its own class view. Bridging that TU too would also make
`?computeExtents@W3DDisplayString@@IAEXXZ` public, and the oracle *contradicts
both* spellings at 0x006F5420 (it reports the body at slot 34986:21541, i.e. it
is inlined and no re-spelling of the name can match), so the rename is not
landable and the TU must keep its unbridged view.

`tools/unresolved_pins.py --apply` therefore takes the pin address from the red
row's own retail bytes, not from the ledger: the call site in 0x006F4F20 is
`E8` with a zero compiled displacement, and the retail displacement lands on
0x00044B57, a 5-byte ILT thunk

```
0x00044B57  e9 f4 00 6b 00   jmp 0x006F4C50
```

which is the destructor body. The pin is recorded as an **ABI view**
(`abi-view=??1W3DDisplayString@@UAE@XZ`): the spelling exists only because the
shim's class body takes a protected destructor from the donor pool-glue macro,
it asserts no identity, and `tools/abi_view.py --check` admits it (45 rows, 0
inadmissible). A plain pin would be refused by `tools/ilt_guard.py`, and rightly
so: the thunk's window belongs to the `@@UAE` name.

`./build.sh` on both files: `Functions: OK 23/23`. `pin_consistency --check` OK,
`ilt_guard --prune-baseline` drops 0x006F4C50's key, `alias_guard --staged` adds
no new alias to judge.
