# STLport 4.6 src/collate.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/collate.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x008441A9 .. 0x00844730 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x008441C0 | 33 | `?t2_hash_narrow_range@@YGIPBD0@Z` | `?do_hash@?$collate@D@_STL@@MBEJPBD0@Z` |
| 0x00844200 | 35 | `?t2_hash_wide_range@@YGIPBG0@Z` | `?do_hash@?$collate@G@_STL@@MBEJPBG0@Z` |
| 0x00844340 | 85 | `??0Gen_00844340@@QAE@PAX00@Z` | `??$?0PBD@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAE@PBD0ABV?$allocator@D@1@@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/collate.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
