# 0x00667320 ConnectionManager::processPlayerLeave

Target: RVA 0x00667320..0x0066752E, 526 bytes, name
`?processPlayerLeave@ConnectionManager@@QAE?AW4PlayerLeaveCode@@E@Z`.
Retired name: `?beginPlayerLeave@BFMEConnectionManager@@QAEXPAX@Z`, a
descriptive name given to the naked lift in `native_connection_timing.cpp`.

- `tools/ilt_oracle.py check` reports CONFIRMED (exact, p_false 3.91e-04) for
  the new name and CONTRADICTED for the retired one.
- `ea_evidence.csv` names the address `ConnectionManager::processPlayerLeave`
  (chain+direct, aligned).
- The body follows Zero Hour's `ConnectionManager::processPlayerLeave`: with the
  local slot it calls `Connection::clearCommandsExceptFrom` 0x00661C30 and
  `Connection::setQuitting` 0x00661CA0 on every connection; otherwise it quits
  the leaver's connection and sets its frame data's quit frame 0x00670850. It
  then calls `disconnectPlayer` 0x00666300 and returns that call's leave code.
- The argument is one byte: the entry reads it with
  `movzx edi, byte ptr [esp+0x28]`, and the function ends in RET 4.
- Open-BFME-2 `ConnectionManager_processPlayerLeave.cpp` (BFME 2 0x004D1D37) has
  the same argument and the same leave-frame broadcast.

The compiled C++ is byte-identical to retail over the full 526 bytes.
