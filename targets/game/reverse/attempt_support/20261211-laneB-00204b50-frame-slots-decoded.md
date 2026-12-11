# 0x00204B50 `ReplenishUnitsBehavior::update`: retail splits the kind-of temp, we reuse one slot

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x00204b50.cpp`, probed under the identity
`?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ`: ours 631 / retail 628,
frame `sub esp,0x9C` against `0x90`, shape 1.000, 363 non-relocation bytes (all
frame displacements), 24 relocation sites.

The first two slot differences name the rule the body is missing:

```
  +0022  retail mov [esp+0x20],ebx     ours mov [esp+0x0C],ebx
  +0030  retail mov [esp+0x18],eax     ours mov [esp+0x0C],eax
```

Retail keeps the kind-of mask in **two distinct slots** (0x20 and 0x18) where our
body writes both through 0x0C, i.e. we share one slot that retail duplicated.
Read against the s547 slot map (group-1 `ObjectFilter` and the mask share 0x10,
group-2 mask at 0x2C), the remaining lever is the opposite of the one the earlier
notes hunted: retail needs one *more* live mask temporary, not a slot join.

Four spellings of the filter chain were re-measured in round 3 and hoisting it
drops shape to 0.957, so this note records the decoded slot assignment rather
than another spelling. The row also still carries the destructor name that
`ilt_oracle` contradicts; landing needs `--correct-identity` for
`?update@ReplenishUnitsBehavior` together with the frame fix.
