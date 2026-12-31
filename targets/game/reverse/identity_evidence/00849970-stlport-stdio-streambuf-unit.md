# STLport 4.6 src/stdio_streambuf.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/stdio_streambuf.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00849970 .. 0x00849E20 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00849990 | 30 | `?bfmeGoDFA@BfmeThingDFA@@QAEPAV1@XZ` | `??1stdio_streambuf_base@_SgI@@UAE@XZ` |
| 0x00849A10 | 30 | `?bfmeGoDFG@BfmeThingDFG@@QAEPAV1@XZ` | `??1stdio_istreambuf@_SgI@@UAE@XZ` |
| 0x00849AB0 | 30 | `?bfmeGoDFH@BfmeThingDFH@@QAEPAV1@XZ` | `??1stdio_ostreambuf@_SgI@@UAE@XZ` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/stdio_streambuf.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
