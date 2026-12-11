# 0x0049F8B0 `setControlBarSchemeByPlayer`: the prologue is a different body from its sibling

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Re-probed: 790/790 B, 64 relocs, 61 non-relocation bytes, 12 relocation sites that
do not align, first difference at +0x17:

```
  retail  mov ebx,[esp+0x18]   ; the Player* argument
  retail  push ebp             ; then the EBP save
  ours    push ebp
  ours    mov ebp,[esp+0x1c]
```

So retail's `arg` lives in EBX and ours in EBP from the prologue on, and the
whole body follows that exchange -- a different callee-saved assignment, not a
local colouring step. That is why the 0x0049FC90 sibling bank (same family) does
not transfer: there the choice is exact and only a scratch pair differs. The
round-3 FuncInfo lever (a top-level dead loop holding two destructible locals
reproduces retail's four unwind states at six positions) does not move the 61
bytes and is still the only documented route to the EH side of this row.
