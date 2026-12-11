# 0x00666300: the last 9 bytes are one rep-stosd setup order

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.

Re-probed: 578/578 B, 19 relocs, 9 non-relocation bytes at one site, shape 0.994.
The row's identity is also still open: the ledger name is
`?buildPlayerStatusText@BFMEConnectionManager@@QAEXPAX@Z`, while the bank compiles
to `?disconnectPlayer@ConnectionManager@@QAE?AW4PlayerLeaveCode@@H@Z` and matches
578/578 under it, so landing needs `--correct-identity` with that evidence as
well as the bytes.

The site is the ninth constant-address `rep stosd`:

```
  retail  xor eax,eax / mov ecx,0x800 / lea edi,[ebp+0x10024] / rep stosd
  ours    xor eax,eax / lea edi,[ebp+0x10024] / mov ecx,0x800 / rep stosd
```

Only the order of the two independent setup instructions differs; the count is
materialised before the destination pointer in retail. Round 3 already measured
named history-reference and pointer locals at the call site, sizeof-derived and
pointer-walk bounds, and both memset forms (564 B) as inert at this site, so what
is left is a spelling in which the count expression is evaluated before the
destination expression -- the `memset` route is refuted, the ordering route is
not.
