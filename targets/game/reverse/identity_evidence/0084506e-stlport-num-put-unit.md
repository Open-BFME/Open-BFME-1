# STLport 4.6 src/num_put.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/num_put.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0084506E .. 0x00845C10 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x008452F0 | 3 | `??DRva008452F0OutIter@@QAEAAV0@XZ` | `??D?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@QAEAAV01@XZ` |
| 0x00845300 | 3 | `??ERva008452F0OutIter@@QAEAAV0@XZ` | `??E?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@QAEAAV01@XZ` |
| 0x00845310 | 5 | `?self@Rva00845310@@QAEAAV1@H@Z` | `??E?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@QAEAAV01@H@Z` |
| 0x00845320 | 42 | `?forward_00845320@Rva00845320VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@D_N@Z` |
| 0x00845350 | 47 | `?forward_00845350@Rva00845350VirtualForwarder@@QAEPAXPAXHHHHHH@Z` | `?put@?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@D_J@Z` |
| 0x00845380 | 47 | `?forward_00845380@Rva00845380VirtualForwarder@@QAEPAXPAXHHHHHH@Z` | `?put@?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@D_K@Z` |
| 0x008453B0 | 47 | `?forward_008453B0@Rva008453B0VirtualForwarder@@QAEPAXPAXHHHHN@Z` | `?put@?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@DO@Z` |
| 0x008453E0 | 42 | `?forward_008453E0@Rva008453E0VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@AAVios_base@2@DPBX@Z` |
| 0x00845410 | 19 | `??0Rva00845410OutIter@@QAE@PAVRva00845410Buf@@@Z` | `??0?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QAE@PAV?$basic_streambuf@GV?$char_traits@G@_STL@@@1@@Z` |
| 0x00845430 | 3 | `??DRva00845410OutIter@@QAEAAV0@XZ` | `??D?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QAEAAV01@XZ` |
| 0x00845440 | 3 | `??ERva00845410OutIter@@QAEAAV0@XZ` | `??E?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QAEAAV01@XZ` |
| 0x00845450 | 5 | `?self@Rva00845450@@QAEAAV1@H@Z` | `??E?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QAEAAV01@H@Z` |
| 0x00845460 | 11 | `?isClear@Rva00845460@@QBE_NXZ` | `?failed@?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QBE_NXZ` |
| 0x00845470 | 42 | `?forward_00845470@Rva00845470VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@G_N@Z` |
| 0x008454A0 | 42 | `?forward_008454A0@Rva008454A0VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GJ@Z` |
| 0x008454D0 | 42 | `?forward_008454D0@Rva008454D0VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GK@Z` |
| 0x00845500 | 47 | `?forward_00845500@Rva00845500VirtualForwarder@@QAEPAXPAXHHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@G_J@Z` |
| 0x00845530 | 47 | `?forward_00845530@Rva00845530VirtualForwarder@@QAEPAXPAXHHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@G_K@Z` |
| 0x00845560 | 47 | `?forward_00845560@Rva00845560VirtualForwarder@@QAEPAXPAXHHHHN@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GN@Z` |
| 0x00845590 | 47 | `?forward_00845590@Rva00845590VirtualForwarder@@QAEPAXPAXHHHHN@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GO@Z` |
| 0x008455C0 | 42 | `?forward_008455C0@Rva008455C0VirtualForwarder@@QAEPAXPAXHHHHH@Z` | `?put@?$num_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@AAVios_base@2@GPBX@Z` |
| 0x008455F0 | 67 | `?Rva008455F0WriteUnsignedDigits64@@YAPADPAD_KI@Z` | `??$__write_decimal_backward@_K@_STL@@YAPADPAD_KHABU__false_type@0@@Z` |
| 0x00845640 | 52 | `?Rva00845640WriteUnsignedDigits@@YAPADPADII@Z` | `??$__write_decimal_backward@K@_STL@@YAPADPADKHABU__false_type@0@@Z` |
| 0x00845870 | 28 | `??0Rva00845870OutIter@@QAE@AAURva00845410Stream@@@Z` | `??0?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@QAE@AAV?$basic_ostream@DV?$char_traits@D@_STL@@@1@@Z` |
| 0x00845890 | 28 | `??0Rva00845890OutIter@@QAE@AAURva00845410Stream@@@Z` | `??0?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@QAE@AAV?$basic_ostream@GV?$char_traits@G@_STL@@@1@@Z` |
| 0x008458B0 | 38 | `?dup_008458b0@@YAXXZ` | `??$copy_backward@PADPAD@_STL@@YAPADPAD00@Z` |
| 0x008458E0 | 38 | `?dup_008458e0@@YAXXZ` | `??$copy_backward@PAGPAG@_STL@@YAPAGPAG00@Z` |
| 0x00845980 | 45 | `_rva00845980Copy` | `??$__copy_aux@PBDV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PBD0V10@ABU__false_type@0@@Z` |
| 0x00845B60 | 45 | `_rva00845B60Copy` | `??$copy@PBDV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@PBD0V10@@Z` |
| 0x00845B90 | 45 | `_rva00845B90Copy` | `??$__copy_aux@PBGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PBG0V10@ABU__false_type@0@@Z` |
| 0x00845BE0 | 45 | `_rva00845BE0Copy` | `??$copy@PBGV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PBG0V10@@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/num_put.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
