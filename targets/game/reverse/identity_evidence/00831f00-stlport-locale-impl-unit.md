# STLport 4.6 src/locale_impl.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/locale_impl.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00831F00 .. 0x0083E8C0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00831F00 | 11 | `?dup_00831f00@@YAXXZ` | `??0_Refcount_Base@_STL@@QAE@J@Z` |
| 0x00831F10 | 9 | `?dup_00831f10@@YAXXZ` | `??1_STLP_auto_lock@_STL@@QAE@XZ` |
| 0x00831F50 | 16 | `?Rva00831F50Release@@YAPAURva00831F50Object@@PAU1@@Z` | `?_S_copy_impl@_STL@@YAPAV_Locale_impl@1@PAV21@@Z` |
| 0x00831F60 | 1 | `?method@Rva00831F60@@QAEXXZ` | `?incr@_Locale_impl@_STL@@UAEXXZ` |
| 0x00831F70 | 1 | `?method@Rva00831F70@@QAEXXZ` | `?decr@_Locale_impl@_STL@@UAEXXZ` |
| 0x00831F80 | 1 | `?Rva00831F80Noop@@YAXXZ` | `?_M_throw_bad_cast@_Locale_impl@_STL@@SAXXZ` |
| 0x00832140 | 11 | `?dup_00832140@@YAXXZ` | `??0locale@_STL@@QAE@PAV_Locale_impl@1@@Z` |
| 0x008321B0 | 27 | `?bfmeLookup@Gen_008321B0@@QBEPAHPBI@Z` | `?_M_get_facet@locale@_STL@@QBEPAVfacet@12@ABVid@12@@Z` |
| 0x00832320 | 7 | `?m@Gen_00832320@@QAEXXZ` | `??1?$money_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832350 | 7 | `?m@Gen_00832350@@QAEXXZ` | `??1?$money_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832380 | 7 | `?m@Gen_00832380@@QAEXXZ` | `??1?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x008323B0 | 7 | `?m@Gen_008323b0@@QAEXXZ` | `??1?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x008323E0 | 7 | `?m@Gen_008323e0@@QAEXXZ` | `??1?$money_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832410 | 7 | `?m@Gen_00832410@@QAEXXZ` | `??1?$money_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832440 | 7 | `?m@Gen_00832440@@QAEXXZ` | `??1?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832470 | 7 | `?m@Gen_00832470@@QAEXXZ` | `??1?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00832560 | 31 | `??_GT2EmptyDtor_00832560@@UAEPAXI@Z` | `??_Gfacet@locale@_STL@@MAEPAXI@Z` |
| 0x008327E0 | 24 | `?method@Rva008327E0@@QAEPAU1@PCJ@Z` | `??0_STLP_auto_lock@_STL@@QAE@AAU_STLP_mutex_base@1@@Z` |
| 0x00832940 | 35 | `?bfmeGoSG@BfmeThingSG@@QAEXXZ` | `?_M_getc@?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@ABEXXZ` |
| 0x00835590 | 114 | `?dup_00835590@@YAXXZ` | `??$__copy@PBDV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@H@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PBD0V10@ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00835EF0 | 106 | `?dup_00835ef0@@YAXXZ` | `??$__copy@PBGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@H@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PBG0V10@ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00836300 | 495 | `??1BfmeDtorMemberA@@QAE@XZ` | `??1_Time_Info@_STL@@QAE@XZ` |
| 0x008364F0 | 33 | `?bfmeGo1030B@BfmeB1030@@QAEPAV1@H@Z` | `??0_Locale_impl@_STL@@QAE@PBD@Z` |
| 0x00836520 | 83 | `?bfmeDtorXH@BfmeBufXH@@QAEXXZ` | `??1_Locale_impl@_STL@@UAE@XZ` |
| 0x008365B0 | 257 | `?dup_008365B0@@YAXXZ` | `??8locale@_STL@@QBE_NABV01@@Z` |
| 0x008366C0 | 18 | `?bfmeGoDSD@@YG_NPAX@Z` | `??9locale@_STL@@QBE_NABV01@@Z` |
| 0x00836980 | 371 | `??$__match@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@H@_STL@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PAV10@1PAH@Z` | `??$__match@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@J@_STL@@YAPBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PBV10@1PAJ@Z` |
| 0x00837380 | 78 | `?bfmeMakeWB@BfmeOwnerWB@@QAEPAXPAX0000000@Z` | `?do_put@?$time_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GPBUtm@@DD@Z` |
| 0x00837460 | 30 | `??_GGen_00837480@@UAEPAXI@Z` | `??_G?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAEPAXI@Z` |
| 0x00837480 | 73 | `??1Gen_00837480@@UAE@XZ` | `??1?$time_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x008374D0 | 30 | `??_GGen_008374F0@@UAEPAXI@Z` | `??_G?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAEPAXI@Z` |
| 0x008374F0 | 73 | `??1Gen_008374F0@@UAE@XZ` | `??1?$time_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00837540 | 30 | `??_GGen_00837560@@UAEPAXI@Z` | `??_G?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAEPAXI@Z` |
| 0x00837560 | 73 | `??1Gen_00837560@@UAE@XZ` | `??1?$time_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x008375B0 | 30 | `??_GGen_008375D0@@UAEPAXI@Z` | `??_G?$time_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAEPAXI@Z` |
| 0x008375D0 | 73 | `??1Gen_008375D0@@UAE@XZ` | `??1?$time_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@MAE@XZ` |
| 0x00837770 | 205 | `??$__get_decimal_integer@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@J@_STL@@YA_NAAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0AAJ@Z` | `??$__get_decimal_integer@PADO@_STL@@YA_NAAPAD0AAO@Z` |
| 0x00838460 | 27 | `?forward@Rva00838460SlotForward@@QAEPAXPAX@Z` | `?grouping@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838480 | 27 | `?forward@Rva00838480SlotForward@@QAEPAXPAX@Z` | `?curr_symbol@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008384A0 | 27 | `?forward@Rva008384A0SlotForward@@QAEPAXPAX@Z` | `?positive_sign@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008384C0 | 27 | `?forward@Rva008384C0SlotForward@@QAEPAXPAX@Z` | `?negative_sign@?$moneypunct@D$00@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008384E0 | 27 | `?forward@Rva008384E0SlotForward@@QAEPAXPAX@Z` | `?grouping@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838500 | 27 | `?forward@Rva00838500SlotForward@@QAEPAXPAX@Z` | `?curr_symbol@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838520 | 27 | `?forward@Rva00838520SlotForward@@QAEPAXPAX@Z` | `?positive_sign@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838540 | 27 | `?forward@Rva00838540SlotForward@@QAEPAXPAX@Z` | `?negative_sign@?$moneypunct@D$0A@@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838FA0 | 27 | `?forward@Rva00838FA0SlotForward@@QAEPAXPAX@Z` | `?truename@?$numpunct@D@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00838FC0 | 27 | `?forward@Rva00838FC0SlotForward@@QAEPAXPAX@Z` | `?falsename@?$numpunct@D@_STL@@QBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x0083A2D0 | 106 | `?bfmeRva0083A2D0CopyWide@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG0V12@ABUrandom_access_iterator_tag@2@PAH@Z` | `??$__copy@PAGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@H@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PAG0V10@ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x0083AE60 | 27 | `?forward@Rva0083AE60SlotForward@@QAEPAXPAX@Z` | `?truename@?$numpunct@G@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x0083AE80 | 27 | `?forward@Rva0083AE80SlotForward@@QAEPAXPAX@Z` | `?falsename@?$numpunct@G@_STL@@QBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x0083B940 | 105 | `?dup_0083b940@@YAXXZ` | `??$__find@PADD@_STL@@YAPADPAD0ABDABUrandom_access_iterator_tag@0@@Z` |
| 0x0083D640 | 95 | `??$mismatch@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD@_STL@@YA?AU?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD@0@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PBD@Z` | `??$mismatch@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAD@_STL@@YA?AU?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAD@0@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PAD@Z` |
| 0x0083E420 | 99 | `??$mismatch@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG@_STL@@YA?AU?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG@0@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0PBG@Z` | `??$mismatch@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PAG@_STL@@YA?AU?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PAG@0@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0PAG@Z` |
| 0x0083E490 | 51 | `tg_0083e490` | `?insert@?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@QAEPAGPAGG@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/locale_impl.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
