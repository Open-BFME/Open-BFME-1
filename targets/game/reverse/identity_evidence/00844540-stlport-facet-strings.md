# STLport numeric and monetary facet string returns

## BFME 1 retail evidence

Each table has a complete object locator immediately before slot zero. Its
type descriptor identifies the specialization. The matched deleting destructor
and punctuation methods anchor slots 0 through 2. The remaining signatures
follow the virtual declaration order in the BFME 1 `inputs/vendor/stlport/stl/`
headers `_numpunct.h` and `_monetary.h`. The monetary grouping result stays
narrow even for wide facets. The slot determines the method when code is identical.

| Table VA | RTTI type descriptor VA | Retail type | Slots |
|---|---|---|---|
| 0x0112EAFC | 0x012C7858 | `.?AV?$numpunct@D@_STL@@` | 4 and 5 |
| 0x0112EB18 | 0x012C7878 | `.?AV?$numpunct@G@_STL@@` | 4 and 5 |
| 0x0112FADC | 0x012C7D9C | `.?AV?$moneypunct@D$00@_STL@@` | 3 through 6 |
| 0x0112FB08 | 0x012C7DC4 | `.?AV?$moneypunct@D$0A@@_STL@@` | 3 through 6 |
| 0x0112FB34 | 0x012C7DEC | `.?AV?$moneypunct@G$00@_STL@@` | 3 through 6 |
| 0x0112FB60 | 0x012C7E14 | `.?AV?$moneypunct@G$0A@@_STL@@` | 3 through 6 |

Each slot points at a 33-byte body ending in `ret 4`. Its first argument
holds the return storage. The absolute operand at +7 selects a static string.
The call at +21 goes through ILT RVA `0x0001CB11` to the narrow copy constructor
at `0x004FB1B0`, or `0x0003050D` to the wide one at `0x004FB220`.
Each distinct static string occupies 12 bytes under the matching build flags.
The loader supplies zeroed storage before dynamic initialization.

| RVA | Table VA | Slot | Static string VA | Previous symbol | Upstream symbol |
|---|---|---|---|---|---|
| 0x00844540 | 0x0112EAFC | 4 | 0x0130C098 | `?a10@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_truename@?$numpunct@D@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00844570 | 0x0112EAFC | 5 | 0x0130C08C | `?a11@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_falsename@?$numpunct@D@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008445C0 | 0x0112EB18 | 4 | 0x0130C080 | `?b6@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_truename@?$numpunct@G@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x008445F0 | 0x0112EB18 | 5 | 0x0130C0B0 | `?b7@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_falsename@?$numpunct@G@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x00848700 | 0x0112FADC | 3 | 0x0130C0C8 | `?a0@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_grouping@?$moneypunct@D$00@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848730 | 0x0112FADC | 4 | 0x0130C0C8 | `?a1@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_curr_symbol@?$moneypunct@D$00@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848760 | 0x0112FADC | 5 | 0x0130C0C8 | `?a2@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_positive_sign@?$moneypunct@D$00@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848790 | 0x0112FADC | 6 | 0x0130C0C8 | `?a3@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_negative_sign@?$moneypunct@D$00@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008487C0 | 0x0112FB08 | 3 | 0x0130C0C8 | `?a4@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_grouping@?$moneypunct@D$0A@@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008487F0 | 0x0112FB08 | 4 | 0x0130C0C8 | `?a5@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_curr_symbol@?$moneypunct@D$0A@@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848820 | 0x0112FB08 | 5 | 0x0130C0C8 | `?a6@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_positive_sign@?$moneypunct@D$0A@@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848850 | 0x0112FB08 | 6 | 0x0130C0C8 | `?a7@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_negative_sign@?$moneypunct@D$0A@@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848880 | 0x0112FB34 | 3 | 0x0130C0C8 | `?a8@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_grouping@?$moneypunct@G$00@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x008488B0 | 0x0112FB34 | 4 | 0x0130C0BC | `?b0@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_curr_symbol@?$moneypunct@G$00@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x008488E0 | 0x0112FB34 | 5 | 0x0130C0BC | `?b1@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_positive_sign@?$moneypunct@G$00@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x00848910 | 0x0112FB34 | 6 | 0x0130C0BC | `?b2@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_negative_sign@?$moneypunct@G$00@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x00848940 | 0x0112FB60 | 3 | 0x0130C0C8 | `?a9@T2StrRet@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ` | `?do_grouping@?$moneypunct@G$0A@@_STL@@MBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@XZ` |
| 0x00848970 | 0x0112FB60 | 4 | 0x0130C0BC | `?b3@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_curr_symbol@?$moneypunct@G$0A@@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x008489A0 | 0x0112FB60 | 5 | 0x0130C0BC | `?b4@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_positive_sign@?$moneypunct@G$0A@@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |
| 0x008489D0 | 0x0112FB60 | 6 | 0x0130C0BC | `?b5@T2StrRet@@QAE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@XZ` | `?do_negative_sign@?$moneypunct@G$0A@@_STL@@MBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@XZ` |

## Source evidence

BFME2-Rebuild `d4b755ce` supplies STLport 4.6 `vendor/stlport-4.6/src/numpunct.cpp`
and `monetary.cpp`. Open-BFME-2 `e2e99959` carries the same accessor definitions.
Its `reverse/functions.csv` records folded monetary getters at RVA `0x00019D30`.
BFME 1 has separate entries. The addresses, table order, static operands and code
extents above come from BFME 1. The source files use the local VC7.1 toolchain.
