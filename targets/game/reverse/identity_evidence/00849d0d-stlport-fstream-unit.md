# STLport 4.6 src/fstream.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/fstream.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00849D0D .. 0x0084D1A0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00849D10 | 5 | `?invoke@Rva00849D10@@QAEHXZ` | `?out@?$codecvt@DDH@_STL@@QBE?AW4result@codecvt_base@2@AAHPBD1AAPBDPAD3AAPAD@Z` |
| 0x00849D20 | 5 | `?invoke@Rva00849D20@@QAEHXZ` | `?unshift@?$codecvt@DDH@_STL@@QBE?AW4result@codecvt_base@2@AAHPAD1AAPAD@Z` |
| 0x00849D30 | 5 | `?invoke@Rva00849D30@@QAEHXZ` | `?in@?$codecvt@DDH@_STL@@QBE?AW4result@codecvt_base@2@AAHPBD1AAPBDPAD3AAPAD@Z` |
| 0x00849D40 | 5 | `?invoke@Rva00849D40@@QAEHXZ` | `?length@?$codecvt@DDH@_STL@@QBEHABHPBD1I@Z` |
| 0x00849D80 | 5 | `?invoke@Rva00849D80@@QAEHXZ` | `?unshift@?$codecvt@GDH@_STL@@QBE?AW4result@codecvt_base@2@AAHPAD1AAPAD@Z` |
| 0x00849DC0 | 5 | `?invoke@Rva00849DC0@@QAEHXZ` | `?length@?$codecvt@GDH@_STL@@QBEHABHPBD1I@Z` |
| 0x00849E20 | 61 | `?rva00849E20DecodeFlags@@YAII@Z` | `?flag_to_openmode@_SgI@@YAHH@Z` |
| 0x00849E60 | 23 | `?bfmeGoDXF@@YA_NPAX@Z` | `?__is_regular_file@_SgI@@YA_NPAX@Z` |
| 0x00849E80 | 50 | `?Rva00849E80FileSize@@YAJPAX@Z` | `?__file_size@_SgI@@YAJPAX@Z` |
| 0x0084A490 | 4 | `?address@Rva0084A490@@QAEPADXZ` | `?rdbuf@?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@QBEPAV?$basic_filebuf@DV?$char_traits@D@_STL@@@2@XZ` |
| 0x0084A4B0 | 4 | `?address@Rva0084A4B0@@QAEPADXZ` | `?rdbuf@?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@QBEPAV?$basic_filebuf@DV?$char_traits@D@_STL@@@2@XZ` |
| 0x0084A4D0 | 4 | `?address@Rva0084A4D0@@QAEPADXZ` | `?rdbuf@?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@QBEPAV?$basic_filebuf@DV?$char_traits@D@_STL@@@2@XZ` |
| 0x0084A550 | 4 | `?body@Rva0084A550@@QAEHXZ` | `?fd@?$basic_filebuf@GV?$char_traits@G@_STL@@@_STL@@QBEPAXXZ` |
| 0x0084A560 | 4 | `?body@Rva0084A560@@QAEPAXXZ` | `?rdbuf@?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@QBEPAV?$basic_filebuf@GV?$char_traits@G@_STL@@@2@XZ` |
| 0x0084A570 | 11 | `?body@Rva0084A570@@QAEHXZ` | `?is_open@?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@QAE_NXZ` |
| 0x0084A580 | 4 | `?body@Rva0084A580@@QAEPAXXZ` | `?rdbuf@?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@QBEPAV?$basic_filebuf@GV?$char_traits@G@_STL@@@2@XZ` |
| 0x0084A590 | 11 | `?body@Rva0084A590@@QAEHXZ` | `?is_open@?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@QAE_NXZ` |
| 0x0084A5A0 | 4 | `?body@Rva0084A5A0@@QAEPAXXZ` | `?rdbuf@?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@QBEPAV?$basic_filebuf@GV?$char_traits@G@_STL@@@2@XZ` |
| 0x0084A5B0 | 11 | `?body@Rva0084A5B0@@QAEHXZ` | `?is_open@?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@QAE_NXZ` |
| 0x0084A6D0 | 3 | `?Rva0084A6D0False@@YA_NXZ` | `?_M_doit@?$_Noconv_output@V?$char_traits@G@_STL@@@_STL@@SA_NPAV?$basic_filebuf@GV?$char_traits@G@_STL@@@2@PAG1@Z` |
| 0x0084A710 | 4 | `?Rva0084A710Zero@@YAGXZ` | `?_M_doit@?$_Noconv_input@V?$char_traits@G@_STL@@@_STL@@SAGPAV?$basic_filebuf@GV?$char_traits@G@_STL@@@2@@Z` |
| 0x0084AC60 | 84 | `?open@Rva0084AC60@@QAEXPBDH@Z` | `?open@?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084ACC0 | 56 | `?update@Rva0084ACC0@@QAEXXZ` | `?close@?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084AD00 | 84 | `?open@Rva0084AD00@@QAEXPBDH@Z` | `?open@?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084AD60 | 56 | `?update@Rva0084AD60@@QAEXXZ` | `?close@?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084ADA0 | 81 | `?rva0084ADA0OpenLog@Rva0084ADA0Owner@@QAEXPBDH@Z` | `?open@?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084AE00 | 56 | `?update@Rva0084AE00@@QAEXXZ` | `?close@?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084AE40 | 84 | `?open@Rva0084AE40@@QAEXPBDH@Z` | `?open@?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084AEA0 | 56 | `?update@Rva0084AEA0@@QAEXXZ` | `?close@?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084AEE0 | 84 | `?open@Rva0084AEE0@@QAEXPBDH@Z` | `?open@?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084AF40 | 56 | `?update@Rva0084AF40@@QAEXXZ` | `?close@?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084AF80 | 81 | `?open@Rva0084AF80@@QAEXPBDH@Z` | `?open@?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@QAEXPBDH@Z` |
| 0x0084AFE0 | 56 | `?update@Rva0084AFE0@@QAEXXZ` | `?close@?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084B3A0 | 98 | `??1Rva0084B3A0@@UAE@XZ` | `??1?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@UAE@XZ` |
| 0x0084B410 | 98 | `??1Rva0084B410@@UAE@XZ` | `??1?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@UAE@XZ` |
| 0x0084B480 | 138 | `??1U2Vb0084B480@@UAE@XZ` | `??1?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@UAE@XZ` |
| 0x0084B510 | 98 | `??1Rva0084B510@@UAE@XZ` | `??1?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@UAE@XZ` |
| 0x0084B580 | 98 | `??1Rva0084B580@@UAE@XZ` | `??1?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@UAE@XZ` |
| 0x0084B5F0 | 138 | `??1U2Vb0084B5F0@@UAE@XZ` | `??1?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@UAE@XZ` |
| 0x0084B680 | 22 | `??_DT2Vb0084B3A0@@QAEXXZ` | `??_D?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084B6A0 | 22 | `??_DT2Vb0084B410@@QAEXXZ` | `??_D?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084B6C0 | 22 | `??_DU2Vb0084B480@@QAEXXZ` | `??_D?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@QAEXXZ` |
| 0x0084B6E0 | 22 | `??_DT2Vb0084B510@@QAEXXZ` | `??_D?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084B700 | 22 | `??_DT2Vb0084B580@@QAEXXZ` | `??_D?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084B720 | 22 | `??_DU2Vb0084B5F0@@QAEXXZ` | `??_D?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@QAEXXZ` |
| 0x0084B740 | 51 | `??_GT2Vb0084B3A0@@UAEPAXI@Z` | `??_G?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084B780 | 51 | `??_GT2Vb0084B410@@UAEPAXI@Z` | `??_G?$basic_ofstream@DV?$char_traits@D@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084B7C0 | 51 | `??_GU2Vb0084B480@@UAEPAXI@Z` | `??_G?$basic_fstream@DV?$char_traits@D@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084B800 | 51 | `??_GT2Vb0084B510@@UAEPAXI@Z` | `??_G?$basic_ifstream@GV?$char_traits@G@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084B840 | 51 | `??_GT2Vb0084B580@@UAEPAXI@Z` | `??_G?$basic_ofstream@GV?$char_traits@G@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084B880 | 51 | `??_GU2Vb0084B5F0@@UAEPAXI@Z` | `??_G?$basic_fstream@GV?$char_traits@G@_STL@@@_STL@@UAEPAXI@Z` |
| 0x0084C300 | 263 | `??0?$basic_ifstream_lib0084C300@DV?$char_traits@D@_STL@@@_STL@@QAE@PBDH@Z` | `??0?$basic_ifstream@DV?$char_traits@D@_STL@@@_STL@@QAE@PBDH@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/fstream.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
