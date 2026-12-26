# 0x0060AA10 name getter gets its own symbol

Established from the BFME 1 target and ledger:

- The 32 bytes at 0x0060AA10 are one of nine masked-identical name getters that
  `Rva003A4390NameGetter.cpp` claimed through the single object symbol
  `?getName@Rva003A4390Owner@@QAE?AVAsciiString@@XZ`.
- That symbol is pinned at ILT 0x0004958A, which routes to 0x003A4390, so no
  caller of 0x0060AA10 could bind to it (`?dup_0060aa10@@YAXXZ` had no
  definition in the link).
- `BfmeConv2126.cpp` and `BfmeSinkAMDrop.cpp` call 0x0060AA10 directly.

Inference: nothing proves the owning class, so the new name keeps the address.
