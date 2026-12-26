# GameStateMap: constructor 0x001129B0, destructor 0x00113200

## Measured in BFME 1

`tools/ilt_oracle.py check`:

| Name | RVA | Verdict |
|---|---|---|
| `??0GameStateMap@@QAE@XZ` | 0x001129B0 | CONFIRMED, p 7.8e-4 |
| `??1GameStateMap@@UAE@XZ` | 0x00113200 | CONFIRMED, p 6.5e-4 |
| `??_GGameStateMap@@UAEPAXI@Z` | 0x00113960 | CONFIRMED, p 2.0e-3 |
| `??0BfmeOwnCE@@QAE@XZ` | 0x001129B0 | CONTRADICTED |
| `??1BfmeOwnCE@@UAE@XZ` | 0x00113200 | CONTRADICTED |

- `GameEngine::init` (0x00079060) allocates 12 bytes, calls 0x001129B0 and
  registers the object as "TheGameStateMap".
- The constructor stores tables 0x01089644 (at +0) and 0x01089630 (at +8). Slots
  1, 4 and 5 of the first reach GameStateMap's matched init, reset and update;
  slot 3 of the second reaches its matched DoXfer.
- The destructor stores the same two tables and calls 0x00112FF0, the matched
  `clearScratchPadMaps`, as Zero Hour's destructor does.

## Still under the placeholder BfmeOwnCE

The destructor and deleting destructor keep `BfmeOwnCE`, and so do the recorded
table names. Renaming them needs data rows for the two tables, and
`add_data_match.py` refuses a table whose slot 0 is the weak `??_E` alias. Storing
the recorded names by hand puts the second store after the EH-state write
(10 bytes differ, first at +0x26); the compiler's own store precedes it.

The other constructor of this shape, 0x00694E00, is AudioManager's: the thunk table
confirms `??0AudioManager@@QAE@XZ` there (p 8.5e-4) and `??1AudioManager@@UAE@XZ` at
0x00694E30 (p 5.9e-4). It keeps its address-derived name until the Miles units that
share the class are renamed with it.
