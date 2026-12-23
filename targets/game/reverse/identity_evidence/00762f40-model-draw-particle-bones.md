# 0x00762F40: not named updateBonesForClientParticleSystems

The row at 0x00762F40 (590 bytes, `ret 4`) was called
`?updateBonesForClientParticleSystems@W3DModelDraw@@UAE_NXZ`. It is now
`?rva00762F40@W3DModelDraw@@UAE_N_N@Z`.

- The old decoration takes no argument. The body reads one byte argument at
  `[esp+0xA4]` and returns with `ret 4`, so the recorded signature is wrong.
- The body is reached through ILT slot 0x0003D974. The incremental link table is
  ordered by symbol name, and `python3 tools/ilt_oracle.py check` reports the
  Zero Hour name as CONTRADICTED for that slot, both without an argument
  (`UAE_NXZ`) and with the Bool argument (`UAE_N_N@Z`). The old name was already
  listed in `ilt_contradicted_baseline.txt`.
- The body does the same job as the Zero Hour method: it moves every tracked
  particle system to its bone. That supports the owner, W3DModelDraw, but not the
  method name, so the method keeps an address-derived name.
