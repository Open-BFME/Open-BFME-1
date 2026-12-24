# RVA 0x003AD8B0: record getter names

The old draft of `0x003AD8B0` called eight getters of its 0x30-byte record by
guessed names (`getDesc`, `getAscii`, `getLabel`, `getSecond`, `getName`,
`getCoord`, `get0C`, `get1C`). No retail string, vtable or matched caller gives
those names. The matched body calls them by the addresses of the bodies that
the retail ILT thunks reach:

| Draft name | ILT | Body | Returns |
| --- | --- | --- | --- |
| getDesc | 0x0000556F | 0x003AD380 | string at +0x28 |
| getAscii | 0x000357C4 | 0x003AD350 | string at +0x24 |
| getLabel | 0x00022EAD | 0x003AD320 | string at +0x20 |
| getSecond | 0x0002CE67 | 0x003AD290 | string |
| getName | 0x00032029 | 0x003AD260 | string |
| getCoord | 0x00048027 | 0x003AC9F0 | two ints at +0x10 |
| get0C | 0x0001DE99 | 0x003AD2C0 | string at +0x0C |
| get1C | 0x0002C971 | 0x003AD2F0 | string at +0x1C |

The bodies at those addresses are shared copies that the ledger already files
under names of other classes, so none of the guesses can be confirmed.
