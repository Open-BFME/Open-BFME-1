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

## PlayerFilter0028AE90 -> Rva0016A9F0FunctorValueWrapper (0x01097144)

`CommandButtonHuntUpdateScanClosestTarget.cpp` and `VeterancyCrateCollideExecute.cpp`
each declared a private `class PlayerFilter0028AE90 : public PartitionFilter` whose
name came from the *row's own* RVA 0x0028AE90, not from the table it installs. The
scanning row's DIR32 site reads 0x01097144, and the unit's own evidence block already
records that table as `vtable 0x01097144 (three slots: destructor, allow,
getPlayerMask)` with slot [1] = 0x00430C6F and slot [2] = 0x0043A9E0.
`dir32_addresses.csv` records 0x01097144 as `??_7Rva0016A9F0FunctorValueWrapper@@6B@`,
and two other units already model this same filter shape under that name:
`game/GameEngine/Source/GameLogic/AI/AIAttackFireWeaponStateUpdateThunk.cpp:270` and
`game/GameEngine/Source/GameLogic/Object/Update/LargeGroupBonusUpdate_update.cpp:228`
(both `class ... : public PartitionFilter` with a single `Player *` member and the same
`allow`/`getPlayerMask` overrides). Zero Hour's
`GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h:637` shows the shape is
one shared filter class, not one class per call site, which is what the single retail
table says too. The private per-unit name is therefore the outlier; the recorded
spelling is used instead, and the row's own gate passes with the exemption deleted.

## PlayerFilter0041E9E0 -> Rva0016A9F0FunctorValueWrapper (0x01097144)

`game/GameEngine/Source/GameClient/DrawableTiming0041E9E0.cpp` declared its private
`class PlayerFilter0041E9E0 : public PartitionFilter` with the destructor / `allow` /
`getPlayerMask` shape and named it after the row's own RVA 0x0041E9E0. The row's DIR32
site reads 0x01097144, which `dir32_addresses.csv` records as
`??_7Rva0016A9F0FunctorValueWrapper@@6B@`; that is the same single filter table the two
already-named units model (AIAttackFireWeaponStateUpdateThunk.cpp:270,
LargeGroupBonusUpdate_update.cpp:228). One retail table cannot belong to four different
call-site classes, so the per-unit name is the outlier and the recorded spelling is
used.

## PlayerFilter002A1780 -> Rva0016A9F0FunctorValueWrapper (0x01097144)

`game/GameEngine/Source/GameLogic/System/VictorySystemNotifyCell.cpp` and
`game/GameEngine/Source/GameLogic/Object/Update/Rva002A1780NearestObject.cpp` each
declared the same destructor / `allow` / `getPlayerMask` / `Player *` filter under the
row's own RVA (0x002A1780). Both DIR32 sites read 0x01097144 -- the unit's own comment
already says `vtable 0x01097144: base vtable, m_next, Player* at +8` -- which
`dir32_addresses.csv` records as `??_7Rva0016A9F0FunctorValueWrapper@@6B@`, the name two
other units already use for this filter shape. The per-row spelling is the outlier.
