# Five LivingWorld INI block tables, 0x010ED6A0 / 0x010ED784 / 0x010EC9B8 / 0x010ECDC8 / 0x010E8FE8

Measured 2026-12-02 (squad 29) on the census image (2026-11-29, bae96e9c26) with
`reloc_ledger.Image().read()`. All five are the `n` tables their owning TU's
matched body already pushes into `INI::initFromINI` (the files declared
`extern const FieldParse n[];` and forward-declared `struct FieldParse`).

| table VA | size | entries | owner (matched body pushing it) | push site |
|---|---|---|---|---|
| 0x010ED6A0 | 128 B | 7 | `?ParseRegionReinforcementBlock@@YAXPAVINI@@PAX1PBX@Z` 0x003BABE0 | 0x003BABE2 |
| 0x010ED784 | 32 B | 1 | `?ParseEyeTowerPointData@@YAXPAVINI@@PAX1PBX@Z` 0x003BAE20 | 0x003BAE29 |
| 0x010EC9B8 | 304 B | 18 | `?ParseLivingWorldCampaignAct@@YAXPAVINI@@PAX1PBX@Z` 0x003B2BB0 | 0x003B2BB2 |
| 0x010ECDC8 | 64 B | 3 | `?ParseAudioEventBlock@@YAXPAVINI@@PAX1PBX@Z` 0x003B7780 | 0x003B7782 |
| 0x010E8FE8 | 64 B | 3 | `?Rva00365B40@@YAXPAVINI@@PAX1PBX@Z` 0x00365B40 | 0x00365B42 |

Each VA occurs exactly once in the mapped image (an immediate inside that body),
each table is closed by the all-zero 16-byte FieldParse, and no byte past the
terminator is claimed. Every entry is retail's own: keyword pointer, decorated
parser, userData 0, field offset. Nested block parsers are the ledger's `?j_`
ILT names (`?j_00016478`, `?j_0000b960`, `?j_0002d943`, ...), the AsciiString
and integer leaves are the `INI::parse*` statics, and `EndAct` is a bool at
+0xD8 inside the 0x120-byte act record.

Field offsets are cross-checks on the record layouts the same TUs construct:
the 0x24-byte `Rva003BABE0Record` gets RegionName +0x04, the vector +0x08, the
three distance times +0x14/+0x18/+0x1C, the byte pair +0x20/+0x21 and
AutoSummon +0x22 -- i.e. the table's offsets land inside the record and nowhere
else.

29 keyword literals were new to the ledger (each occurs once standalone in the
image except `AutoSummon`, which occurs twice; every pin is at the VA the slot
stores, so the folded COMDAT reproduces retail). Pins are RVAs, slots are VAs.

## Gate

`add_data_match`: 128 B/14 relocs, 32 B/2, 304 B/36, 64 B/6, 64 B/6, all equal
to retail. `./build.sh` on each of the five TUs: `Data rows: OK`, `Functions:
OK` (7/7, 1/1, 1/1, 2/2, 1/1), `DIR32 addresses: OK`.

## What would refute it

A different keyword order, parser, offset or terminator position refutes the
initializer; a second reference to a table VA would split the owner. The
remaining 61 unowned `QBUFieldParse@@B` dir32 tables are the same recipe on
their own owning TUs (`?m_*FieldParseTable@...@2QBUFieldParse@@B` families in
Drawable.cpp, Eva.cpp, the `getters_000.cpp` modules, and the
`?dataFieldParse@?1??buildFieldParse@...` function-scope statics).
