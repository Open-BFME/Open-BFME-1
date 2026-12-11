# 0x0024EB00 `SlaughterHordeContain::onDie`: first measurement under its real name

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.

The ledger row is `?onDie@Rva0024EB00@@UAEXPBVDamageInfo@@@Z`, an address-derived
name, while `targets/game/reverse/attempts/0x0024eb00.cpp` defines
`?onDie@SlaughterHordeContain@@UAEXPBVDamageInfo@@@Z`. Every earlier verdict on
this row compared the bank against a symbol name the object does not export, so
none of the 0.231 score was about the banked body. Measured under the name the TU
actually defines:

```
size   ours=324 retail=329   (5 bytes short)
relocs 11         diffs 243 non-relocation bytes, first at +0x17
shape  0.954      8 structural, first at +0x1B
frame  retail sub esp,0xC ; ours sub esp,8
this   retail mov ebp,ecx (EBP) ; ours mov edi,ecx (EDI)
```

Decoding the retail body (RVAs, VA = RVA + 0x400000) gives the shape the next
bank needs:

```
  +0x26  call 0x00385F5      ; copy ctor of the list at this+0x10 into a local
  +0x64  call 0x0022BB       ; template final override
  +0x76  call 0x00D3B9       ; the contained object's member list accessor
  +0x87  call 0x0082E540     ; list node alloc for the member-list temporary
  +0xA6  call [edx+0xF0]     ; virtual: collect members into that temporary
  +0xC4  call [edx+0x88]     ; virtual on the interface whose vptr is at this-8
  +0xDC  call 0x0000E68D     ; list destructor of the temporary
  +0x10C/+0x12C call 0x0082E5F0  ; node deletes for the local copy
```

The kind filter is `mov ecx,[eax+0xD4] / test ch,0x10` (template bit 0x1000), and
the EH state word is `[esp+0x24]`, initialised to 0 and set to -1 before the copy
is destroyed. The two things the bank is missing are the 12-byte frame (one more
spilled temporary) and EBP for `this`; the list plumbing itself is already the
right source shape.
