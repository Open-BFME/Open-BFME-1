# STLport 4.6 src/num_get_float.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/num_get_float.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x008472FE .. 0x00847ED0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00847460 | 34 | `?setExponent00847460@@YAXAA_KI@Z` | `?_Stl_set_exponent@_STL@@YAXAA_K_K@Z` |
| 0x00847C90 | 22 | `?bfmeGo1128A@@YAXPAUBfmeS1128@@PAM@Z` | `?__string_to_float@_STL@@YAXABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@AAM@Z` |
| 0x00847CB0 | 22 | `?bfmeGo1128B@@YAXPAUBfmeS1128@@PAN@Z` | `?__string_to_float@_STL@@YAXABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@AAN@Z` |
| 0x00847CD0 | 22 | `?bfmeGo1128C@@YAXPAUBfmeS1128@@PAN@Z` | `?__string_to_float@_STL@@YAXABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@1@AAO@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/num_get_float.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
