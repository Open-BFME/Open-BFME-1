# 0x00667320 `beginPlayerLeave`: the recovered bank's relocation layout is the wall

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x00667320.cpp` (materialised in round 3 from
`attempt_history/0x00667320/a098f0a2...`, author score 0.9924).

Re-measured in this worktree under the symbol the TU defines,
`?beginPlayerLeave@BFMEConnectionManager@@QAEHE@Z`:

```
size   ours=522 retail=526
relocs 23            11 relocation sites do not align with retail operands
diffs  154 non-relocation bytes, first at +0xBC
shape  0.977         4 structural, first at +0x143
```

The structural site decides the row. Retail at +0x143 is

```
  cmp esi,ecx          ; a slot index against m_localSlot (+0x12028)
  je  +0x14C
  cmp [edx],-1
```

while ours is `cmp dword ptr [edx],-1 / jne`. The bank tests a dereferenced
pointer where retail compares a slot index with the local slot count first, which
is also why eleven relocations land on the wrong operands: the recipient loop is
a different expression, not a different colouring. The body has to be re-spelled
against the `BFMEConnectionManager` slot array before any further probing.
