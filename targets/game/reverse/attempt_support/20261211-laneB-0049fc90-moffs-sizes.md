# 0x0049FC90 `setControlBarSchemeByPlayerTemplate`: why the sizes still agree

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Re-probed: 818/818 B, 69 relocs, 6 non-relocation bytes, shape 1.000, single site
at +0x179:

```
  retail  mov ecx,[esi+0x5C]              ; 3   the saved drawable pointer
  retail  mov [esi+0x5C],0                ; 7
  retail  mov eax,[0x012F4988]            ; 5   A1 form: the destination is EAX
  retail  test eax,eax
  retail  mov [0x012F340C],ecx            ; 6   89 0D form
  ours    mov eax,[esi+0x5C]
  ours    mov [esi+0x5C],0
  ours    mov ecx,[0x012F4988]            ; 6   8B 0D form
  ours    test ecx,ecx
  ours    mov [0x012F340C],eax            ; 5   A3 form
```

The two swapped scratch registers also swap the two absolute-operand encodings --
`A1`/`A3` are the five-byte EAX shortcuts, `8B 0D`/`89 0D` the six-byte general
forms -- so the total stays 818 in both and no size difference points at this
site. Prior notes recorded only "the registers are exchanged"; the encoding pairs
are what make the row look exact to a size check and are worth knowing before
touching it. The open question is unchanged: what makes MSVC hand the saved
pointer ECX and the global EAX.
