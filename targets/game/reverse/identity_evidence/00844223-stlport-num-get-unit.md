# STLport 4.6 src/num_get.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/num_get.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00844223 .. 0x008459B0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00844620 | 5 | `?forward@Rva00844620@@QAEXXZ` | `?widen@?$ctype@D@_STL@@QBEPBDPBD0PAD@Z` |
| 0x00844630 | 5 | `?forward@Rva00844630@@QAEXXZ` | `?widen@?$ctype@G@_STL@@QBEPBDPBD0PAG@Z` |
| 0x00844640 | 4 | `?value@Rva00844640@@QBEIXZ` | `?_M_numpunct_facet@ios_base@_STL@@QBEPBVfacet@locale@2@XZ` |
| 0x00844650 | 4 | `?value@Rva00844650@@QAEPAXXZ` | `?_M_grouping@ios_base@_STL@@QBEABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00844730 | 51 | `?rva00844730DispatchTables@@YAXHHPAVRva00844730TableSink@@@Z` | `?_Initialize_get_digit@_STL@@YAXPAG0ABV?$ctype@G@1@@Z` |
| 0x008447E0 | 52 | `?forward_008447E0@Rva008447E0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAA_N@Z` |
| 0x00844820 | 52 | `?forward_00844820@Rva00844820VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAJ@Z` |
| 0x00844860 | 52 | `?forward_00844860@Rva00844860VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAG@Z` |
| 0x008448A0 | 52 | `?forward_008448A0@Rva008448A0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAI@Z` |
| 0x008448E0 | 52 | `?forward_008448E0@Rva008448E0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAK@Z` |
| 0x00844920 | 52 | `?forward_00844920@Rva00844920VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAA_J@Z` |
| 0x00844960 | 52 | `?forward_00844960@Rva00844960VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAA_K@Z` |
| 0x008449A0 | 52 | `?forward_008449A0@Rva008449A0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAM@Z` |
| 0x008449E0 | 52 | `?forward_008449E0@Rva008449E0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAN@Z` |
| 0x00844A20 | 52 | `?forward_00844A20@Rva00844A20VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAO@Z` |
| 0x00844A60 | 52 | `?forward_00844A60@Rva00844A60VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0AAVios_base@2@AAHAAPAX@Z` |
| 0x00844AD0 | 52 | `?forward_00844AD0@Rva00844AD0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAA_N@Z` |
| 0x00844B10 | 52 | `?forward_00844B10@Rva00844B10VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAG@Z` |
| 0x00844B50 | 52 | `?forward_00844B50@Rva00844B50VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAI@Z` |
| 0x00844B90 | 52 | `?forward_00844B90@Rva00844B90VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAK@Z` |
| 0x00844BD0 | 52 | `?forward_00844BD0@Rva00844BD0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAA_J@Z` |
| 0x00844C10 | 52 | `?forward_00844C10@Rva00844C10VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAA_K@Z` |
| 0x00844C50 | 52 | `?forward_00844C50@Rva00844C50VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAM@Z` |
| 0x00844C90 | 52 | `?forward_00844C90@Rva00844C90VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAN@Z` |
| 0x00844CD0 | 52 | `?forward_00844CD0@Rva00844CD0VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAO@Z` |
| 0x00844D10 | 52 | `?forward_00844D10@Rva00844D10VirtualForwarder@@QAEPAXPAXHHHHHHH@Z` | `?get@?$num_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0AAVios_base@2@AAHAAPAX@Z` |
| 0x00844DB0 | 12 | `?dup_00844db0@@YAXXZ` | `??A?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@QBEABGI@Z` |
| 0x00844DC0 | 119 | `??$__find@PAGG@_STL@@YAPAGPAG0ABGABUrandom_access_iterator_tag@0@@Z` | `??$__find@PBGG@_STL@@YAPBGPBG0ABGABUrandom_access_iterator_tag@0@@Z` |
| 0x00844E40 | 15 | `?Rva00844E40WideFacet@@YAPAVfacet@locale@_STL@@ABV23@@Z` | `??$use_facet@V?$ctype@G@_STL@@@_STL@@YAABV?$ctype@G@0@ABVlocale@0@@Z` |
| 0x00844E50 | 15 | `?Rva00844E50NarrowFacet@@YAPAVfacet@locale@_STL@@ABV23@@Z` | `??$use_facet@V?$ctype@D@_STL@@@_STL@@YAABV?$ctype@D@0@ABVlocale@0@@Z` |
| 0x00844E60 | 5 | `?Rva00844E60AllOnes@@YAGXZ` | `?max@?$_Integer_limits@G$0A@$0PPPP@$0?0$00@_STL@@SAGXZ` |
| 0x00844E70 | 6 | `?Rva00844E70Value@@YAHXZ` | `?min@?$_Integer_limits@J$0?IAAAAAAA@$0HPPPPPPP@$0?0$00@_STL@@SAJXZ` |
| 0x00844E80 | 6 | `?Rva00844E80Value@@YAHXZ` | `?max@?$_Integer_limits@J$0?IAAAAAAA@$0HPPPPPPP@$0?0$00@_STL@@SAJXZ` |
| 0x00844E90 | 4 | `?Rva00844E90MinusOne@@YAHXZ` | `?max@?$_Integer_limits@K$0A@$0PPPPPPPP@$0?0$00@_STL@@SAKXZ` |
| 0x00844EC0 | 7 | `?Rva00844EC0AllOnes@@YA_KXZ` | `?max@?$_Integer_limits@_K$0A@$0?0$0?0$00@_STL@@SA_KXZ` |
| 0x00844F20 | 30 | `?Rva00844F20FindWide@@YAPAGPAG0ABG@Z` | `??$find@PBGG@_STL@@YAPBGPBG0ABG@Z` |
| 0x00844F40 | 14 | `?Rva00844F40GetRelative@@YAHPBURva00844F40Owner@@@Z` | `??$_M_get_istreambuf@GV?$char_traits@G@_STL@@@_STL@@YAPAV?$basic_streambuf@GV?$char_traits@G@_STL@@@0@AAV?$basic_istream@GV?$char_traits@G@_STL@@@0@@Z` |
| 0x00844F50 | 14 | `?Rva00844F50GetRelative@@YAHPBURva00844F40Owner@@@Z` | `??$_M_get_istreambuf@DV?$char_traits@D@_STL@@@_STL@@YAPAV?$basic_streambuf@DV?$char_traits@D@_STL@@@0@AAV?$basic_istream@DV?$char_traits@D@_STL@@@0@@Z` |
| 0x00844F60 | 116 | `?Rva00844F60FindTwoWideRanges@@YAHGPBG0G@Z` | `?__get_digit@_STL@@YAHGPBG0G@Z` |
| 0x00845250 | 48 | `?Rva00845250Equal@@YAHPAURva00845250Node@@0@Z` | `??$?8GV?$char_traits@G@_STL@@@_STL@@YA_NABV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/num_get.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
