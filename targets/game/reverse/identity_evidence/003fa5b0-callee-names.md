# 0x003FA5B0: callee names of Pathfinder::ClassifyObjectFootprint

The saved partial draft declared one helper as `classifyFence003F7D10`. The name
check pairs it with `bfmeSetMode` of the new file, but these are two functions:

- 0x003F7D10 is the matched `?classifyFence@Pathfinder@@QAEXPAVObject@@_N@Z`. The
  new file calls it by that name, once, through ILT 0x00012940.
- 0x003F68B0 is the matched `?bfmeSetMode@Gen_003F68B0@@QAEXI@Z`. The new file
  calls it through ILT 0x00017E27 on a pathfind cell, with the new cell type.

No established name is lost. The name of the function itself,
`?ClassifyObjectFootprint@Pathfinder@@AAEXPAVObject@@_N1@Z`, is CONFIRMED (exact) by
`tools/ilt_oracle.py check`; `updateAt003FA5B0` with two int parameters is
contradicted by the same tool.
