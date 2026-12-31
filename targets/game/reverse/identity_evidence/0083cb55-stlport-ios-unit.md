# STLport 4.6 src/ios.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/ios.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0083CB55 .. 0x0083FB60 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x0083E860 | 5 | `?invoke@Rva0083E860@@QAEHXZ` | `?narrow@?$ctype@D@_STL@@QBEDDD@Z` |
| 0x0083E870 | 5 | `?invoke@Rva0083E870@@QAEHXZ` | `?widen@?$ctype@G@_STL@@QBEGD@Z` |
| 0x0083E880 | 5 | `?invoke@Rva0083E880@@QAEHXZ` | `?narrow@?$ctype@G@_STL@@QBEDGD@Z` |
| 0x0083E8C0 | 44 | `?bfmeTellIO@BfmeThingIO@@QAEXPAX@Z` | `?_M_invoke_callbacks@ios_base@_STL@@IAEXW4event@12@@Z` |
| 0x0083E910 | 4 | `?get@Rva0083E910@@QAEHXZ` | `?exceptions@?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@QBEHXZ` |
| 0x0083E920 | 4 | `?get@Rva0083E920DwordField@@QBEHXZ` | `?tie@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QBEPAV?$basic_ostream@GV?$char_traits@G@_STL@@@2@XZ` |
| 0x0083E930 | 13 | `?swap5C@Rva0083E910@@QAEHH@Z` | `?tie@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QAEPAV?$basic_ostream@GV?$char_traits@G@_STL@@@2@PAV32@@Z` |
| 0x0083E950 | 5 | `?get@Rva0083E950@@QBEGXZ` | `?fill@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QBEGXZ` |
| 0x0083E980 | 21 | `?dup_0083e980@@YAXXZ` | `?eq_int_type@?$__char_traits_base@GG@_STL@@SA_NABG0@Z` |
| 0x0083E9A0 | 5 | `?Rva0083E9A0AllOnes@@YAGXZ` | `?eof@?$__char_traits_base@GG@_STL@@SAGXZ` |
| 0x0083E9B0 | 8 | `?invoke@Rva0083E9B0@@QAEHXZ` | `?narrow@?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@QBEDDD@Z` |
| 0x0083E9C0 | 8 | `?invoke@Rva0083E9C0@@QAEHXZ` | `?narrow@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QBEDGD@Z` |
| 0x0083E9E0 | 15 | `?orInto8@Rva0083E9E0@@QAEXH@Z` | `?_M_handle_exception@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QAEXH@Z` |
| 0x0083EA50 | 16 | `?dup_0083ea50@@YAXXZ` | `??0?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@QAE@XZ` |
| 0x0083EAA0 | 36 | `dup_83eaa0` | `??$fill@PAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@U12@@_STL@@YAXPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@0ABU10@@Z` |
| 0x0083EBF0 | 50 | `?dup_0083ebf0@@YAXXZ` | `??$__copy@PBU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@PAU12@H@_STL@@YAPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x0083ED00 | 55 | `?rva0083ED00@Rva0083ED40Stream@@QAEXH@Z` | `?exceptions@?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@QAEXH@Z` |
| 0x0083ED40 | 48 | `?setState@Rva0083ED40Stream@@QAEXH@Z` | `?clear@?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@QAEXH@Z` |
| 0x0083ED70 | 53 | `?addState@Rva0083ED40Stream@@QAEXH@Z` | `?setstate@?$basic_ios@DV?$char_traits@D@_STL@@@_STL@@QAEXH@Z` |
| 0x0083EDB0 | 55 | `?rva0083EDB0@Rva0083ED40Stream@@QAEXH@Z` | `?exceptions@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QAEXH@Z` |
| 0x0083EE00 | 144 | `??$grow_array@J@_STL@@YAPAU?$GrowPair@J@0@PAU10@PAJII@Z` | `??$_Stl_expand_array@J@_STL@@YA?AU?$pair@PAJI@0@PAJIH@Z` |
| 0x0083EE90 | 144 | `??$grow_array@PAX@_STL@@YAPAU?$GrowPair@PAX@0@PAU10@PAPAXII@Z` | `??$_Stl_expand_array@PAX@_STL@@YA?AU?$pair@PAPAXI@0@PAPAXIH@Z` |
| 0x0083EF20 | 147 | `??$rva0083EF20@U?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@@_STL@@YA?AU?$pair@PAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@I@0@PAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@II@Z` | `??$_Stl_expand_array@U?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@@_STL@@YA?AU?$pair@PAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@I@0@PAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@IH@Z` |
| 0x0083EFC0 | 22 | `?dup_0083efc0@@YAXXZ` | `??$make_pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@YA?AU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@ABQ6AXW4event@ios_base@0@AAV30@H@ZABH@Z` |
| 0x0083EFE0 | 57 | `?rva0083EFE0@Rva0083ED40Stream@@QAEPAXPAX@Z` | `?rdbuf@?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@QAEPAV?$basic_streambuf@GV?$char_traits@G@_STL@@@2@PAV32@@Z` |
| 0x0083F050 | 52 | `?dup_0083f050@@YAXXZ` | `??$__copy_ptrs@PBU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@PAU12@@_STL@@YAPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@PBU10@0PAU10@ABU__false_type@0@@Z` |
| 0x0083F2B0 | 52 | `?dup_0083f2b0@@YAXXZ` | `??$__copy_aux@PBU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@PAU12@@_STL@@YAPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@PBU10@0PAU10@ABU__true_type@0@@Z` |
| 0x0083F2F0 | 55 | `?Rva0083F2F0Duplicate@@YAPAXPBXI@Z` | `??$_Stl_copy_array@J@_STL@@YAPAJPBJI@Z` |
| 0x0083F330 | 55 | `?Rva0083F330Duplicate@@YAPAXPBXI@Z` | `??$_Stl_copy_array@PAX@_STL@@YAPAPAXPBQAXI@Z` |
| 0x0083F370 | 52 | `?dup_0083f370@@YAXXZ` | `??$copy@PBU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@PAU12@@_STL@@YAPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@PBU10@0PAU10@@Z` |
| 0x0083F3B0 | 59 | `?Rva0083F3B0Duplicate@@YAPAXPBUU2Elem8@@H@Z` | `??$_Stl_copy_array@U?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@_STL@@@_STL@@YAPAU?$pair@P6AXW4event@ios_base@_STL@@AAV23@H@ZH@0@PBU10@I@Z` |
| 0x0083F840 | 30 | `??0Rva0083F840@@QAE@XZ` | `??0?$basic_ios@GV?$char_traits@G@_STL@@@_STL@@IAE@XZ` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/ios.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
