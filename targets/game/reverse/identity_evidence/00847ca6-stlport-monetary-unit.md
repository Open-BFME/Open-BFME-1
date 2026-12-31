# STLport 4.6 src/monetary.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/monetary.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00847CA6 .. 0x00848C00 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00847D00 | 5 | `?invoke@Rva00847D00@@QAEHXZ` | `?decimal_point@?$moneypunct@D$00@_STL@@QBEDXZ` |
| 0x00847D20 | 5 | `?invoke@Rva00847D20@@QAEHXZ` | `?frac_digits@?$moneypunct@D$00@_STL@@QBEHXZ` |
| 0x00847D30 | 17 | `?dispatch@Rva00847D30Owner@@QAEPAXPAX@Z` | `?pos_format@?$moneypunct@D$00@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847D50 | 17 | `?dispatch@Rva00847D50Owner@@QAEPAXPAX@Z` | `?neg_format@?$moneypunct@D$00@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847D70 | 5 | `?invoke@Rva00847D70@@QAEHXZ` | `?decimal_point@?$moneypunct@D$0A@@_STL@@QBEDXZ` |
| 0x00847D80 | 5 | `?forward@Rva00847D80@@QAEXXZ` | `?thousands_sep@?$moneypunct@D$0A@@_STL@@QBEDXZ` |
| 0x00847D90 | 5 | `?invoke@Rva00847D90@@QAEHXZ` | `?frac_digits@?$moneypunct@D$0A@@_STL@@QBEHXZ` |
| 0x00847DA0 | 17 | `?dispatch@Rva00847DA0Owner@@QAEPAXPAX@Z` | `?pos_format@?$moneypunct@D$0A@@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847DC0 | 17 | `?dispatch@Rva00847DC0Owner@@QAEPAXPAX@Z` | `?neg_format@?$moneypunct@D$0A@@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847DE0 | 5 | `?invoke@Rva00847DE0@@QAEHXZ` | `?decimal_point@?$moneypunct@G$00@_STL@@QBEGXZ` |
| 0x00847DF0 | 5 | `?invoke@Rva00847DF0@@QAEHXZ` | `?thousands_sep@?$moneypunct@G$00@_STL@@QBEGXZ` |
| 0x00847E00 | 5 | `?invoke@Rva00847E00@@QAEHXZ` | `?frac_digits@?$moneypunct@G$00@_STL@@QBEHXZ` |
| 0x00847E10 | 17 | `?forward@Rva00847E10Owner@@QAEPAXPAX@Z` | `?pos_format@?$moneypunct@G$00@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847E30 | 17 | `?forward@Rva00847E30Owner@@QAEPAXPAX@Z` | `?neg_format@?$moneypunct@G$00@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847E50 | 5 | `?invoke@Rva00847E50@@QAEHXZ` | `?decimal_point@?$moneypunct@G$0A@@_STL@@QBEGXZ` |
| 0x00847E60 | 5 | `?invoke@Rva00847E60@@QAEHXZ` | `?thousands_sep@?$moneypunct@G$0A@@_STL@@QBEGXZ` |
| 0x00847E70 | 5 | `?invoke@Rva00847E70@@QAEHXZ` | `?frac_digits@?$moneypunct@G$0A@@_STL@@QBEHXZ` |
| 0x00847E80 | 17 | `?forward@Rva00847E80Owner@@QAEPAXPAX@Z` | `?pos_format@?$moneypunct@G$0A@@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847EA0 | 17 | `?forward@Rva00847EA0Owner@@QAEPAXPAX@Z` | `?neg_format@?$moneypunct@G$0A@@_STL@@QBE?AUpattern@money_base@2@XZ` |
| 0x00847ED0 | 31 | `?bfmeSetChannels847EF0@@YAXAAUBfmeChannels847EF0@@0@Z` | `?_Init_monetary_formats@_STL@@YAXAAUpattern@money_base@1@0@Z` |
| 0x00847F60 | 12 | `?get@Rva00847F60Owner@@QBE?AVGetterWord@@XZ` | `?do_pos_format@?$moneypunct@D$00@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00847F70 | 12 | `?get@Rva00847F70Owner@@QBE?AVGetterWord@@XZ` | `?do_neg_format@?$moneypunct@D$00@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848000 | 12 | `?get@Rva00848000Owner@@QBE?AVGetterWord@@XZ` | `?do_pos_format@?$moneypunct@D$0A@@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848010 | 12 | `?get@Rva00848010Owner@@QBE?AVGetterWord@@XZ` | `?do_neg_format@?$moneypunct@D$0A@@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848080 | 5 | `?rva_848080_constant_twenty@@YAGXZ` | `?do_decimal_point@?$moneypunct@G$00@_STL@@MBEGXZ` |
| 0x00848090 | 5 | `?fill@Rva00848090Punct@@QBEGXZ` | `?do_thousands_sep@?$moneypunct@G$00@_STL@@MBEGXZ` |
| 0x008480B0 | 12 | `?get@Rva008480B0Owner@@QBE?AVGetterWord@@XZ` | `?do_pos_format@?$moneypunct@G$00@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x008480C0 | 12 | `?get@Rva008480C0Owner@@QBE?AVGetterWord@@XZ` | `?do_neg_format@?$moneypunct@G$00@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848120 | 5 | `?rva_848120_constant_thirty_two@@YAGXZ` | `?do_decimal_point@?$moneypunct@G$0A@@_STL@@MBEGXZ` |
| 0x00848130 | 5 | `?rva_848130_constant_thirty_two@@YAGXZ` | `?do_thousands_sep@?$moneypunct@G$0A@@_STL@@MBEGXZ` |
| 0x00848150 | 12 | `?get@Rva00848150Owner@@QBE?AVGetterWord@@XZ` | `?do_pos_format@?$moneypunct@G$0A@@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848160 | 12 | `?get@Rva00848160Owner@@QBE?AVGetterWord@@XZ` | `?do_neg_format@?$moneypunct@G$0A@@_STL@@MBE?AUpattern@money_base@2@XZ` |
| 0x00848170 | 57 | `?forward@Rva00848170Owner@@QAEPAXPAX00000000@Z` | `?get@?$money_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0_NAAVios_base@2@AAHAAO@Z` |
| 0x008481B0 | 57 | `?forward@Rva008481B0Owner@@QAEPAXPAX00000000@Z` | `?get@?$money_get@DV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@0_NAAVios_base@2@AAHAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@Z` |
| 0x008481F0 | 52 | `?forward@Rva008481F0Owner@@QAEPAXPAX00000N@Z` | `?put@?$money_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@_NAAVios_base@2@DO@Z` |
| 0x00848230 | 47 | `?method@Rva00848230@@QAEPAXPAX000000@Z` | `?put@?$money_put@DV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@2@V32@_NAAVios_base@2@DABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@Z` |
| 0x00848260 | 57 | `?method@Rva00848260@@QAEPAXPAX00000000@Z` | `?get@?$money_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0_NAAVios_base@2@AAHAAO@Z` |
| 0x008482A0 | 57 | `?forward@Rva008482A0Owner@@QAEPAXPAX00000000@Z` | `?get@?$money_get@GV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@0_NAAVios_base@2@AAHAAV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@@Z` |
| 0x008482E0 | 52 | `?forward@Rva008482E0Owner@@QAEPAXPAX00000N@Z` | `?put@?$money_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@_NAAVios_base@2@GO@Z` |
| 0x00848320 | 47 | `?method@Rva00848320@@QAEPAXPAX000000@Z` | `?put@?$money_put@GV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@QBE?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@2@V32@_NAAVios_base@2@GABV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@@Z` |
| 0x00848370 | 12 | `?dup_00848370@@YAXXZ` | `??A?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@QAEAAGI@Z` |
| 0x008483E0 | 11 | `?copy@Rva008483E0@@QAE?AV1@H@Z` | `??E?$back_insert_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@QAE?AV01@H@Z` |
| 0x008483F0 | 3 | `?self@Rva008483F0Self@@QAEPAV1@XZ` | `??D?$back_insert_iterator@V?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@@_STL@@QAEAAV01@XZ` |
| 0x00848400 | 11 | `?copy@Rva00848400@@QAE?AV1@H@Z` | `??E?$back_insert_iterator@V?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@@_STL@@QAE?AV01@H@Z` |
| 0x00848410 | 28 | `?dup_00848410@@YAXXZ` | `??0?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@_N@_STL@@QAE@ABV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@1@AB_N@Z` |
| 0x00848430 | 28 | `?dup_00848430@@YAXXZ` | `??0?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@_N@_STL@@QAE@ABV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@1@AB_N@Z` |
| 0x00848450 | 28 | `?dup_00848450@@YAXXZ` | `??0?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAD@_STL@@QAE@ABV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@1@ABQAD@Z` |
| 0x00848470 | 28 | `?dup_00848470@@YAXXZ` | `??0?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PAG@_STL@@QAE@ABV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@1@ABQAG@Z` |
| 0x00848510 | 113 | `?Rva00848510@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@V12@IABD@Z` | `??$fill_n@V?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@ID@_STL@@YA?AV?$ostreambuf_iterator@DV?$char_traits@D@_STL@@@0@V10@IABD@Z` |
| 0x00848590 | 28 | `?dup_00848590@@YAXPAURva00848590Value@@PBU1@PBE@Z` | `??$make_pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@_N@_STL@@YA?AU?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@_N@0@ABV?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@AB_N@Z` |
| 0x008485B0 | 28 | `?dup_008485b0@@YAXPAURva008485B0Value@@PBU1@PBE@Z` | `??$make_pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@_N@_STL@@YA?AU?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@_N@0@ABV?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@AB_N@Z` |
| 0x008485D0 | 75 | `??$__get_string@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PBD@_STL@@YA?AU?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@_N@0@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PBD1@Z` | `??$__get_string@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@PAD@_STL@@YA?AU?$pair@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@_STL@@_N@0@V?$istreambuf_iterator@DV?$char_traits@D@_STL@@@0@0PAD1@Z` |
| 0x00848690 | 75 | `??$__get_string@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PBG@_STL@@YA?AU?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@_N@0@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0PBG1@Z` | `??$__get_string@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@PAG@_STL@@YA?AU?$pair@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@_N@0@V?$istreambuf_iterator@GV?$char_traits@G@_STL@@@0@0PAG1@Z` |
| 0x008486E0 | 26 | `?add@Rva008486E0@@QAEPAU1@PBG@Z` | `??4?$back_insert_iterator@V?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@@_STL@@QAEAAV01@ABG@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/monetary.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
