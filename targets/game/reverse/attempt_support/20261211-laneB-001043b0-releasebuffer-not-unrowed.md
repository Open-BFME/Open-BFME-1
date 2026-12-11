# 0x001043B0 `DataChunkOutput::writeDict`: the tail callee is rowed, not unrowed

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Correction to the wave-10 round-3 verdict on this row, which recorded the plan as
"call 0x783590 at +0x1d6 and +0x200 has NO ledger row".

Re-decoded the retail body at the correct base (RVA, not VA) this session:

```
  0x104586  call 0x887940      ; +0x1D6, receiver lea ecx,[esp+0x1C]
  0x1045B0  call 0x887940      ; +0x200
```

The callee is RVA **0x00887940**, and it is a matched row: `functions.csv:6566`
carries `??1?$_Rb_tree...` with `object-symbol=?releaseBuffer@?$StringBase@D@@AAEXXZ`
C++ alias at that address (134 B, `game/Libraries/Source/string/StringBase.cpp`),
and 0x00887C90 (the other tail call) is `?set@?$StringBase@D@@` by the same route.
So there is no unrowed callee and no carving prerequisite: the earlier 0x783590
figure was a transcription of the object-side operand, not the call target.

Unchanged residue, re-measured: 572/572 B, 30 relocs, 13 non-relocation bytes,
first at +0xC8:

```
  +00C8  retail mov ecx,[ebx+0x10]   ours mov eax,[ebx+0x10]
  +00CB  retail inc ecx              ours lea edx,[esp+0x14]
```

which is the inlined `DataChunkTableOfContents::allocateID` epilogue
(`m->id = m_nextID++`), plus 5 relocation sites whose operands no longer line up.
The bank's own header already records 19 further allocateID spellings and 24
single / 279 paired rotation toggles at +0.
