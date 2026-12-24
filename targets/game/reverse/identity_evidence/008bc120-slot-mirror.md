# 0x008BC120: extent and name

- Name: symbols.csv already pins `?bfmeMirror1281@BfmeSlotDispatcher1281@@QAEXHHI@Z`
  here; the caller is `bfmeRouteEncoded1281` in AptInput.cpp. The row takes that
  recorded name.
- Extent: the scaffold row stopped at 544 bytes, right after `pop ebx`. The
  bytes that follow are `mov fs:[0], ecx`, `add esp, 0x20`, `ret 0xc`, which end
  the body at 0x008BC348 (552 bytes). The five dwords there are the jump table
  the switch at +0x6B reads (`jmp [esi*4 + 0x00CBC348]`), then int3 padding.
