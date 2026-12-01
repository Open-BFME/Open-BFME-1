# Four q4Fields tables: the empty contributor and three duration blocks

Four `FieldParse` tables in `Common/Ini/Q4IniMultiFieldParse.cpp`, each the
argument of the `fields.add()` call in the callback of the same name. Each VA
occurs exactly once in the retail image and the occurrence is that `add()`
argument, so the table belongs to this TU.

| VA | size | symbol | callback | contents |
| --- | --- | --- | --- | --- |
| 0x010CECE0 | 16 B | `?q4Fields002DCC80@@3QBUFieldParse@@B` | `?Rva002DCC80` (0x002DCC80) | terminator only |
| 0x010CE954 | 48 B | `?q4Fields002DAD80@@3QBUFieldParse@@B` | `?Rva002DAD80` (0x002DAD80) | WeaponTemplateName +0x60, Duration +0x5C |
| 0x010CEFF8 | 80 B | `?q4Fields002DDCE0@@3QBUFieldParse@@B` | `?Rva002DDCE0` (0x002DDCE0) | Radius +0x58, Duration +0x5C, DamageArc +0x60, ParalyzeFX +0x64 |
| 0x010CF234 | 48 B | `?q4Fields002DEC40@@3QBUFieldParse@@B` | `?Rva002DEC40` (0x002DEC40) | ModelConditionNames +0x58, ModelConditionDuration +0x64 |

0x010CECE0 is worth its own line in the record: Rva002DCC80 chains this table
onto the shared base table and it holds *only* the all-zero 16-byte terminator,
so that callback contributes no keyword at all. The row is 16 B with zero
relocations and byte-equal to retail.

The other three tables use three ledger-named parsers (`parseReal`,
`parseAngleReal`, `parseAsciiString`, `parseAsciiStringVector`) and two ILT
stubs stored directly in the slots: 0x000324DE, whose `E9` forwards to
`?parseDurationUnsignedInt@INI`, and 0x00004B47, the ParalyzeFX parser. The
resolver follows an `E9` stub to its named target, so the stub spellings are what
the tables name.

Five keyword literals were new and each occurs exactly once standalone in the
image, immediately in front of the table that stores it: `DamageArc` VA
0x010CE854, `WeaponTemplateName` VA 0x010CE93C, `ParalyzeFX` VA 0x010CEFE8,
`ModelConditionDuration` VA 0x010CF200 and `ModelConditionNames` VA 0x010CF21C.
`Radius` and `Duration` were already pinned by the earlier tables in this TU.

All four rows are byte-equal to retail under `add_data_match.py` (0, 4, 8 and 4
relocations on target) and `./build.sh` is green on the TU: 11 of 11 functions
matched, 5 data rows verified, DIR32 addresses OK.

## Left alone in the same file

`?q4Fields002DA6F0@@3QBUFieldParse@@B` (0x010CE860, 80 B) and
`?q4Fields002DC7B0@@3QBUFieldParse@@B` (0x010CEA68, 208 B) parse correctly but
store `DamageFXType`/`DamageType`/`DeathType` userData words that are data
addresses (0x012B33E0, 0x012B3510, 0x012B3558, 0x012B35B8) inside the shared
EnumNameTable pool another worker is actively extending. Naming them needs that
lane's rows, and a literal is refused by `tools/link_debt.py`, so both stay
unrowed until the pool names exist.
