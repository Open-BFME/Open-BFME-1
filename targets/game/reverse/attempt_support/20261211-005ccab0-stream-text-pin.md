# 0x005CCAB0 ?writeINI@ParticleSystemTemplate — landed through an existing pin

2026-12-11, wave 10 lane B, model=deepseek-v4-1-flash-1017, t=20min.
Row: `0x005CCAB0` 1568 B, `game/GameEngine/Source/GameClient/System/FXParticleSystem/ParticleSystemTemplateWriteINI.cpp`.

## What the five earlier verdicts had wrong

The bank was already byte-exact, and the block was recorded as
`callee/external-stlport-ownership`: an unresolved call to
`?str@?$basic_ostringstream@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBE?AV?$basic_string@...@XZ`,
an STLport member with no ledger row, and no gate-writer that can add a plain
`symbols.csv` pin (`import_binding.py` owns `__imp_` pins, `name_lane`/`ilt_repair`
own names). Read as "one name must own two bodies", it looked unlandable.

It is not. Retail reaches the stream text through **ILT 0x0001CA26**, and
`symbols.csv` already pins that thunk as
`?getText@Rva005CB9F0StreamText@@QAE?AV?$basic_string...XZ` with `route=0x005CB9F0`
(the CW-observable body at 0x005CB9F0 is the 30-byte sret getter, not the
`?winGetText@GameWindow` identity that pin was once read as).

So the call can be spelled through the *existing* pin:

```cpp
class Rva005CB9F0StreamText { public: std::string getText(); };
...
writeStreamText(file, reinterpret_cast<Rva005CB9F0StreamText *>(&stream)->getText());
```

probe: 1568/1568 B, 83 relocations, EXACT; `add_match` then resolves the call
through the pin and the row verifies (string-ref, constant-ref, DIR32 and body
guard all OK). No new pin, no gate relaxation.

The same accessor spelling is already used by the module `writeINI` bodies in
`fx_particle_system_bulk.cpp`, so this is the family's established shape, not a
new trick.

## The bank's two externs are ledger rows now

- `extern const char *const g_rva01110208Names[]` (and the 1180/11B0 siblings)
  = `?g_rva01110208Names@@3QBQBDB` etc. in `data_rows.csv`, matched in
  `Rva00D10180.cpp`.
- `BfmeZeroRange` = `?g_rva01075350@@3MB` at `0x01075350`, the float retail
  `fcomp`s here (`dis_retail.py` labels it `g_bfmeDefaultBR`), matched data row.
  `extern const float` with that spelling mangles to the row's symbol, so the
  bank needed this rename, not a new pin.

## Traps for the next agent

- The **preferred stash did not compile**. `targets/game/reverse/attempts/0x005ccab0.cpp`
  was the 0d6c7dab variant (9716 B) and dies at line 4 with `C2653
  'ParticleSystemTemplate' : is not a class or namespace name` — it declares no
  TU. The body that works is `attempt_history/.../f545a7fe....json` (8316 B).
  Any "resume from the preferred stash" pass on this row started from a broken
  file.
- A second exact candidate, `83042e64` (8734 B, local name arrays), is the older
  shape; prefer f545a7fe with the canonical extern tables.
- `name_regression.py` reports a **false** `if -> Rva005EE070WriteIndentedLine`
  pair for this conversion. The 0d6c7dab bank spells the Priority/Shader/Type
  blocks as `if (...) u1Call_005C7110(...)`, which difflib aligns against the
  neighbouring `Rva005EE070WriteIndentedLine(...)` call of the converted body.
  No entity was renamed: the converted source keeps every call name the bank
  used. Documented in `targets/game/reverse/name_corrections.json`.

## Same-shape leads this unlocks

Retail bodies that call an STLport stream/string member through an already
pinned ILT are not blocked by that member's missing row. Check
`symbols.csv` for a pin whose `route=` names the body the call lands on before
banking a row as `callee/external-stlport-ownership`:
`0x0078E570` `drawBorder` and `0x0078E7xx`'s `winGetText` family were recorded
as blocked on the same misunderstanding.
