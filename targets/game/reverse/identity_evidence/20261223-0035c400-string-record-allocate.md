# 0x0035C400 and 0x0035C620: allocating a string record

Rows: `?rva0035C400@Rva00359330StringRecordTable@@QAEHPAVAsciiString@@@Z` and
`?rva0035C620@Rva00359530StringRecordTable@@QAEHPAVAsciiString@@@Z`, 428 bytes
each, in place of the byte dumps.

- The classes are the ones Rva00359330StringRecordRelease.cpp already uses: the
  bodies call their findNameIndex (0x00359330 and 0x00359530) on the same object
  and touch the same fields, with a record of 20 bytes and the name at +8.
- `tools/ilt_oracle.py check` contradicts a descriptive member name, so the
  members keep their addresses.
- `_STL::_Construct` forwards to the opaque Open2Construct355050 and
  Open2Construct3550F0, as RvaVectorPushBack.cpp does for the same two types.
