# STLport 4.6 src/ctype.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/ctype.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0084032E .. 0x00840AD9 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x008406A0 | 6 | `?classic_table@?$ctype@D@_STL@@KAPBIXZ` | `?classic_table@?$ctype@D@_STL@@KAPBW4mask@ctype_base@2@XZ` |
| 0x008406B0 | 18 | `?dup_008406b0@@YAXXZ` | `??0_Ctype_is_mask@_STL@@QAE@W4mask@ctype_base@1@PBW4231@@Z` |
| 0x008406D0 | 22 | `?matches@Rva008406D0MaskTable@@QBE_NE@Z` | `??R_Ctype_is_mask@_STL@@QBE_ND@Z` |
| 0x008406F0 | 18 | `?dup_008406f0@@YAXXZ` | `??0_Ctype_not_mask@_STL@@QAE@W4mask@ctype_base@1@PBW4231@@Z` |
| 0x00840710 | 21 | `?doesNotMatch@Rva008406D0MaskTable@@QBE_NE@Z` | `??R_Ctype_not_mask@_STL@@QBE_ND@Z` |
| 0x00840730 | 76 | `??0?$ctype@D@_STL@@QAE@PBI_NI@Z` | `??0?$ctype@D@_STL@@QAE@PBW4mask@ctype_base@1@_NI@Z` |
| 0x00840830 | 7 | `?widen@Rva00840830Facet@@QBEDD@Z` | `?do_widen@?$ctype@D@_STL@@MBEDD@Z` |
| 0x00840840 | 39 | `?widenRange@T2NarrowCtype@@QBEPBDPBD0PAD@Z` | `?do_widen@?$ctype@D@_STL@@MBEPBDPBD0PAD@Z` |
| 0x00840870 | 7 | `?narrow@Rva00840830Facet@@QBEDDD@Z` | `?do_narrow@?$ctype@D@_STL@@MBEDDD@Z` |
| 0x00840880 | 39 | `?narrowRange@T2NarrowCtype@@QBEPBDPBD0DPAD@Z` | `?do_narrow@?$ctype@D@_STL@@MBEPBDPBD0DPAD@Z` |
| 0x008408B0 | 18 | `?dup_008408b0@@YAXXZ` | `??0_Ctype_w_is_mask@_STL@@QAE@W4mask@ctype_base@1@PBW4231@@Z` |
| 0x008408D0 | 37 | `??RRva008408D0Predicate@@QBE_NG@Z` | `??R_Ctype_w_is_mask@_STL@@QBE_NG@Z` |
| 0x00840910 | 40 | `?Gen_00840910@@YGHHG@Z` | `?do_is@?$ctype@G@_STL@@MBE_NW4mask@ctype_base@2@G@Z` |
| 0x00840940 | 57 | `?isRange@T2WideCtype@@QBEPBGPBG0PAI@Z` | `?do_is@?$ctype@G@_STL@@MBEPBGPBG0PAW4mask@ctype_base@2@@Z` |
| 0x00840A40 | 9 | `?widen@T2WideCtype@@QBEGD@Z` | `?do_widen@?$ctype@G@_STL@@MBEGD@Z` |
| 0x00840A50 | 36 | `?widenRange@T2WideCtype@@QBEPBDPBD0PAG@Z` | `?do_widen@?$ctype@G@_STL@@MBEPBDPBD0PAG@Z` |
| 0x00840A80 | 23 | `?narrow@T2WideCtype@@QBEHGD@Z` | `?do_narrow@?$ctype@G@_STL@@MBEDGD@Z` |
| 0x00840AA0 | 57 | `?narrowRange@T2WideCtype@@QBEPBGPBG0DPAD@Z` | `?do_narrow@?$ctype@G@_STL@@MBEPBGPBG0DPAD@Z` |
| 0x00840B00 | 128 | `??$__find_if@PBDU_Ctype_c_is_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_c_is_mask@0@ABUrandom_access_iterator_tag@0@@Z` | `??$__find_if@PBDU_Ctype_is_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_is_mask@0@ABUrandom_access_iterator_tag@0@@Z` |
| 0x00840B80 | 128 | `??$__find_if@PBDV?$unary_negate@U_Ctype_c_is_mask@_STL@@@_STL@@@_STL@@YAPBDPBD0V?$unary_negate@U_Ctype_c_is_mask@_STL@@@0@ABUrandom_access_iterator_tag@0@@Z` | `??$__find_if@PBDU_Ctype_not_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_not_mask@0@ABUrandom_access_iterator_tag@0@@Z` |
| 0x00840CE0 | 57 | `?notMasked@Rva00840CE0Predicate@@QBE_NPBG@Z` | `??R?$unary_negate@U_Ctype_w_is_mask@_STL@@@_STL@@QBE_NABG@Z` |
| 0x00840D40 | 35 | `??$find_if@PBDU_Ctype_c_is_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_c_is_mask@0@@Z` | `??$find_if@PBDU_Ctype_is_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_is_mask@0@@Z` |
| 0x00840D70 | 35 | `?Rva00840D70@@YAPBDPBD0V?$unary_negate@U_Ctype_c_is_mask@_STL@@@_STL@@@Z` | `??$find_if@PBDU_Ctype_not_mask@_STL@@@_STL@@YAPBDPBD0U_Ctype_not_mask@0@@Z` |
| 0x00840DA0 | 35 | `?Rva00840DA0@@YAPBGPBG0U_Ctype_w_is_mask@_STL@@@Z` | `??$find_if@PBGU_Ctype_w_is_mask@_STL@@@_STL@@YAPBGPBG0U_Ctype_w_is_mask@0@@Z` |
| 0x00840DD0 | 19 | `?Rva00840DD0Copy@@YAPAURva00840DD0Pair@@PAU1@PBU1@@Z` | `??$not1@U_Ctype_w_is_mask@_STL@@@_STL@@YA?AV?$unary_negate@U_Ctype_w_is_mask@_STL@@@0@ABU_Ctype_w_is_mask@0@@Z` |
| 0x00840F60 | 35 | `?Rva00840F60@@YAPBGPBG0V?$unary_negate@U_Ctype_w_is_mask@_STL@@@_STL@@@Z` | `??$find_if@PBGV?$unary_negate@U_Ctype_w_is_mask@_STL@@@_STL@@@_STL@@YAPBGPBG0V?$unary_negate@U_Ctype_w_is_mask@_STL@@@0@@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/ctype.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
