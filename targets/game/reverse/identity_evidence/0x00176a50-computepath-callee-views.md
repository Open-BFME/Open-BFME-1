# AIAttackMeleeApproachState::computePath (0x00176A50): callee views

Retail 0x00176A50 is 1,041 bytes. `ilt_oracle` CONFIRMS `?computePath@AIAttackMeleeApproachState@@MAE_NXZ` (exact). The unit uses WWMath's class-keyed `Coord3D`, as the matched onEnter sibling does. Four callees are matched under struct-keyed names, so they are reached through `abi-view=` pins that `tools/abi_view.py` admits:

| Call site | Target | Canonical row |
|---|---|---|
| +0x144, +0x276 | ILT 0x0003BCFF | `requestPath` at 0x0027BD90 |
| +0x1F6 | ILT 0x00040246 | `getUnitDirectionVector2D` at 0x00132140 |
| +0x3BD | ILT 0x0003CE25 | `bfmeGroundCellThreshold` at 0x003D8BC0 |
| +0xDE | direct call to 0x0016AA70 | `isSamePosition` |

The fifth callee, at +0x341 through ILT 0x0003BFF7, is body 0x001F9180. Its only ledger row is the MASM dump `?Rva001F9180@@YAXXZ`. The call is thiscall with one pointer argument, the body ends in `ret 4`, and the caller tests AL.

The bank called it `DynamicPortalBehaviour::isEndPortalAboveWall`. That name comes from the BFME 2 donor's `IsEndPortalAboveWall` and has no BFME 1 proof, so the landed call uses the address-derived `rva001F9180` view until the body is identified.
