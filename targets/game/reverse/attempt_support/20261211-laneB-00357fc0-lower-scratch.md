# 0x00357FC0 `Parameter::ReadParameter`: both 6-byte sites want the lower scratch

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Re-probed: 748/748 B, 54 relocs, 6 non-relocation bytes at exactly two sites,
shape 0.991.

```
  +0x26C  retail lea ecx,[esp+0x18] / push ecx
          ours   lea eax,[esp+0x18] / push eax      ; address of a pushed temporary
  +0x2C5  retail mov edx,[esi+8] / mov eax,[edx*4+TheKindOfBitNames] / push eax
          ours   mov ecx,[esi+8] / mov edx,[ecx*4] / push edx
```

Both times retail takes the *lower* scratch register for the value that is pushed,
and every byte around them agrees. This is the same one-step scratch rotation that
shape_levers.md records as reachable only through the pushed-load toggle above
the first mismatch -- here the nearest such load is the `TheKindOfBitNames` index
at +0x2C5 itself, so there is no upstream load to toggle and the flag axis is
already inert (/GS- /Ob1 /Ot /Oy /Gd all 748/6, /Oi- moves to 749/299). Recorded
as measured so the row is not re-served as "one rotation away".
