# Three free-standing FieldParse tables their builders push

Three `?g_XXXXXXXX@@3QBUFieldParse@@B`-named tables (address-derived names, no
class member to reach) that a matched body in the same TU hands to
`INI::initFromINI` or appends through `MultiIniFieldParse::add`. Each VA occurs
exactly once in the retail image and the occurrence is that body's argument, so
the owner is the TU.

| VA | size | symbol | owner TU | push site |
| --- | --- | --- | --- | --- |
| 0x01084130 | 32 B | `?g_01084130@@3QBUFieldParse@@B` | `Common/LibraryMapConstructor.cpp` | `LibraryMap::LibraryMap` 0x000DEEC0 |
| 0x0108B0D0 | 192 B | `?g_bfme5FieldsB@@3QBUFieldParse@@B` | `Common/Bfme5FieldParseTables.cpp` | `bfme5BuildFieldParseA` 0x00122F40 |
| 0x010CBE88 | 64 B | `?g_bfme5FieldsD@@3QBUFieldParse@@B` | `Common/Bfme5FieldParseTables.cpp` | `bfme5BuildFieldParseB` 0x002D3270 |

Contents read out of `.rdata` (keyword, decorated parser, userData, offset),
each closed by the all-zero 16-byte terminator:

```
0x01084130  LibraryMap  ?j_0003d834@@YAXXZ                        +0x0
            (one keyword: the name the ctor appends at +0x4)

0x0108B0D0  SpawnNumber          parseInt                       +0x8
            SpawnReplaceDelay    ?j_000324de (parseDurationUnsignedInt stub) +0xC
            OneShot              parseBool                      +0x14
            CanReclaimOrphans    parseBool                      +0x15
            AggregateHealth      parseBool                      +0x16
            ExitByBudding        parseBool                      +0x17
            SpawnTemplateName    parseAsciiStringVectorAppend   +0x20
            SpawnedRequireSpawner parseBool                     +0x18
            PropagateDamageTypesToSlavesWhenExisting ?j_0001096f +0x1C
            InitialBurst         parseInt                       +0x10
            RespectCommandLimit  parseBool                      +0x19

0x010CBE88  SoundToPlay   ?j_00018e7b@@YAXXZ  +0x8
            KillAfterMS   ?j_000324de@@YAXXZ   +0xC
            KillOnDeath   parseInt/parseBool (parseBool) +0x10
```

The `?j_` spellings are ILT stubs stored directly in the slots (0x0003D834,
0x000324DE -> `?parseDurationUnsignedInt@INI`, 0x00018E7B, 0x0001096F); the
resolver follows an `E9` stub to the named target, so they stay as-is.

Fifteen keyword literals were new and every one occurs exactly once standalone in
the image, most of them grouped immediately in front of the table that stores
them (`LibraryMap` 0x01084120; `InitialBurst` 0x0108AFE4, `RespectCommandLimit`
0x0108AFCC, `SpawnedRequireSpawner` 0x0108B028, `SpawnTemplateName` 0x0108B044,
`ExitByBudding` 0x0108B05C, `AggregateHealth` 0x0108B06C, `CanReclaimOrphans`
0x0108B080, `OneShot` 0x0108B098, `SpawnReplaceDelay` 0x0108B0A4, `SpawnNumber`
0x0108B0BC; `PropagateDamageTypesToSlavesWhenExisting` 0x0108AFF4; `KillOnDeath`
0x010CBE58, `KillAfterMS` 0x010CBE68, `SoundToPlay` 0x010CBE78).

All three rows are byte-equal to retail under `add_data_match.py` (2, 22 and 6
relocations on target) and `./build.sh` is green on both TUs (Functions 1/1 and
2/2; DIR32 OK).
