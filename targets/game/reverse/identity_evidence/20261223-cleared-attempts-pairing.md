# Cleared attempts that git pairs with another new file

`tools/name_regression.py` compares a deleted file with the new file git finds
most similar. Over a range that clears several attempts at once, two pairs are
not the same function, so the differing names are not renames:

- `attempts/0x0035c620.cpp` with `Rva00359330StringRecordAllocate.cpp`. The
  function is in that file, but the attempt's own `AsciiString` and `m_data` are
  now the shared ascii_string.h; `Gen_t_00356ed0_p4pod` and `m_value` are the
  element of the recorded `reserve`.
- `attempts/0x003ecc70.cpp` with `PathRva004005D0.cpp`. 0x003ECC70 landed in
  `PathfinderIterateCellsAlongLineRva003E3650.cpp`, where `Coord3D`,
  `iterateCellsAlongLine` and `worldToCell` keep their names.
