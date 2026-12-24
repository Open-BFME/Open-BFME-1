# 0x003DFF70: extent and name

- The dump row ended at 808 bytes, inside the epilogue. Retail reads
  `pop edi; pop esi; pop ebp; mov al, 1; pop ebx; add esp, 0x14; ret 0x1c` at
  0x003E0294, so the last byte is 0x003E029F and the body is 816 bytes.
- `ret 0x1c` fits the seven stack words of the only caller,
  `Pathfinder::rva003f1690`, which reaches the body through ILT 0x000073B5.
- No retail string or vtable names the method, so the name keeps the address.
  Behaviour follows Zero Hour's `Pathfinder::checkDestination`.
