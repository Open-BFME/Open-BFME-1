# 0x00666300 ConnectionManager::disconnectPlayer

Target: RVA 0x00666300..0x00666542, 578 bytes, name
`?disconnectPlayer@ConnectionManager@@QAE?AW4PlayerLeaveCode@@H@Z`.
Retired name: `?buildPlayerStatusText@BFMEConnectionManager@@QAEXPAX@Z`, a
descriptive name given to the naked lift in `native_connection_timing.cpp`.

- `ilt_oracle.Oracle().check()` reports CONFIRMED (exact, p_false 3.91e-04) for
  the new name and CONTRADICTED for the retired one. The command line form tests
  the address less the image base here, because that is also a thunk target.
- `ea_evidence.csv` names the address `ConnectionManager::disconnectPlayer`
  (chain+direct, aligned).
- The matched caller `ConnectionManager::disconnectLocalPlayer` 0x006665E0 and
  `processPlayerLeave` 0x00667320 reach it through ILT 0x00028D5D.
- The body follows Zero Hour's `ConnectionManager::disconnectPlayer`: the
  `Network:PlayerLeftGame` message, the deleted frame data and connection, the
  packet router succession and the returned leave code. It builds no status text.
- The sole argument is the slot, and every return is RET 4.

The compiled C++ is byte-identical to retail over the full 578 bytes.
