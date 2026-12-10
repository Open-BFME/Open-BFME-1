# AITunnelNetworkGuardState destructor at 0017E2F0

All addresses are RVAs unless labelled VA. Retail image:
`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`. Same family and
recipe as `0017e870-aiattack-state-destructors.md`.

| RVA | size | old row (Q4OwnedPtrDtors.cpp) | identity | new home |
|---|---|---|---|---|
| 0x0017E2F0 | 106 | `??1Rva0017E2F0@@UAE@XZ` | `??1AITunnelNetworkGuardState@@UAE@XZ` | `game/GameEngine/Source/GameLogic/AI/AITunnelNetworkGuardStateCtorThunk.cpp` |

## Identity

Facts from the BFME 1 image and ledgers:

- ILT 0x00002D97 is `e9 54b51700`, a jump to 0x0017E2F0; `symbols.csv` pins
  `??1AITunnelNetworkGuardState@@UAE@XZ` there.
- `python3 tools/ilt_oracle.py check '??1AITunnelNetworkGuardState@@UAE@XZ' 0x17E2F0`:
  `CONFIRMED  p_false=7.83e-04  (exact)`; Zero Hour's protected spelling
  `??1AITunnelNetworkGuardState@@MAE@XZ`: `CONTRADICTED`. `ilt_oracle.py repair`
  proposes the rename (method `class-GED-dtor`, "dtor of 0x00180290").
- The scalar deleting destructor 0x00180290
  (`568bf1e8ff2ae8fff644240801740956e8....83c4048bc65ec20400`) calls ILT
  0x00002D97, then frees `this` when bit 0 of the flag is set.
- The dedicated vtable 0x00C982B8 (`??_7AITunnelNetworkGuardState@@6B@`, stored
  by the matched constructor 0x001717B0) holds VA 0x004416F5 in slot 0: ILT
  0x000416F5, pinned `??_GAITunnelNetworkGuardState@@UAEPAXI@Z`, which jumps to
  0x00180290.
- The body stores VA 0x010982B8, that vtable, at `[this]` first.

## Body

0x0017E2F0, 106 bytes:
`6aff68385e000164a100000000506489250000000051568bf189742404c706b88209018b4e2485c9c74424100000000074198b01ff503c8b4e2485c974068b116a01ff12c74624000000008bcec7442410ffffffffe8db83e9ff8b4c24085e64890d0000000083c410c3`

The same instruction stream as 0x0017E870: an EH frame for the State base,
the vptr store, the +0x24 sub-machine's slot-15 call, delete and clear, then
`State::~State` (0x000A1B30).

Carried from the Zero Hour source (structural lead, not BFME proof):
`AIStates.cpp` defines `AITunnelNetworkGuardState::~AITunnelNetworkGuardState()`
as `if (m_guardMachine) { m_guardMachine->halt(); m_guardMachine->deleteInstance(); }`,
and the constructor unit's view already names the +0x24 member
`m_guardMachine`. The pointee keeps the address-derived `Callee00171DB0` view;
`halt` is not claimed.

## Why the body moves

AITunnelNetworkGuardStateCtorThunk.cpp left the destructor implicit, so it
emitted a `??1AITunnelNetworkGuardState@@UAE@XZ` that only tail-jumps to
`??1State@@UAE@XZ`; the 2026-12-09 census judged that copy `wrong` (the
same digest, b6602c8291a8, as the two AIAttack state copies replaced in
`0017e870-aiattack-state-destructors.md`). The unit already emits the
class's table and `??_G`; declaring the destructor there and defining it
with the retail body replaces the wrong copy. `python3 tools/probe.py` reports it EXACT (modulo relocation
slots, 6 relocations) against 0x0017E2F0.
