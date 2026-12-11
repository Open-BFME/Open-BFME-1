# 0x006AC1A0 `isMusicAlreadyLoaded`: neither home is a near miss

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.

Two candidates exist for this row and both were measured this session:

| source | ours/retail | non-relocation bytes | shape |
| --- | --- | --- | --- |
| `attempts/0x006ac1a0.cpp` (bank) | 465/456 (9 over) | 316, first at +0x3D | 0.810 |
| `game/GameEngine/Source/Common/Audio/GameAudio.cpp` (the real home, `isMusicAlreadyLoaded` at line 1005) | 370/456 (86 short) | 287, first at +0x00 | 0.567 |

So the row cannot be closed by repointing it at the TU that already defines the
function: that body is a 0.567 reconstruction of a different shape (no SEH
prologue at all, frame `sub esp,0x70` against retail's `0x80`). The bank is the
better artefact and remains the base.

Retail's prologue is the full EH form (`push -1`, scope table `0x010481F9`,
`mov eax,fs:[0]`), which means the body owns at least one destructible local; the
bank emits it but is nine bytes long, and the wave-9 note's `+0x70` event-table
offset against the header's `+0x40` still reproduces. Both facts have to change
together, so this is a reconstruction rather than a colouring residue.
