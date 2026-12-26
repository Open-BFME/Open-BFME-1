# 0x000FC6F0 and 0x000FBD00 are PartitionFilterWouldCollide's destructors

| RVA | was | now |
|---|---|---|
| 0x000FC6F0 | `??_GDecalMeshClass@@UAEPAXI@Z` | `??_GPartitionFilterWouldCollide@@UAEPAXI@Z` |
| 0x00021D14, thunk to 0x000FBD00 | pin `??1DecalMeshClass@@UAE@XZ` | pin `??1PartitionFilterWouldCollide@@UAE@XZ` |

BFME 1 target evidence:
- 0x000FC6F0 is slot 0 (through ILT 0x00005272) of the table at 0x010860A0, which
  `dir32_addresses.csv` already records as `??_7PartitionFilterWouldCollide@@6B@`. No
  slot of 0x010860C4, the table the old row cited, reaches it: that table's slot 0 is
  0x000FCA80 through ILT 0x0001762A.
- 0x000FC6F0 calls 0x000FBD00 through ILT 0x00021D14. That body stores 0x01083B5C,
  the table of `PartitionFilter`, which is this class's base. A WW3D mesh class has
  no such base.
- `tools/ilt_oracle.py check` returns CONFIRMED (exact) for both new names and
  CONTRADICTED for `??1DecalMeshClass` at 0x000FBD00.
- Nine units that build this filter on the stack already emit both bodies with
  retail's bytes.

Still open: `??0DecalMeshClass` at 0x000FC2E0 is contradicted by the thunk table too.
It installs 0x010860C4, a different and still unnamed partition filter.

The 7-byte row at 0x000FBD00 is still the generated `?m@Gen_000fbd00@@QAEXXZ`. Pin
consistency judges a commit against the names standing before it, and only a caller
of the address itself can override that. Retail reaches this body through the thunk,
so the row can be renamed once the old pin is gone from the base.

pin-identity-override: ??1PartitionFilterWouldCollide@@UAE@XZ 0x00021D14 caller=0x000FC6F0 the deleting destructor calls its complete destructor through this ILT thunk
