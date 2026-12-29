# ILT Jump Thunks Recovered as C++ (`RvaIltThunks.cpp`)

## Scope and boundary evidence

Each row below is a 5-byte incremental-link table (ILT) thunk (`E9 rel32`) in
retail `game.dat`. Each thunk is bounded on both sides by adjacent 5-byte ILT
entries and jumps directly to an already-matched C++ function in
`targets/game/reverse/functions.csv`.

## Retail byte & target table

| Thunk RVA | Size | Retail bytes | Target RVA | Matched target symbol (`functions.csv`) | Previous status |
| --- | ---: | --- | --- | --- | --- |
| `0x00010F1E` | 5 | `e9 9d 1a 13 00` | `0x001429C0` | `?insert_unique@?$_Rb_tree@$$CBV?$BitFlags@$0BB@@@...` | `__declspec(naked) _emit` lifts (`STLWeaponTemplateSetBitFlagsInsertUniqueThunk.cpp`, `SparseMatchFinderBitFlagsTreeInsertUniqueThunk.cpp`) |
| `0x00036F11` | 5 | `e9 fa 7b 73 00` | `0x0076EB10` | `?rva0076EB10@Rva0076EB50@@QAEHXZ` | unclaimed |
| `0x0000DAFD` | 5 | `e9 7e 05 63 00` | `0x0063E080` | `??0GameSpyBuddyMessageQueue@@QAE@XZ` | `__declspec(naked) _emit` lift under the wrong name `??0GameResultsQueue@@QAE@XZ` (`GameResultsQueueCtorThunk.cpp`) |
| `0x0002FF6D` | 5 | `e9 0e 86 03 00` | `0x00068580` | `?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z` | MASM dump (`Rva0002FF6DStringPresenceThunk.asm`), whose note gave the target as VA `0x00468580` |

## Naming

Each thunk uses the repo's `j_<rva>` ILT naming convention so it never collides
with the target function's real symbol during linking and `abi_view.py` /
`pin_consistency.py` follow the stub through to the target body.

`0x0002FF6D` keeps its existing name `Rva0002FF6DStringPresenceThunk::forward`, because
the matched `TerrainLogic::addWaypoint` calls the thunk by it.

## `0x0000DAFD` and the buddy queue factory

The thunk at `0x0000DAFD` (`e9 7e 05 63 00`) jumps to `0x0063E080`, the matched
`??0GameSpyBuddyMessageQueue@@QAE@XZ`, which installs vtable `0x01118E70`. Its only
matched caller is the 86-byte factory at `0x0063E240`: it allocates 0x74 bytes and
constructs through the thunk. `SetUpGameSpy` (`0x006377D0`) is that factory's sole
caller and stores the result in `TheGameSpyBuddyMessageQueue`.

So `0x0063E240` is `GameSpyBuddyMessageQueueInterface::createNewMessageQueue`. EA's body
in `BuddyThread.cpp` compiles to it exactly. It had been matched from
`GameResultsInterface::createNewGameResultsInterface` through an `object-symbol=` alias,
and that made the thunk look like `GameResultsQueue`'s constructor.

The real results factory is `0x006426E0`: it allocates 0x80 bytes and constructs through
`0x0002A572` -> `0x00642300`, which installs vtable `0x01119380`. The cleanup funclet
`0x00C419C0` belongs to `0x0063E240` and moved with it.
