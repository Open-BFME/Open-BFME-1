# 0x0038F7B0: why the landing uses recorded placeholder names

The bank used descriptive guesses for three types and globals. The landed unit uses the names the ledgers already record, because the scoped gate resolves relocations by name:

| Bank name | Landed name | Ledger record |
|---|---|---|
| `FirstUpdateSubsystem` | `Rva0134FAA0` | data row `?Rva0134FAA0@@3PAVRva009EB960@@A` at VA 0x0134FAA0 (W3DDisplayInit_Bfme.cpp), shared by its other matched readers |
| `Subsystem` | `Rva009EB960` | that pointer's pointee type, per the same data row |
| `ObjectMapPair` | `Gen_t_0038eb40_p8cd` | element type of the matched `?push_back@?$vector@UGen_t_0038eb40_p8cd@@...` row at 0x0038EB40, which this body calls |

No evidence names the global, the class or the pair, so the guesses carried no proof. The recorded names are what the linker must bind to.
