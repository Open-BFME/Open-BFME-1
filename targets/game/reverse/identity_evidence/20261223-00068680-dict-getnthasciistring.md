# 0x00068680: Dict::getNthAsciiString

`?getNthAsciiString@Dict@@QBE?AVAsciiString@@H@Z`, reached through the call
thunk at 0x00024F23.

- `DataChunkOutput::writeDict` (0x001043B0) switches on the type of each pair.
  Case 3, `DICT_ASCIISTRING`, calls 0x00024F23 on the Dict with the pair index
  and a hidden return slot, passes the result to `writeAsciiString`
  (0x0001EBBE) and releases it. The four other cases call the matched
  `getNthBool`, `getNthInt`, `getNthReal` and `getNthUnicodeString`.
- The body at 0x00068680 is 78 bytes, the size of `getNthUnicodeString` at
  0x000686F0, which follows it, as in the reference Dict.cpp.
- `tools/ilt_oracle.py check` confirms the name at 0x00068680 (exact slot).
