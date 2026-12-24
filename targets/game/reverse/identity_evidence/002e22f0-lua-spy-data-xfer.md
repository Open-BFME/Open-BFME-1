# 0x002E22F0: the xfer slot of LuaSpyData

The bank draft `targets/game/reverse/attempts/0x002e22f0.cpp` called the body
`?xfer@LuaSpyData@@UAEXPAVXfer@@@Z`. The landed row is
`?rva002E22F0@LuaSpyData@@UAEXPAVXfer@@@Z`.

- The class: the body is slot 3 of the vtable at 0x010BA790, which the
  constructor 0x0027EE90 installs. Slot 2 of the same table returns the string
  "LuaSpyData".
- The member: slot 3 is where this family keeps its `xfer(Xfer *)`, and the body
  is a versioned transfer. But `python3 tools/ilt_oracle.py check
  '?xfer@LuaSpyData@@UAEXPAVXfer@@@Z' 0x002E22F0` answers CONTRADICTED
  (p_false 9.13e-04): the thunk is outside every window that name hashes to. So
  one part of the spelled name is wrong, and no export or string says which. The
  row keeps the address for the member and the witnessed class name.
- The element: the draft called the 12-byte vector element `LuaSpyRecord`. The
  thunk table contradicts that name in all three instantiations the body calls
  (`_Construct` at 0x0001AE06, `_M_insert_overflow` at 0x0001B8AB, `reserve` at
  0x000430F4), so the element is `Rva002E1520Record` until a source names it.
