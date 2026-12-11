# 0x000F1430 `Team::updateGenericScripts`: the missing byte is at the join, not the start

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x000f1430.cpp`, probed at the proven 415-byte
extent (`--size 415`): ours 414, 20 relocs, 137 non-relocation bytes, shape 0.977.

The 4 structural differences are all branch targets one byte short, and their
source instructions are at identical addresses:

```
  +0022  retail je 0x18F   ours je 0x18E
  +0053  retail je 0x17C   ours je 0x17B
  +0075  retail je 0x164   ours je 0x163
  +0080  retail je 0x164   ours je 0x163
```

Because every differing operand is a *forward* target and no instruction boundary
differs before them, the missing byte sits inside the destination block (the
0x164/0x17C/0x18F join), not in the prologue. That is a narrower statement than
"one byte short": the source shape up to and including the branches is right, and
the leftover is one instruction byte in the shared tail.

The row also still needs its extent fixed from 412 to 415 in the same commit that
lands a body (`add_match --size 415`), so no partial 412-byte match can be
mistaken for the real body.
