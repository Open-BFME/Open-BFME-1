# ConnectionManager's three file maps use the default comparator

ConnectionManager holds a command map at +0x12118, a recipient mask map at
+0x12124 and eight progress maps at +0x12130. Zero Hour's ConnectionManager.h:46-48
declares them as `std::map<UnsignedShort, AsciiString>`,
`std::map<UnsignedShort, UnsignedByte>` and `std::map<UnsignedShort, Int>`. The
tree tagged each with an invented comparator, `FileIDLess<address>`, to keep the
instantiations apart.

BFME 1 retail facts:

- `??0ConnectionManager` 0x00669630 passes thunks 0x00443649 -> 0x00668000 and
  0x0043C961 -> 0x00667F20 with count 8 to the vector constructor iterator.
- `??1ConnectionManager` 0x00668D90 and `init` 0x00669050 call the tree
  destructor and `_M_erase` of each map.
- With the default comparator both units emit every body below at retail's size,
  and `python3 tools/ilt_oracle.py check` CONFIRMS every name exactly:

| Body | Size | Name | p_false |
| --- | --- | --- | --- |
| 0x00668000 | 54 | `map<unsigned short,int>` constructor | 2.61e-04 |
| 0x00667F20 | 5 | `map<unsigned short,int>` destructor | 7.83e-04 |
| 0x00667900 | 124 | its `_Rb_tree` destructor | 4.57e-04 |
| 0x00665170 | 53 | its `_Rb_tree::_M_erase` | 3.26e-04 |
| 0x00667820 | 124 | `unsigned char` map, `_Rb_tree` destructor | 2.61e-04 |
| 0x00665120 | 53 | `unsigned char` map, `_M_erase` | 1.24e-03 |
| 0x00668990 | 124 | `AsciiString` map, `_Rb_tree` destructor | 9.13e-04 |
| 0x00667B50 | 61 | `AsciiString` map, `_M_erase` | 1.30e-03 |
| 0x00664D80 | 8 | `pair<const unsigned short, AsciiString>` destructor | 3.91e-04 |

The names were not searched for: they are the ones the compiler emits for Zero
Hour's declarations. 0x00667F20 is a 5-byte tail jump to the tree destructor and
was filed as a generated thunk; it is the map destructor's own body.

The `pair` destructor is called by the `AsciiString` map's `_M_erase` through thunk
0x0040ABFF. The tree had it as the address-named `?invoke@Rva00664D80@@QAEXXZ`.

Five of these bodies (0x00665120, 0x00665170, 0x00667820, 0x00667B50, 0x00668990)
keep their generated rows for now: symbols.csv pins their corrected names. A row
can replace each one once master no longer carries the `FileIDLess` pins, which
pin_consistency.py counts as standing identities until then. The two units
already emit all five at retail's bytes.
