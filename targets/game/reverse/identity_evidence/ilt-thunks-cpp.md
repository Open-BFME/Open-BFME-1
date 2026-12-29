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
| `0x0002FF6D` | 5 | `e9 0e 86 03 00` | `0x00068580` | `?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z` | MASM dump (`Rva0002FF6DStringPresenceThunk.asm`), whose note gave the target as VA `0x00468580` |

## Naming

Each thunk uses the repo's `j_<rva>` ILT naming convention so it never collides
with the target function's real symbol during linking and `abi_view.py` /
`pin_consistency.py` follow the stub through to the target body.

`0x0002FF6D` keeps its existing name `Rva0002FF6DStringPresenceThunk::forward`, because
the matched `TerrainLogic::addWaypoint` calls the thunk by it.
