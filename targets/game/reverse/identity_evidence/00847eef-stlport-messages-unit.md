# STLport 4.6 src/messages.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/messages.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00847EEF .. 0x00848E60 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00848AC0 | 7 | `?m@Gen_00848ac0@@QAEXXZ` | `??1_Messages@_STL@@UAE@XZ` |
| 0x00848C40 | 33 | `?bfmeGoDQD@BfmeThingDQD@@QAEPAVBfmeOtherDQD@@PAV2@PAX111@Z` | `?do_get@_Messages@_STL@@UBE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@HHHABV32@@Z` |
| 0x00848CB0 | 33 | `?bfmeGoDQE@BfmeThingDQE@@QAEPAVBfmeOtherDQE@@PAV2@PAX111@Z` | `?do_get@_Messages@_STL@@UBE?AV?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@2@HHHABV32@@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/messages.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
