# The `TheKey_*` StaticNameKey family: shape measured, ledger gate is the wall

squad7, 2026-12-02. Follow-up to
`20261130-pointer-head-static-drop-sweep.md`, item 2 (the "102
`extern const StaticNameKey TheKey_team*` names at 0x012A75D0").

## What the class actually is (measured, not inferred)

Retail's rows are 8 bytes wide and every one of them is

    { NameKeyType m_key = 0 ; const char *m_name -> 0x0107Cxxx }

i.e. the rest key word followed by a pointer at the literal the runtime turns
into a key. Verified by reading retail: 0x012A75D0 is
`00 00 00 00 54 C8 07 01` and 0x0107C854 is `"teamHome"`; 0x012A75D8 is
`00 00 00 00 60 C8 07 01` -> `"teamUnitType1"`, and so on for all 66 names the
dir32 picker finds (16 of the 102 are already rowed or outside the pool).

So the *reconciliation* the pointer-head note asked for is **not** a header job:
a `class StaticNameKey { ... }` spelled per unit is enough, and the exact
spelling that works is

    class StaticNameKey {
    public:
        NameKeyType key() const;                 // 0x00009304, offset 0 only
        operator NameKeyType() const { return key(); }
        NameKeyType m_key; const char *m_name;   // 8 B, retail's width
    };
    extern const StaticNameKey TheKey_teamHome = { (NameKeyType)0, "teamHome" };

`extern` is required: a namespace-scope `const` without it has internal linkage
in C++ and the object then defines no external symbol at all (first measured
refusal: "is not defined once in ....obj").

With that spelling the **bytes match**. `./build.sh <TU>` reports
`Body guard: OK ... {'static_ok': 1}` on
TeamTemplateInfoConstructor.cpp — the guard copies the DIR32 operand and
compares our 8 bytes with retail's, literal included.

## Why it still cannot land

`tools/add_data_match.py` refuses the row at its relocation check:

    ?TheKey_teamHome@@3VStaticNameKey@@B does not verify:
    +0x4: ??_C@_08OGFKLPMO@teamHome?$AA@ has no retail address in the ledgers

`tools/data_rows.py:544-556` requires every `DIR32` target of the row to resolve
to a retail address through `Resolver` (functions.csv / data_rows.csv /
dir32_addresses.csv / symbols.csv). A `??_C@` string-literal COMDAT is in none of
them, and naming it first does not work either:

    add_data_match.py '??_C@_08OGFKLPMO@teamHome?$AA@' 0x0107C854 --size 9 ...
    -> no size is proven for it: ... cannot be named from its TU

So there is no legal pointer spelling today: a literal needs a ledger address
that literals cannot get, and any other spelling (raw 0x0107C854, an
address-spelled `g_Va0107C854` stand-in) would either break the reloc or grow the
address-global hatch by 66 tokens.

## What unblocks it (one of two, both cheap)

1. Teach `data_rows.verify_row` to accept a `??_C@` target the way string-ref
   verification already does: compare the pointed-to retail bytes with the
   literal's bytes and its COFF-name length (`_08` -> 8 chars + NUL) instead of
   demanding a row. That single change is worth 66 rows in 7 units (43 of them
   in TeamTemplateInfoConstructor.cpp alone) and needs no source edit at all —
   the spelling above already produces matching bytes.
2. Or admit literal rows: `add_data_match` needs a proven size for a `??_C@`
   symbol; the length is in its own name, so `--size` could be derived from it
   the way `compiled_size` derives scalars.

Order by gain: TeamTemplateInfoConstructor.cpp 43, Player.cpp 8, GameLogic.cpp 5,
WorldHeightMap.cpp 5, AIPlayer.cpp 3, SidesListWriteTeams.cpp 1,
ParseObjectDataChunk_Thunk.cpp 1, plus the `@@3VStaticNameKey@@A` spelling of
`TheKey_multiplayerIsLocal` (0x012A7978, non-const, same shape).

## The full measured table (66 rows)

Every row below was read out of retail; the key word is 0 in all of them, so the
only per-row work is the literal.

| VA | key word | name literal | literal VA | symbol | declaring unit |
|---|---|---|---|---|---|
| 0X012A75D0 | 0x0 | `teamHome` | 0x0107c854 | `?TheKey_teamHome@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A75D8 | 0x0 | `teamUnitType1` | 0x0107c860 | `?TheKey_teamUnitType1@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A75E0 | 0x0 | `teamUnitMinCount1` | 0x0107c870 | `?TheKey_teamUnitMinCount1@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A75E8 | 0x0 | `teamUnitMaxCount1` | 0x0107c888 | `?TheKey_teamUnitMaxCount1@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A75F0 | 0x0 | `teamUnitType2` | 0x0107c8a0 | `?TheKey_teamUnitType2@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A75F8 | 0x0 | `teamUnitMinCount2` | 0x0107c8b0 | `?TheKey_teamUnitMinCount2@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7600 | 0x0 | `teamUnitMaxCount2` | 0x0107c8c8 | `?TheKey_teamUnitMaxCount2@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7608 | 0x0 | `teamUnitType3` | 0x0107c8e0 | `?TheKey_teamUnitType3@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7610 | 0x0 | `teamUnitMinCount3` | 0x0107c8f0 | `?TheKey_teamUnitMinCount3@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7618 | 0x0 | `teamUnitMaxCount3` | 0x0107c908 | `?TheKey_teamUnitMaxCount3@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7620 | 0x0 | `teamUnitType4` | 0x0107c920 | `?TheKey_teamUnitType4@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7628 | 0x0 | `teamUnitMinCount4` | 0x0107c930 | `?TheKey_teamUnitMinCount4@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7630 | 0x0 | `teamUnitMaxCount4` | 0x0107c948 | `?TheKey_teamUnitMaxCount4@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7638 | 0x0 | `teamUnitType5` | 0x0107c960 | `?TheKey_teamUnitType5@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7640 | 0x0 | `teamUnitMinCount5` | 0x0107c970 | `?TheKey_teamUnitMinCount5@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7648 | 0x0 | `teamUnitMaxCount5` | 0x0107c988 | `?TheKey_teamUnitMaxCount5@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7650 | 0x0 | `teamUnitType6` | 0x0107c9a0 | `?TheKey_teamUnitType6@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7658 | 0x0 | `teamUnitMinCount6` | 0x0107c9b0 | `?TheKey_teamUnitMinCount6@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7660 | 0x0 | `teamUnitMaxCount6` | 0x0107c9c8 | `?TheKey_teamUnitMaxCount6@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7668 | 0x0 | `teamUnitType7` | 0x0107c9e0 | `?TheKey_teamUnitType7@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7670 | 0x0 | `teamUnitMinCount7` | 0x0107c9f0 | `?TheKey_teamUnitMinCount7@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7678 | 0x0 | `teamUnitMaxCount7` | 0x0107ca08 | `?TheKey_teamUnitMaxCount7@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7680 | 0x0 | `teamOnCreateScript` | 0x0107ca20 | `?TheKey_teamOnCreateScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A7688 | 0x0 | `teamOnIdleScript` | 0x0107ca38 | `?TheKey_teamOnIdleScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A7690 | 0x0 | `teamEventsList` | 0x0107ca4c | `?TheKey_teamEventsList@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7698 | 0x0 | `teamInitialIdleSeconds` | 0x0107ca60 | `?TheKey_teamInitialIdleSeconds@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76A0 | 0x0 | `teamOnUnitDestroyedScript` | 0x0107ca7c | `?TheKey_teamOnUnitDestroyedScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A76A8 | 0x0 | `teamOnDestroyedScript` | 0x0107ca9c | `?TheKey_teamOnDestroyedScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A76B0 | 0x0 | `teamDestroyedThreshold` | 0x0107cab8 | `?TheKey_teamDestroyedThreshold@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76B8 | 0x0 | `teamEnemySightedScript` | 0x0107cad4 | `?TheKey_teamEnemySightedScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A76C0 | 0x0 | `teamAllClearScript` | 0x0107caf0 | `?TheKey_teamAllClearScript@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A76C8 | 0x0 | `teamAutoReinforce` | 0x0107cb08 | `?TheKey_teamAutoReinforce@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76D0 | 0x0 | `teamIsAIRecruitable` | 0x0107cb20 | `?TheKey_teamIsAIRecruitable@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76D8 | 0x0 | `teamIsBaseDefense` | 0x0107cb38 | `?TheKey_teamIsBaseDefense@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76E0 | 0x0 | `teamIsPerimeterDefense` | 0x0107cb50 | `?TheKey_teamIsPerimeterDefense@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76E8 | 0x0 | `teamAggressiveness` | 0x0107cb6c | `?TheKey_teamAggressiveness@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76F0 | 0x0 | `teamTransportsReturn` | 0x0107cb84 | `?TheKey_teamTransportsReturn@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A76F8 | 0x0 | `teamAvoidThreats` | 0x0107cba0 | `?TheKey_teamAvoidThreats@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7700 | 0x0 | `teamAttackCommonTarget` | 0x0107cbb4 | `?TheKey_teamAttackCommonTarget@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7708 | 0x0 | `teamMaxInstances` | 0x0107cbd0 | `?TheKey_teamMaxInstances@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7718 | 0x0 | `teamProductionCondition` | 0x0107cbf8 | `?TheKey_teamProductionCondition@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A7720 | 0x0 | `teamProductionPriority` | 0x0107cc14 | `?TheKey_teamProductionPriority@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7728 | 0x0 | `teamProductionPrioritySuccessIncrease` | 0x0107cc30 | `?TheKey_teamProductionPrioritySuccessIncrease@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7730 | 0x0 | `teamProductionPriorityFailureDecrease` | 0x0107cc60 | `?TheKey_teamProductionPriorityFailureDecrease@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7738 | 0x0 | `teamTransport` | 0x0107cc90 | `?TheKey_teamTransport@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7740 | 0x0 | `teamReinforcementOrigin` | 0x0107cca0 | `?TheKey_teamReinforcementOrigin@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7748 | 0x0 | `teamStartsFull` | 0x0107ccbc | `?TheKey_teamStartsFull@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7750 | 0x0 | `teamTransportsExit` | 0x0107ccd0 | `?TheKey_teamTransportsExit@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7758 | 0x0 | `teamVeterancy` | 0x0107cce8 | `?TheKey_teamVeterancy@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7760 | 0x0 | `teamExecutesActionsOnCreate` | 0x0107ccf8 | `?TheKey_teamExecutesActionsOnCreate@@3VStaticNameKey@@B` | TeamTemplateInfoConstructor.cpp |
| 0X012A7768 | 0x0 | `teamGenericScriptHook` | 0x0107cd1c | `?TheKey_teamGenericScriptHook@@3VStaticNameKey@@B` | Player.cpp |
| 0X012A7770 | 0x0 | `teamLibraryMapName` | 0x0107cd38 | `?TheKey_teamLibraryMapName@@3VStaticNameKey@@B` | SidesListWriteTeams.cpp |
| 0X012A7778 | 0x0 | `originalOwner` | 0x0107cd50 | `?TheKey_originalOwner@@3VStaticNameKey@@B` | GameLogic.cpp |
| 0X012A7780 | 0x0 | `lightHeightAboveTerrain` | 0x0107cd60 | `?TheKey_lightHeightAboveTerrain@@3VStaticNameKey@@B` | WorldHeightMap.cpp |
| 0X012A77A8 | 0x0 | `waypointName` | 0x0107cdd4 | `?TheKey_waypointName@@3VStaticNameKey@@B` | WorldHeightMap.cpp |
| 0X012A77B0 | 0x0 | `waypointID` | 0x0107cde4 | `?TheKey_waypointID@@3VStaticNameKey@@B` | ParseObjectDataChunk_Thunk.cpp |
| 0X012A77E8 | 0x0 | `objectName` | 0x0107ce84 | `?TheKey_objectName@@3VStaticNameKey@@B` | AIPlayer.cpp |
| 0X012A77F8 | 0x0 | `objectInitialHealth` | 0x0107cea8 | `?TheKey_objectInitialHealth@@3VStaticNameKey@@B` | AIPlayer.cpp |
| 0X012A7820 | 0x0 | `objectUnsellable` | 0x0107cf18 | `?TheKey_objectUnsellable@@3VStaticNameKey@@B` | AIPlayer.cpp |
| 0X012A78A0 | 0x0 | `scorchType` | 0x0107d068 | `?TheKey_scorchType@@3VStaticNameKey@@B` | WorldHeightMap.cpp |
| 0X012A78C0 | 0x0 | `uniqueID` | 0x0107d0bc | `?TheKey_uniqueID@@3VStaticNameKey@@B` | WorldHeightMap.cpp |
| 0X012A7958 | 0x0 | `playerColor` | 0x0107d28c | `?TheKey_playerColor@@3VStaticNameKey@@B` | GameLogic.cpp |
| 0X012A7960 | 0x0 | `playerNightColor` | 0x0107d29c | `?TheKey_playerNightColor@@3VStaticNameKey@@B` | GameLogic.cpp |
| 0X012A7978 | 0x0 | `multiplayerIsLocal` | 0x0107d2e4 | `?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A` | GameLogic.cpp |
| 0X012A7998 | 0x0 | `weather` | 0x0107d338 | `?TheKey_weather@@3VStaticNameKey@@B` | WorldHeightMap.cpp |
| 0X012A7A00 | 0x0 | `InitialCameraPosition` | 0x0107d45c | `?TheKey_InitialCameraPosition@@3VStaticNameKey@@B` | GameLogic.cpp |

## Reproduce

    # 1. spell the class and one key as above in the declaring unit
    ./build.sh game/GameEngine/Source/Common/RTS/TeamTemplateInfoConstructor.cpp
    #    -> Body guard: OK, static_ok: 1  (bytes match)
    python3 tools/add_data_match.py '?TheKey_teamHome@@3VStaticNameKey@@B' \
        0x012A75D0 --va --model <m> --evidence "<your evidence>" \
        game/GameEngine/Source/Common/RTS/TeamTemplateInfoConstructor.cpp
    #    -> +0x4: ??_C@_08OGFKLPMO@teamHome?$AA@ has no retail address in the ledgers

Blocked, not disproven: the reconstruction is byte-exact; only the ledger's
relocation rule stands in the way.

blocker=identity/literal-reloc-needs-ledger-address; t=25; model=deepseek-v4-1-flash

## Resolved: the ledger rule (landed as ee82bb15c0)

`tools/data_rows.py` now checks a `??_C@` string-literal relocation target by its
CONTENT (`LITERAL_PREFIX = "??_C@"`, helper `string_literal()`): the object's own
bytes from that COMDAT section, NUL-terminated, relocation-free, must equal the
retail bytes at the address retail's pointer holds, in a retail data section. The
exemption is the `??_C@` prefix alone, nothing else; a literal that also carries a
pinned ledger address keeps the stricter address check. `Verifier-Change: squared`
covered the change, and `tools/tests/test_data_rows.py` pins five behaviours
(accepted literal, wrong retail bytes, pointer into .text, the unchanged refusal
for the same bytes under an ordinary name, pinned literal keeps the address
check). So a row whose operand is an unnamed `??_C@` literal is now verifiable as
written - no per-row exemption, no address invented.

Ownership correction while landing the family: Zero Hour's
`Common/WellKnownKeys.h` has all 63 of the 66 keys, and `WorldHeightMap.cpp`
already instantiated them through `INSTANTIATE_WELL_KNOWN_KEYS`. The 51+15
`extern const StaticNameKey K = {0, "K"};` pairs that other workers had added to
`TeamTemplateInfoConstructor.cpp` were therefore a SECOND plain external of the
same names in `.rdata` (51 LNK2005 pairs, wrong section); the family belongs to
`WorldHeightMap.cpp` (`.data`, `0xC0300040`, 8 bytes = retail). Only three keys
are BFME-only - `teamEventsList` 0x012A7690, `teamInitialIdleSeconds`
0x012A7698, `teamLibraryMapName` 0x012A7770 - and they are DEFINE_KEY-spelled in
that unit beside `alignToTerrain`/`objectPrototypeScale`.
`?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A` 0x012A7978 is the one non-const
member (retail decorates it `@@A`); it is defined in `PlayerListNewGame.cpp`.
All 66 rows are measured and written locally; their commit is blocked only by the
publish gate below.

## The publish gate is 15-27 minutes for this family (measured)

A push whose range adds or moves rows owned by `WorldHeightMap.cpp` costs 15-27
minutes of pre-push gate, and it is all one thing: `data_rows.verify` byte-checks
EVERY row the edited unit owns (146 data rows), and each row's size is proven by
compiling a fresh sizeof probe TU that `#include`s that unit
(`tools/data_rows.py:compiled_size` derives the probe name from
`crc32(source+symbol)`, unlinks any existing object and recompiles - nothing is
reused across rows or runs). Under fleet load one probe costs 6-11 s, so 146 rows
= ~20 min. The built `WorldHeightMap.obj` was already current during the runs;
the probes were the whole cost (measured: one orphaned gate compiled 134 probes
in 17 min, ~5.3/min).

Consequence, measured over an hour: the hook needs the advertised master tip to
stay unchanged for that entire window, while ten workers move master every 1-6
minutes. Four full gates (14 min each) were thrown away as non-fast-forward. A
tools-only commit from the same branch lands first try in ~70 s, because its
selector list is empty - the difference is entirely the row probes.

Recommended fix (not in this commit; it needs a full gate, so it is a fleet
decision): move the key instantiations out of `WorldHeightMap.cpp` into a small
dedicated unit, exactly as Zero Hour keeps `Common/WellKnownKeys.cpp` -
`#define INSTANTIATE_WELL_KNOWN_KEYS`, include the header, and keep the 21
BFME-only `DEFINE_KEY` spellings there. Probes would then include a ~20-line TU
instead of a 6,000-line one (~0.5 s/row), and any future key row would land
inside a two-minute gate. Second, smaller lever: let `compiled_size` keep its
probe object when the probe TU and the source's deps sidecar are unchanged, the
way `build.py` reuses compile receipts.

blocker=publish-gate-cost (146 probes x 6-11 s vs a moving master); t=90; model=deepseek-v4-1-flash

## Next batch: 67 measured, unrowed members of the same array

Both lists below come from one contiguous 146-record scan of
`0x012A75B8..0x012A7A40`, where each record is `{0, <ptr>}` and `<ptr>` points at
a NUL-terminated literal in `.rdata` that names the key. 79 records already have
rows; these 52 are Zero Hour `DEFINE_KEY` names that
`INSTANTIATE_WELL_KNOWN_KEYS` already emits in `WorldHeightMap.cpp`, so they need
NO source edit and each is one `add_data_match.py` call:

```
python3 tools/add_data_match.py '?TheKey_<name>@@3VStaticNameKey@@B' 0x<va> --va \
    --model deepseek-v4-1-flash --evidence "retail 0x<va> = {0, 0x<litva> \"<name>\"}: ..." \
    game/GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp
```

| VA | literal | literal VA |
| --- | --- | --- |
| 0x012A7710 | `teamDescription` | 0x0107CBE4 |
| 0x012A7788 | `lightOuterRadius` | 0x0107CD7C |
| 0x012A7790 | `lightInnerRadius` | 0x0107CD90 |
| 0x012A7798 | `lightAmbientColor` | 0x0107CDA4 |
| 0x012A77A0 | `lightDiffuseColor` | 0x0107CDBC |
| 0x012A77B8 | `waypointPathLabel1` | 0x0107CDF4 |
| 0x012A77C0 | `waypointPathLabel2` | 0x0107CE0C |
| 0x012A77C8 | `waypointPathLabel3` | 0x0107CE24 |
| 0x012A77D0 | `waypointPathBiDirectional` | 0x0107CE3C |
| 0x012A77F0 | `exportWithScript` | 0x0107CE94 |
| 0x012A7808 | `objectMaxHPs` | 0x0107CEDC |
| 0x012A7810 | `objectEnabled` | 0x0107CEEC |
| 0x012A7818 | `objectIndestructible` | 0x0107CEFC |
| 0x012A7828 | `objectTargetable` | 0x0107CF2C |
| 0x012A7840 | `objectPowered` | 0x0107CF64 |
| 0x012A7850 | `objectAggressiveness` | 0x0107CF88 |
| 0x012A7858 | `objectVisualRange` | 0x0107CFA4 |
| 0x012A7860 | `objectShroudClearingDistance` | 0x0107CFBC |
| 0x012A7868 | `objectGroupNumber` | 0x0107CFE0 |
| 0x012A7870 | `objectRecruitableAI` | 0x0107CFF8 |
| 0x012A7878 | `objectSelectable` | 0x0107D010 |
| 0x012A7880 | `objectVeterancy` | 0x0107D024 |
| 0x012A7888 | `objectTime` | 0x0107D038 |
| 0x012A7890 | `objectWeather` | 0x0107D048 |
| 0x012A7898 | `objectRadius` | 0x0107D058 |
| 0x012A78A8 | `objectStoppingDistance` | 0x0107D078 |
| 0x012A78B0 | `objectLayer` | 0x0107D094 |
| 0x012A78B8 | `objectGrantUpgrade` | 0x0107D0A4 |
| 0x012A78C8 | `objectSoundAmbient` | 0x0107D0C8 |
| 0x012A78D0 | `objectSoundAmbientCustomized` | 0x0107D0E0 |
| 0x012A78D8 | `objectSoundAmbientEnabled` | 0x0107D104 |
| 0x012A78E0 | `objectSoundAmbientLooping` | 0x0107D124 |
| 0x012A78E8 | `objectSoundAmbientMinVolume` | 0x0107D144 |
| 0x012A78F0 | `objectSoundAmbientVolume` | 0x0107D168 |
| 0x012A78F8 | `objectSoundAmbientMinRange` | 0x0107D188 |
| 0x012A7900 | `objectSoundAmbientMaxRange` | 0x0107D1A8 |
| 0x012A7908 | `objectSoundAmbientPriority` | 0x0107D1C8 |
| 0x012A7928 | `playerIsSkirmish` | 0x0107D21C |
| 0x012A7950 | `playerStartMoney` | 0x0107D278 |
| 0x012A7968 | `multiplayerStartIndex` | 0x0107D2B0 |
| 0x012A7970 | `skirmishDifficulty` | 0x0107D2CC |
| 0x012A7980 | `playerIsPreorder` | 0x0107D2FC |
| 0x012A79A0 | `mapName` | 0x0107D344 |
| 0x012A79B0 | `compression` | 0x0107D364 |
| 0x012A7A08 | `Player_1_Start` | 0x0107D478 |
| 0x012A7A10 | `Player_2_Start` | 0x0107D48C |
| 0x012A7A18 | `Player_3_Start` | 0x0107D4A0 |
| 0x012A7A20 | `Player_4_Start` | 0x0107D4B4 |
| 0x012A7A28 | `Player_5_Start` | 0x0107D4C8 |
| 0x012A7A30 | `Player_6_Start` | 0x0107D4DC |
| 0x012A7A38 | `Player_7_Start` | 0x0107D4F0 |
| 0x012A7A40 | `Player_8_Start` | 0x0107D504 |

The remaining 15 are BFME-only (absent from Zero Hour's header), so they need a
`extern const StaticNameKey TheKey_X;` + `const StaticNameKey
TheKey_X("X");` pair in the same BFME-only block of `WorldHeightMap.cpp`
(beside `alignToTerrain`/`objectPrototypeScale`) before their rows verify:

| VA | literal | literal VA |
| --- | --- | --- |
| 0x012A77D8 | `waypointType` | 0x0107CE5C |
| 0x012A77E0 | `waypointTypeOption` | 0x0107CE6C |
| 0x012A7830 | `objectIsABase` | 0x0107CF40 |
| 0x012A7838 | `objectBaseName` | 0x0107CF50 |
| 0x012A7848 | `objectEventsList` | 0x0107CF74 |
| 0x012A7990 | `playerFactionIcon` | 0x0107D320 |
| 0x012A79A8 | `mapDescription` | 0x0107D350 |
| 0x012A79B8 | `cameraMinHeight` | 0x0107D374 |
| 0x012A79C0 | `cameraMaxHeight` | 0x0107D388 |
| 0x012A79C8 | `cameraPitchAngle` | 0x0107D39C |
| 0x012A79D8 | `cameraScrollSpeedScalar` | 0x0107D3C4 |
| 0x012A79E0 | `cameraMapHeightSmoothnessScalar` | 0x0107D3E0 |
| 0x012A79E8 | `isScenarioMultiplayer` | 0x0107D408 |
| 0x012A79F0 | `cameraGroundMinHeight` | 0x0107D424 |
| 0x012A79F8 | `cameraGroundMaxHeight` | 0x0107D440 |

Land them in batches; see the publish-gate section above for why each push that
touches a `WorldHeightMap.cpp` row costs 15-27 minutes of gate.

