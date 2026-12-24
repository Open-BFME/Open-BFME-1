# 0x005B4380: living world view input translator

- Body: 0x005B4380 to 0x005B4B45, 1,989 bytes. Code ends with `ret 4` at
  0x005B4A70 and a one byte `nop`; two jump tables (0x005B4A74, 0x005B4A98) and
  two index tables (0x005B4A8C, 0x005B4ABC) follow, then int3 padding.
- Reached only through the thunk 0x0002F978.
- The argument is a `GameMessage`: the code reads its type at +0x10 and calls
  `GameMessage::getArgument` through the thunk 0x00045AE3.
- The switch covers the raw mouse messages (move 3, buttons 10 to 16), key down
  and key up (21, 22), and messages 19, 23, 27 and 1103.
- `bfmeAddMask` (0x005B4260, class `Gen_005B4260`) is called on the same object
  and works on the same mask at +0x04.
- Class and method names are not proven by retail, so both stay address-derived.
- 0x006140C0 is called with the manager global 0x012F706C in ecx. Its body does
  not read ecx, and it is already matched as a stdcall function, so the member
  name `Rva006140C0::method` is pinned at the thunk 0x0003A91D for this caller.
