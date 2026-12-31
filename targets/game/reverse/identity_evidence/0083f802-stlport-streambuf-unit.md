# STLport 4.6 src/streambuf.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/streambuf.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0083F802 .. 0x00840730 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x0083FCA0 | 18 | `?dup_0083fca0@@YAXXZ` | `??0?$fpos@H@_STL@@QAE@J@Z` |
| 0x0083FCF0 | 13 | `?advance@Rva0083FCF0@@QAEXH@Z` | `?gbump@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@IAEXH@Z` |
| 0x0083FD50 | 13 | `?advance@Rva0083FD50@@QAEXH@Z` | `?_M_gbump@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEXH@Z` |
| 0x0083FD60 | 24 | `?rva0083FD60@Rva0083FD60Streambuf@@QAEXPAD00@Z` | `?_M_setg@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEXPAG00@Z` |
| 0x0083FDE0 | 5 | `?invoke@Rva0083FDE0@@QAEHXZ` | `?pubsetbuf@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEPAV12@PAGH@Z` |
| 0x0083FE40 | 5 | `?invoke@Rva0083FE40@@QAEHXZ` | `?sputn@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEHPBGH@Z` |
| 0x0083FE50 | 5 | `?invoke@Rva0083FE50@@QAEHXZ` | `?_M_sputnc@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEHGH@Z` |
| 0x0083FE80 | 5 | `?invoke@Rva0083FE80@@QAEHXZ` | `?sgetn@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEHPAGH@Z` |
| 0x0083FF10 | 20 | `?Rva0083FF10Invalid@@YG?AURva0083FF10Pair@@HHH@Z` | `?seekoff@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@MAE?AV?$fpos@H@2@JHH@Z` |
| 0x0083FF30 | 20 | `?Rva0083FF30Invalid@@YG?AURva0083FF30Pair@@HHH@Z` | `?seekpos@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@MAE?AV?$fpos@H@2@V32@H@Z` |
| 0x0083FFD0 | 50 | `?wideFill@@YAPAGPAGIG@Z` | `?assign@?$__char_traits_base@GG@_STL@@SAPAGPAGIG@Z` |
| 0x008403A0 | 20 | `?advance@Rva008403A0Owner@@QAEIXZ` | `?stossc@?$basic_streambuf@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/streambuf.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
