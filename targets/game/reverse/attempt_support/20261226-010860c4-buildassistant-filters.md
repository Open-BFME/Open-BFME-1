# 0x010860C4 and 0x010860A0: build-assistant filters, not DecalMeshClass

Status: bodies recovered, landing blocked by `dir32_record.py retire`.

## Measured in BFME 1

- `ilt_oracle.py`: `??0DecalMeshClass` at 0x000FC2E0 is CONTRADICTED (p 4.6e-4) and
  `??_GDecalMeshClass` at 0x000FC6F0 is CONTRADICTED (p 2.2e-3).
- Table 0x010860C4 has three slots: 0x000FCA80 (deleting destructor), 0x000FE640
  (allow; rowed as `PathProximity000FE640::apply`) and 0x000C3BA0 (getPlayerMask).
  The constructor 0x000FC2E0 stores it.
- Table 0x010860A0, already recorded as `??_7PartitionFilterWouldCollide@@6B@`, has
  0x000FC6F0 in slot 0. The thunk table CONFIRMS `??_GPartitionFilterWouldCollide@@UAEPAXI@Z`
  there (p 2.2e-3) and `??1PartitionFilterWouldCollide@@UAE@XZ` at 0x000FBD00 (p 4.6e-4).
- No Zero Hour or BFME 2 `PartitionFilter*` name (89 tried) fits 0x000FC2E0, 0x000FCA80
  or 0x000FE640, so the position/radius filter's name stays unknown.

## Candidate

[20261226-010860c4-buildassistant-filters.cpp.txt](20261226-010860c4-buildassistant-filters.cpp.txt)
compiled with `/DNDEBUG /MD /EHsc`; `probe.py` reports EXACT modulo relocation slots for
0x000FC2E0 (32 B), 0x000FC310 (7 B), 0x000FCA80 (30 B), 0x000FBD00 (7 B) and
0x000FC6F0 (30 B).

## What stops it

The baseline line needs `??_7DecalMeshClass@@6B@` retired from `dir32_addresses.csv`.
`retire_problem` refuses twice: a placeholder may not replace a descriptive name, and
`DecalMeshClass` is still spelled by the real WW3D2 class. Neither rule considers that the
thunk table contradicts the recorded name. It needs a ruling by the tool's owner. Naming the class
after the table (`Rva00C860C4Filter`) satisfies the encoded-address rule that stopped
`Rva000FC2E0Filter`.
