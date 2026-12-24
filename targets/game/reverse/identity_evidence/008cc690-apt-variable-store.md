# 0x008CC690: types of the Apt variable store

The banked draft used its own labels for types that matched rows already name.

- The body calls 0x008C6320 with the input name and its own string local. The matched
  row there is `?rva008C6320@@YA_NPAVBfmeNode1220@@0PBVBfmeStrVKI@@PAPAV1@PAV2@@Z`
  (`game/Libraries/Source/EA/Apt/Rva008C6320.cpp`), so both strings are `BfmeStrVKI`.
  The draft's `String008CC690` was a private copy of it, `StringBlock008CC690` a copy
  of its data block `BfmeStringData3AF0`.
- The string release loads VA 0x01337A30 and calls the second slot. The same object is
  `g_rva01337A30AllocPair`, a `BfmeStringPool3AF0 *`, in the lookup twin 0x008CC940
  (`AptGetVariable008CC940.cpp`). The draft's `Pool008CC690` was a private copy.
- The helper at 0x008C6460 is the matched row
  `?rva008C6460@@YAXPAURva008C6460Object@@PAUBfmeString008AD350@@H@Z`
  (`Rva008C6460MemberOrEvent.cpp`). Its first two parameters are therefore spelled
  `Rva008C6460Object` and `BfmeString008AD350`, not with the draft's own types.
