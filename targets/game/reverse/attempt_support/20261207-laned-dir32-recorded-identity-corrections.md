# Lane D, dispatch wave 2: private views corrected to the recorded dir32 identity

Each section below is the evidence behind one `name_corrections.json` entry of this
lane: a descriptive class name in a `game/` source replaced by the address-derived
identity that `targets/game/reverse/dir32_addresses.csv` records for the address
retail's DIR32 operand reads. The old name was a private, unproven view invented to
model an object; nothing in the ledger, the donor or retail's own tables establishes
it, and the recorded identity is the one the ledger proves or already holds.

`tools/name_regression.py HEAD :` flags the renames as descriptive-to-placeholder
regressions; these entries document them, and the gate that actually judges the row
is the row's own check (`tools/repair_queue.py pass-test`, which deletes the
`body_guard_baseline.csv` line only when `tools/build.py <source>` reports
`DIR32 addresses: OK`).

## MapObjectBase -> Rva00087370Deleting (0x0107C7DC)

`MapObjectDestructor.cpp` and `WorldHeightMapValidateName.cpp` each held a private
`class MapObjectBase { virtual ~MapObjectBase() {} };`. The vtable those views emit
was checked against retail: the DIR32 site in `??1MapObject@@MAE@XZ` (0x00088350)
reads 0x0107C7DC, a one-slot table whose slot 0 is the ILT thunk 0x00423DBC, which
routes to 0x00087370. That body is a matched row,
`??_GRva00087370Deleting@@UAEPAXI@Z` in
`game/GameEngine/Source/Common/ScalarDeletingDestructors.cpp`, and
`tools/dir32_record_guard.function_owner_problem` proves the table start at
0x0107C7DC owns exactly that class (retail's slots reach no other class's deleting
destructor), so the recorded name is the table's owner.

`MapObjectBase` is not refuted as a *plausible* WW3D spelling, but it is unproven:
no ledger row, no symbol pin and no donor declaration establishes it, and one address
can carry one identity. Retail's own class for 0x0107C7DC is the one whose deleting
destructor sits at 0x00087370, which the ledger records as `Rva00087370Deleting`.
The private views therefore take that name; the derived `MapObject` class (a matched
row at 0x00088350/0x00089360) is untouched, since a base-class spelling does not
enter a derived class's mangling.

The second recorded spelling at the address, `??_7Rva00087320@@6B@`, is still
referenced through `__identifier` by
`game/GameEngine/Source/Common/Rva00C6FCC0Cleanup.cpp` and stays recorded.
