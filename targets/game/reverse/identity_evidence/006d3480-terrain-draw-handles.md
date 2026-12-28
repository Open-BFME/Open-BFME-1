# The conditional texture handles in the terrain draw (0x006D3480)

`HeightMapRenderObjClass::rva006D3480` hands `drawRoads` two conditional texture
handles. Retail destroys them in unwind states 14 and 15:

| State | Cleanup | Destroys | Jumps to |
|---:|---|---|---|
| 14 | 0x00C4A800, 25 bytes, guard bit 1 | handle at `[ebp-50h]` | ILT 0x00030652 -> 0x0005CC00 |
| 15 | 0x00C4A819, 25 bytes, guard bit 2 | handle at `[ebp-4Ch]` | ILT 0x00030652 -> 0x0005CC00 |

FuncInfo 0x00E3A37C, handler 0x00C4A862, 22 states. With this source every state's
`toState` agrees with retail's.

## Why these two are not spelled TextureHandle

The ledger's one name for the body at 0x0005CC00 is `??1BfmeHandleCX@@QAE@XZ`.
`python3 tools/ilt_oracle.py check '??1TextureHandle@@QAE@XZ' 0x0005CC00` answers
CONTRADICTED (p_false 1.04e-03, slot 38825), so `~TextureHandle` is not that body.

`TextureHandle` is not removed: the matched rows for `drawRoads` (0x00710620),
`getShroudTexture` (0x006D2630) and 0x006DA2D0 carry it in their names, and it still
spells every parameter, return value and member here.

## What is not claimed

`TextureHandle : BfmeHandleCX` is scaffolding. Retail has one handle type whose real
name is unknown, and two ledger spellings of it. Deriving one from the other lets both
appear in one unit. The rows carry `abi-scaffold=yes;semantic-hierarchy=unresolved`.
