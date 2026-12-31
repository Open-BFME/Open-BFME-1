# STLport 4.6 src/iostream.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/iostream.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00840AD9 .. 0x008440D0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00840FE0 | 8 | `?dup_00840fe0@@YAXXZ` | `?_FILE_fd@_STL@@YAHPBU_iobuf@@@Z` |
| 0x00840FF0 | 5 | `?invoke@Rva00840FF0@@QAEHXZ` | `?encoding@?$codecvt@DDH@_STL@@QBEHXZ` |
| 0x00841000 | 5 | `?invoke@Rva00841000@@QAEHXZ` | `?always_noconv@?$codecvt@DDH@_STL@@QBE_NXZ` |
| 0x00841010 | 5 | `?invoke@Rva00841010@@QAEHXZ` | `?max_length@?$codecvt@DDH@_STL@@QBEHXZ` |
| 0x00841020 | 5 | `?invoke@Rva00841020@@QAEHXZ` | `?encoding@?$codecvt@GDH@_STL@@QBEHXZ` |
| 0x00841030 | 5 | `?invoke@Rva00841030@@QAEHXZ` | `?always_noconv@?$codecvt@GDH@_STL@@QBE_NXZ` |
| 0x00841040 | 5 | `?invoke@Rva00841040@@QAEHXZ` | `?max_length@?$codecvt@GDH@_STL@@QBEHXZ` |
| 0x00841160 | 19 | `?rva00841160Dispatch@@YAXPAVRva00841160Owner@@@Z` | `??$_Destroy@V?$basic_istream@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YAXPAV?$basic_istream@DV?$char_traits@D@_STL@@@0@@Z` |
| 0x00841180 | 19 | `?rva00841180Dispatch@@YAXPAVRva00841180Owner@@@Z` | `??$_Destroy@V?$basic_ostream@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YAXPAV?$basic_ostream@DV?$char_traits@D@_STL@@@0@@Z` |
| 0x008411A0 | 19 | `?rva008411A0Dispatch@@YAXPAVRva008411A0Owner@@@Z` | `??$_Destroy@V?$basic_istream@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YAXPAV?$basic_istream@GV?$char_traits@G@_STL@@@0@@Z` |
| 0x008411C0 | 19 | `?rva008411C0Dispatch@@YAXPAVRva008411C0Owner@@@Z` | `??$_Destroy@V?$basic_ostream@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YAXPAV?$basic_ostream@GV?$char_traits@G@_STL@@@0@@Z` |
| 0x00841540 | 10 | `?run@Rva00841540Owner@@QAEHXZ` | `?underflow@?$basic_filebuf@DV?$char_traits@D@_STL@@@_STL@@MAEHXZ` |
| 0x00841640 | 29 | `?tell@Rva00841640Stream@@QAEHXZ` | `?sync@?$basic_filebuf@DV?$char_traits@D@_STL@@@_STL@@MAEHXZ` |
| 0x00841E10 | 29 | `?set@Rva00841E10Owner@@QAEXH@Z` | `?imbue@?$basic_filebuf@DV?$char_traits@D@_STL@@@_STL@@MAEXABVlocale@2@@Z` |
| 0x00841F10 | 94 | `?showmanyc@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@MAEJXZ` | `?showmanyc@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@MAEHXZ` |
| 0x00842650 | 23 | `?adopt@Rva00842650@@QAEXXZ` | `?_M_exit_putback_mode@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@AAEXXZ` |
| 0x008427B0 | 29 | `?set@Rva008427B0Owner@@QAEXH@Z` | `?imbue@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@MAEXABVlocale@2@@Z` |
| 0x00843610 | 15 | `?bfmeGoBBD@@YAXXZ` | `??1Init@ios_base@_STL@@QAE@XZ` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/iostream.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
