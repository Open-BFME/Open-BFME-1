# 0x0024C530: the 38 frame displacements are not a shift

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank re-probed under the name it defines,
`?rva0024C530@Rva0024C530Owner@@QAEXXZ` (the ledger row is
`?dup_0024c530@@YAXXZ`, so a probe under the row name reports NOT IN OBJECT):
820/820 B, 26 relocs, 38 non-relocation bytes, shape 1.000, frame `sub esp,0x6D4`
against retail's `0x6CC`.

The displacements move in **both** directions, which rules out the "one extra
4-byte temporary" reading the wave-9 note left open:

```
  +0x3B  retail [esp+0x40]   ours [esp+0x28]     ; our slot is 0x18 below retail's
  +0x49  retail [esp+0x6E8]  ours [esp+0x6F0]    ; ours is 8 above
  +0x5D  retail lea esi,[esp+0xDC]  ours [esp+0xE4]
```

So the frame is 8 bytes larger and the slot table is re-ordered, not shifted: the
next step is the `/FAsc` label map (the note's plan), and any single-temporary
spelling will change some slots while leaving others where they are.
