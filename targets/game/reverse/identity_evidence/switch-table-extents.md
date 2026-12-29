# Switch tables after `doCommandButton` and `handleBehaviorZ`

Two matched rows stopped at the last instruction, one table short of the body:

| Body | Old size | Full size | Indirect jump | Tail |
| --- | ---: | ---: | --- | --- |
| `Rva001BA1C0Handler::behavior` (`0x001BA1C0`) | 1,615 | 1,652 | `0x001BA217` | `nop`, then 9 addresses at `0x001BA810` |
| `Object::doCommandButton` (`0x001D1020`) | 2,501 | 2,650 | `0x001D10F7` | 3 alignment bytes, 24 addresses at `0x001D19E8`, then a 50-byte case index |

The operand of each indirect jump is the table that follows, every address in the tables
lies inside the same body, and 16 int3 bytes follow each full extent. The unchanged C++
already emitted all of it, equal to retail outside relocation fields.

## Why the rows were short

An earlier attempt to grow them was refused by the `abi-view=` check, which reads the
stack cleanup from the last instruction of the row and finds the table there. Each body
had one such view pin, and neither is needed:

- `?rva001BA1C0@Rva001BA1C0Handler@@QAEXPAVObject@@PBUCoord3D@@@Z`: no source in the tree
  spells it any more.
- `?doCommandButton@Object@@QAEXPBVCommandButton@@HH@Z`: spelled only by
  `AutoAbilityBehaviorUpdate.cpp` and `SpawnUnitBehaviorUpdate.cpp`, which declared the
  method with two ints. Both now declare the real signature
  (`CommandSourceType`, `bool`) and still match. `SpawnUnitBehaviorUpdate.cpp` no longer
  needs its `/alternatename`.

With the views gone, calls use the canonical names. The check itself is unchanged.

## One byte short: `0x006B8A60`

`MilesAudioManager::rva006B8A60` had 1,779 bytes and ended inside its table: the five
addresses start at `0x006B9140` and the last one ends at `0x006B9153`, so the body has
1,780 bytes. Int3 padding starts at `0x006B9154`.
