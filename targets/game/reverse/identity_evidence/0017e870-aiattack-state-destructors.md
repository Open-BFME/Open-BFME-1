# AIAttackAreaState and AIAttackSquadState destructors at 0017E870 and 0017D1F0

All addresses are RVAs unless labelled VA. Retail image:
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`.

| RVA | size | old row (Q4OwnedPtrDtors.cpp) | identity | new home |
|---|---|---|---|---|
| 0x0017E870 | 106 | `??1Rva0017E870@@UAE@XZ` | `??1AIAttackAreaState@@UAE@XZ` | `game/GameEngine/Source/GameLogic/AI/AIAttackAreaStateCtorThunk.cpp` |
| 0x0017D1F0 | 106 | `??1Rva0017D1F0@@UAE@XZ` | `??1AIAttackSquadState@@UAE@XZ` | `game/GameEngine/Source/GameLogic/AI/AIAttackSquadStateCtorThunk.cpp` |

## Identity

Facts from the BFME 1 image and ledgers:

- ILT 0x0000DC9C is `e9 cf0b1700`, a jump to 0x0017E870; ILT 0x00006F41 is
  `e9 aa621700`, a jump to 0x0017D1F0.
- `symbols.csv` pins `??1AIAttackAreaState@@UAE@XZ` at 0x0000DC9C and
  `??1AIAttackSquadState@@UAE@XZ` at 0x00006F41 (both `ilt-verified=T1-access`).
- `python3 tools/ilt_oracle.py check` at the bodies:
  - `??1AIAttackAreaState@@UAE@XZ` at 0x17E870: `CONFIRMED  p_false=2.61e-04  (exact)`;
    `??1AIAttackAreaState@@MAE@XZ` (Zero Hour's protected spelling): `CONTRADICTED`.
  - `??1AIAttackSquadState@@UAE@XZ` at 0x17D1F0: `CONFIRMED  p_false=1.63e-03  (exact)`;
    `??1AIAttackSquadState@@MAE@XZ`: `CONTRADICTED`.
  - `ilt_oracle.py repair` proposes both renames (method `class-GED-dtor`,
    "dtor of 0x001802F0" / "dtor of 0x0017FF20").
- The scalar deleting destructors 0x001802F0 and 0x0017FF20
  (`568bf1e8....f644240801740956e8....83c4048bc65ec20400`) call ILT 0x0000DC9C
  and 0x00006F41 respectively, then free `this` when bit 0 of the flag is set.
- The dedicated vtables 0x00C98398 (`??_7AIAttackAreaState@@6B@`, installed by
  the matched constructor 0x001718A0) and 0x00C97E30
  (`??_7AIAttackSquadState@@6B@`, constructor 0x00171330) hold VA 0x0040E647
  and VA 0x0040F0BF in slot 0: the ILT entries pinned
  `??_GAIAttackAreaState@@UAEPAXI@Z` and `??_GAIAttackSquadState@@UAEPAXI@Z`.
- Each body stores its own class's vtable (DIR32 VA 0x01098398 at 0x0017E870,
  VA 0x01097E30 at 0x0017D1F0) at `[this]` before anything else, the shape of a
  destructor of exactly that class.

## Body

0x0017E870, 106 bytes:
`6aff68785e000164a100000000506489250000000051568bf189742404c706988309018b4e2485c9c74424100000000074198b01ff503c8b4e2485c974068b116a01ff12c74624000000008bcec7442410ffffffffe85b7ee9ff8b4c24085e64890d0000000083c410c3`

An EH frame for the State base, the vptr store, then: if the pointer at +0x24
is set, call its vtable slot 15 (0x3C), delete it through its scalar deleting
destructor (slot 0, flag 1) and clear it; finally `State::~State` (0x000A1B30).
0x0017D1F0 has the same instruction stream with its own vtable address.

Carried from the Zero Hour source (structural lead, not BFME proof):
`AIStates.cpp` defines both destructors as `if (m_attackMachine) {
m_attackMachine->halt(); m_attackMachine->deleteInstance(); }` (and
`m_attackSquadMachine` for the squad state), with the sub-machine pointer as
the first member after State. The BFME views keep the address-derived
`Callee00171DB0` spelling that Q4OwnedPtrDtors.cpp already used for the
pointee, with fourteen spacer slots before the slot-15 call; neither `halt`
nor the member names are claimed here.

## Why the bodies move

Renaming the classes inside Q4OwnedPtrDtors.cpp would have added a second
private view of each class (on its novtable `OwnedPtrBase000A1B30` stand-in
base) that also emits the class's table and deleting destructor. The
constructor units already model both classes on State and emit
`??_7AIAttackAreaState@@6B@` / `??_7AIAttackSquadState@@6B@` and their
`??_G` (census verdict: retail), plus, until now, an implicit `??1` that
tail-jumps to `??1State@@UAE@XZ`, which the 2026-12-09 census judged not
retail's body (queue rows 455 and 456, 53 B each). Declaring the destructor
there and defining it with the retail body removes that copy and gives the
link the retail one; `python3 tools/probe.py` reports both as EXACT (modulo
relocation slots, 6 relocations) against 0x0017E870 and 0x0017D1F0.
