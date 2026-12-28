# ILT Jump Thunks Recovered as C++ (`RvaIltThunks.cpp`)

## Scope and boundary evidence

Each row below is a 5-byte incremental-link table (ILT) thunk (`E9 rel32`) in
retail `game.dat` (`0x0001F7F3`–`0x000376CD`). Each thunk is bounded on both
sides by adjacent 5-byte ILT entries and jumps directly to an already-matched
C++ function in `targets/game/reverse/functions.csv`.

Six of the rows previously lived in `game/gen_asm/d_0001466e.asm` as raw
`gen-dump` entries; `0x00036F11` sat unclaimed between `0x00036F0C` and
`0x00036F16`.

## Retail byte & target table

| Thunk RVA | Size | Retail bytes | Target RVA | Matched target symbol (`functions.csv`) | Previous status |
| --- | ---: | --- | --- | --- | --- |
| `0x0001F7F3` | 5 | `e9 a8 5b 1d 00` | `0x001F53A0` | `??0BridgeBehaviorModuleData@@QAE@XZ` | `game/gen_asm/d_0001466e.asm` |
| `0x000282D6` | 5 | `e9 85 11 34 00` | `0x00369460` | `?getAttributeModifierBonus@AttributeModifierPoolUpdate@@QAE_NHPAM@Z` | `game/gen_asm/d_0001466e.asm` |
| `0x0002B062` | 5 | `e9 c9 9a 2a 00` | `0x002D4B30` | `??0CostModifierUpgradeModuleData@@QAE@XZ` | `game/gen_asm/d_0001466e.asm` |
| `0x0002F6FD` | 5 | `e9 be 77 69 00` | `0x006C6EC0` | `?query@Gen006C6EC0Terrain@@QAE_NMM@Z` | `game/gen_asm/d_0001466e.asm` |
| `0x0002FF6D` | 5 | `e9 0e 86 03 00` | `0x00068580` | `?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z` | `game/masm_dumps/Rva0002FF6DStringPresenceThunk.asm` |
| `0x00035C42` | 5 | `e9 89 79 5d 00` | `0x0060D5D0` | `?Rva0060D5D0Noop@@YGXPAX@Z` | `game/gen_asm/d_0001466e.asm` |
| `0x00036F11` | 5 | `e9 fa 7b 73 00` | `0x0076EB10` | `?rva0076EB10@Rva0076EB50@@QAEHXZ` | unclaimed |
| `0x000376CD` | 5 | `e9 ee ca 3d 00` | `0x004141C0` | `?broadcast@Rva004141C0@@QAEXXZ` | `game/gen_asm/d_0001466e.asm` |

## Naming

Each thunk uses the repo's `j_<rva>` ILT naming convention so it never collides
with the target function's real symbol during linking and `abi_view.py` /
`pin_consistency.py` follow the stub through to the target body.
