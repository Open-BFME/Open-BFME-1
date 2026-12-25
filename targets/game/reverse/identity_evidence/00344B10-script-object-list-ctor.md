# ScriptEngine's list of named objects: constructor bodies 0x00344B10 and 0x00343C70

ScriptEngine builds an array of `list<pair<AsciiString, ObjectID>>`. The tree had
the closure that default-constructs one element as
`?invoke@Rva00344B10ByteOutForwarder@@QAEXXZ`, and the list constructor it calls
as a generated placeholder (`tg_00343c70`).

BFME 1 retail facts:

- `??0ScriptEngine` 0x00347E60 passes address 0x004488EC to the vector
  constructor iterator. That is RVA 0x000488EC, a thunk to 0x00344B10. An earlier
  attempt was refused because it pinned the virtual address as if it were an RVA.
- 0x00344B10 (13 bytes) passes the address of a one-byte local to thunk
  0x00037E0C -> 0x00343C70. That local is the empty default allocator.
- 0x00343C70 (32 bytes) allocates one 0x10-byte node and links it to itself.
  ScriptEngineRva00347E60.cpp emits both bodies from the list type; the matched
  list destructor 0x00343CA0 in the same unit has the same type.
- `python3 tools/ilt_oracle.py check` CONFIRMS both names exactly:
  `??_F?$list<pair<AsciiString, ObjectID>>` at 0x00344B10 (p_false 1.96e-03) and
  its `??0(const allocator&)` at 0x00343C70 (p_false 8.48e-04).

The same constructor stores ScriptEngine's Snapshot table 0x010E7A18. Its four
slots are now declared under names the thunk table CONFIRMS exactly: the `W7`
deleting-destructor adjustor (3.91e-04), `LoadPostProcess` (5.87e-04),
`GetSnapshotName` (1.83e-03) and the already matched `DoXfer` (5.22e-04). Slot 2's
body 0x00348410 returns the literal "ScriptEngine"; its row replaces the
address-named getter `?name@Rva00348410Named@@QBEPBDXZ`.
