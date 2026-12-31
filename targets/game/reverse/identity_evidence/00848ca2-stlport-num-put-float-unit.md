# STLport 4.6 src/num_put_float.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/num_put_float.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00848CA2 .. 0x00849970 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00848CE0 | 25 | `?dup_00848ce0@@YA_NN@Z` | `?_Stl_is_nan_or_inf@_STL@@YA_NN@Z` |
| 0x00848D00 | 40 | `?isInfinite@@YAHN@Z` | `?_Stl_is_inf@_STL@@YA_NN@Z` |
| 0x00848D30 | 28 | `?dup_00848d30@@YA_NN@Z` | `?_Stl_is_neg_inf@_STL@@YA_NN@Z` |
| 0x00848DA0 | 35 | `?dup_00848da0@@YAPADNHPAH0@Z` | `?_Stl_ecvtR@_STL@@YAPADNHPAH0PAD@Z` |
| 0x00848DD0 | 35 | `?dup_00848dd0@@YAPADNHPAH0@Z` | `?_Stl_fcvtR@_STL@@YAPADNHPAH0PAD@Z` |
| 0x00848E00 | 35 | `?dup_00848e00@@YAPADNHPAH0@Z` | `?_Stl_qecvtR@_STL@@YAPADOHPAH0PAD@Z` |
| 0x00848E30 | 35 | `?dup_00848e30@@YAPADNHPAH0@Z` | `?_Stl_qfcvtR@_STL@@YAPADOHPAH0PAD@Z` |
| 0x00848E60 | 238 | `?__format_float_scientific@_STL@@YAXPADPBDHH_NHH@Z` | `?__format_float_scientific@_STL@@YAXPADPBDHH_NHH2@Z` |
| 0x00848F50 | 155 | `?_Stl_put_inf_nan@_STL@@YAXPADNH@Z` | `?__format_nan_or_inf@_STL@@YAXPADNH@Z` |
| 0x00848FF0 | 46 | `?bfmeReplaceWords@@YAXPAG0PBG1@Z` | `??$replace@PAGG@_STL@@YAXPAG0ABG1@Z` |
| 0x008490B0 | 34 | `?__adjust_float_buffer@@YAXPAD0D@Z` | `?__adjust_float_buffer@_STL@@YAXPAD0D@Z` |
| 0x008490E0 | 25 | `?flush_static_buffer@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@PAD1AAPAD@Z` | `?__flush_static_buf@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@PAD1AAPAD@Z` |
| 0x008492F0 | 561 | `??$bfmeFormatFloat@N@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@PBDHHNHH_N@Z` | `??$__format_float@N@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@PBDHHNHH_N@Z` |
| 0x00849530 | 561 | `??$bfmeFormatFloat@O@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@PBDHHOHH_N@Z` | `??$__format_float@O@_STL@@YAXAAV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@0@PBDHHOHH_N@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/num_put_float.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
