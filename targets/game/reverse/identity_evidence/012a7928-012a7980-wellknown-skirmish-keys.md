# Zero Hour well-known keys at VA 0x012A7928-0x012A7980

Each entry is an 8-byte `const StaticNameKey`: a zero `NameKeyType` cache followed by a name pointer into `.rdata`. Zero Hour's `Common/WellKnownKeys.h` declares all five with `DEFINE_KEY`, and `WorldHeightMap.cpp` instantiates that list under `INSTANTIATE_WELL_KNOWN_KEYS`.

| VA | Datum | Retail bytes | Name |
|---|---|---|---|
| 0x012A7928 | `TheKey_playerIsSkirmish` | `00000000 1cd20701` | 0x0107D21C "playerIsSkirmish" |
| 0x012A7950 | `TheKey_playerStartMoney` | `00000000 78d20701` | 0x0107D278 "playerStartMoney" |
| 0x012A7968 | `TheKey_multiplayerStartIndex` | `00000000 b0d20701` | 0x0107D2B0 "multiplayerStartIndex" |
| 0x012A7970 | `TheKey_skirmishDifficulty` | `00000000 ccd20701` | 0x0107D2CC "skirmishDifficulty" |
| 0x012A7980 | `TheKey_playerIsPreorder` | `00000000 fcd20701` | 0x0107D2FC "playerIsPreorder" |

They sit at the 8-byte stride of the recorded player keys, from `TheKey_playerName` at 0x012A7918 to `TheKey_playerAIType` at 0x012A7988 (see `012a77a8-012ac510-data-identities.md`).

Users: GameLogic 0x00392D00, the side population that `startNewGame` calls through ILT 0x000298E3, passes each address in ECX to the key thunk. The matched `GameLogicDup003865B0.cpp` already reads `TheKey_multiplayerStartIndex`.
