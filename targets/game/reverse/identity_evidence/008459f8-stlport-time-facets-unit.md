# STLport 4.6 src/time_facets.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/time_facets.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x008459F8 .. 0x00847320 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00845CE0 | 11 | `?dup_00845ce0@@YAXXZ` | `??0?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@QAE@AAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@@Z` |
| 0x008460D0 | 114 | `?Rva008460D0@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD0V12@ABUrandom_access_iterator_tag@2@PAH@Z` | `??$__copy@PADV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@H@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PAD0V10@ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x008462B0 | 31 | `?Rva008462B0@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@0PAV12@1@Z` | `??$__match@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@_STL@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PAV10@1@Z` |
| 0x008462D0 | 31 | `?Rva008462D0@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@0PAV12@1@Z` | `??$__match@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@_STL@@YAPBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PBV10@1@Z` |
| 0x008462F0 | 45 | `?Rva008462F0@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD0V12@@Z` | `??$__copy_aux@PADV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PAD0V10@ABU__false_type@0@@Z` |
| 0x00846A40 | 95 | `?Rva00846A40MatchMonth@@YA_NAAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@0PBV_Time_Info@2@PAH@Z` | `??$__get_short_or_long_monthname@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA_NAAV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0ABV_Time_Info@0@PAUtm@@@Z` |
| 0x00846AA0 | 45 | `?Rva00846AA0@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD0V12@@Z` | `??$copy@PADV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PAD0V10@@Z` |
| 0x00846AD0 | 31 | `?Rva00846AD0@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@AAV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@0PAV12@1@Z` | `??$__match@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@_STL@@YAPAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@AAV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0PAV10@1@Z` |
| 0x00846B10 | 45 | `?Rva00846B10@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG0V12@@Z` | `??$__copy_aux@PAGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PAG0V10@ABU__false_type@0@@Z` |
| 0x00846B40 | 45 | `?Rva00846B40@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD0V12@@Z` | `??$__put_time@V?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PAD0V10@ABVios_base@0@D@Z` |
| 0x00846BD0 | 95 | `?bfmeRva00846BD0MatchWideMonthNames@@YA_NAAV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@0PBV_Time_Info@2@PAUtm@@@Z` | `??$__get_short_or_long_monthname@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA_NAAV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0ABV_Time_Info@0@PAUtm@@@Z` |
| 0x00846C30 | 45 | `?bfmeRva00846C30CopyWideStream@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG0V12@ABU__false_type@2@@Z` | `??$copy@PAGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PAG0V10@@Z` |
| 0x00846E80 | 40 | `?Rva00846E80@@YA?AV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@PBD0V12@@Z` | `??$__copy_aux@PBDV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@@_STL@@YA?AV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@0@PBD0V10@ABU__false_type@0@@Z` |
| 0x00846EB0 | 40 | `?Rva00846EB0@@YA?AV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@PBD0V12@@Z` | `??$copy@PBDV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@@_STL@@YA?AV?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@0@PBD0V10@@Z` |
| 0x00846EE0 | 46 | `?copy_cstring_Rva00846EE0@_STL@@YAXPBDAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@@Z` | `?copy_cstring@_STL@@YAXPBDAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/time_facets.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
