# 0x00197400 and 0x00191910 do not belong to ChinookCombatDropState::RopeInfo

| address | was | now |
|---|---|---|
| 0x00197400 | row `??$_Destroy@PAURopeInfo@ChinookCombatDropState@@@_STL@@YAXPAURopeInfo@ChinookCombatDropState@@0@Z` | row `??$_Destroy@PAURva00191910Element@@@_STL@@YAXPAURva00191910Element@@0@Z` |
| 0x0003D041, thunk to 0x00191910 | pin `??1RopeInfo@ChinookCombatDropState@@QAE@XZ` | pin `??1Rva00191910Element@@QAE@XZ` |

BFME 1 target evidence:
- 0x00191910 is `add ecx, 0x0C` and a jump through ILT 0x00014475 to 0x000681C0, the
  matched `Dict::releaseData`. That is the implicit destructor of a class whose only
  destructible member is a `Dict` at +0x0C.
- 0x00197400 steps by 16 bytes, so the `Dict` is the last member.
- `tools/ilt_oracle.py check` returns CONTRADICTED for both RopeInfo names.
- Zero Hour's RopeInfo has no `Dict`; it ends in a `std::list<ObjectID>`.

The element's real class is not established.

pin-identity-override: ??1Rva00191910Element@@QAE@XZ 0x0003D041 caller=0x00197400 the matched range loop calls the element destructor through this ILT thunk
