# 0x0021FDC0 `GarrisonContain::exitObjectViaDoor`: the count goes through EDX

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank re-probed: ours 730 / retail 732, 30 relocs, 70 non-relocation bytes, shape
0.996, first structural at +0x186 (`je 0x2C0` against `je 0x2BE`).

The decisive site is +0x276, the inlined `~vector<Coord3D>`:

```
  retail  mov ecx,[esp+0x30]      ; _M_start
  ...
  retail  mov edx,eax             ; the count, then one-operand imul edx
  ours    mov esi,[esp+0x30]      ; _M_start, and ESI is overwritten here
```

So retail picks ECX for `_M_start` and EAX for `_M_end_of_storage`, which forces
the two-byte `mov edx,eax` before the single-operand `imul edx`; our body keeps
the count in ECX and emits `imul ecx`, which is why it is two bytes short and why
`exitObj`, which lives in ESI through the prologue, is overwritten at this point
in ours. Round 3 refuted the "ESI is live in retail" premise with the same
evidence; the remaining lever is the vector destruction spelling that makes MSVC
choose ECX for the base, and 27 rotation toggles are already inert on it.
