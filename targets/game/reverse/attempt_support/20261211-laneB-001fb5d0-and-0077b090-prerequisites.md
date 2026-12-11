# 0x001FB5D0 and 0x0077B090: both are blocked on a class view, not on codegen

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Both rows were re-checked this session and both have their body already written.

## 0x001FB5D0 -- `??0FireWeaponWhenDamagedBehavior`, 652 B, bank score 1.0

`attempts/0x001fb5d0.cpp` compiles the Zero Hour constructor to the exact 652 bytes
under its own name, but the row is `??
0MobMemberSlavedUpdate@@QAE@PAVThing@@PBVModuleData@@@Z`
and `game/GameEngine/Source/GameLogic/Object/Update/MobMemberSlavedUpdate.cpp:83`
already defines that name as the present-unmatched twin. The blocker is ledger
identity: `dir32_addresses.csv` records the five secondary vtables
0x010A3F04/0x010A3E40/0x010A3E34/0x010A3DE8/0x010A3DD4 under
`??_7MobMemberSlavedUpdate@@6B...@`, while the module factory 0x00116F30 and ILT
0x0002A379 both point at FireWeaponWhenDamagedBehavior. No sanctioned tool renames
a secondary vtable record (dir32_record retire covers primary `??_7C@@6B@` tables
only), so this row cannot be closed from a lift lane. It stays as the round-3
verdict left it.

## 0x0077B090 -- `~W3DModelDraw`, 682 B, no body at all

The TU that should own it compiles and exports `??_GW3DModelDraw@@MAEPAXI@Z`
(deleting destructor) but not `??1W3DModelDraw@@MAE@XZ`: the only definition in
`game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DModelDraw.cpp`
sits inside `#if 0` at lines 1878-1886 (a Zero Hour copy explicitly marked
non-retail). Retail's body resets two vtables (`[esi]` and `[esi+0xc]`) and then
runs the compound destruction of the class's members through the
0x755E10/0x76B550/0x77AB30/0x7556A0 helpers, so writing it means restoring the
member list of the class in that TU -- a header-scale change, not a lift. The row
is correctly blocked.
